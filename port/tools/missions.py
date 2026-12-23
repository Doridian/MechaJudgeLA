#!/usr/bin/env python3
"""Every mission in the port, played by a script, won and lost
(docs/PORT.md, "The missions").

  missions.py <version> [--port EXE] [--only NAME[,NAME...]] [--end play,win,end,die,menu]
             [--french] [--more-memory] [--fast-loads] [-j N]

The menus are walked to a match (Crime War or Precinct Assault, one player or
two), gdb gives main another mission's file (670C4's D_8009B300), and the pads
drive and shoot.  `play` leaves it at that; `win` ends the match as the
game's own password does (48F14's func_80060A0C); `end` as its last word
does (14FA8's func_80027D9C), with the results of Precinct Assault, then
START; `menu` stops the game and goes through its options; `die` has the first player hit for
more than he has.  A run passes if it gets to its last frame and the
sanitizers (build with PORT_SANITIZE=ON) say nothing.
"""
import argparse
import os
import re
import signal
import subprocess
import sys
import tempfile
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
CRIME_WAR = ["m1a1", "lax1", "lax2", "m2c", "m3a", "m3b", "m4a1", "ov", "un"]
PRECINCT = ["conft", "hk", "joke", "ovmp", "slim"]
FRAMES = {"play": 8000, "win": 6500, "die": 9000, "end": 8000, "menu": 5600}
# the attract loop's: its fourth demo and what comes after it, its second (each demo is a minute)
ATTRACT, ATTRACT_HALF = 36000, 19000
TIME, LOG = 1800, 16 << 20  # a run's most: seconds, bytes it may print
CLOCK = 3000  # when it is won or lost (the game's clock, 300 a second)

# from this frame on: held, tapped, every how many frames; the second pad's in ()
WALK = [
    (2600, "UP (UP)", "CROSS (CROSS)", 30),
    (2900, "UP LEFT (UP RIGHT)", "SQUARE (SQUARE)", 30),
    (3200, "UP (DOWN)", "CIRCLE (CIRCLE)", 40),
    (3500, "R1 (L1)", "TRIANGLE (CROSS)", 50),
    (3800, "UP R1 (UP)", "CROSS (TRIANGLE)", 20),
    (4200, "UP L2 (LEFT)", "SQUARE (SQUARE)", 24),
    (4600, "UP RIGHT (UP L1)", "CROSS (CROSS)", 16),
    (5200, "DOWN L1 (UP R2)", "CIRCLE (CIRCLE)", 32),
    (5700, "UP R2 (UP)", "CROSS (CROSS)", 18),
    (6400, "UP (UP LEFT)", "TRIANGLE (TRIANGLE)", 60),
    (7000, "UP LEFT (DOWN)", "CROSS (CROSS)", 16),
    (7600, "UP R1 (UP)", "SQUARE (SQUARE)", 20),
]


def script(version, french, item, players, end):
    """The pads: to the menu's `item` (0 to 3), its match, then WALK."""
    def buttons(s):
        one, two = re.fullmatch(r"([^(]*)\((.*)\)", s).groups()
        return " ".join(one.split() + (["2:" + b for b in two.split()] if players == 2 else []))

    lines, at = ["300 - every 60 START", "900 -"], 1000
    if version == "eu":  # its languages first
        lines, at = ["300 - every 60 START", "1200 -"], 1300
    later = 0
    if french:
        lines = ["800 DOWN", "810 -", "880 CROSS", "890 -", "1300 START", "1310 -", "1460 START", "1470 -"]
        at, later = 1900, 600
    for _ in range(item):
        lines += [f"{at} DOWN", f"{at + 4} -"]
        at += 30
    lines += [f"{at + 30} - every 90 " + buttons("CROSS (CROSS)"), f"{2500 + later} -"]
    lines += [f"{f + later} {buttons(held)} every {n} {buttons(tapped)}" for f, held, tapped, n in WALK]
    if end == "end":
        lines += [f"{8000 + later - 2400} - every 120 START"]
    if end == "menu":
        lines = lines[:-len(WALK)] + [f"{2600 + later} - every 40 CROSS"]
        at = 3600 + later  # stopped, its options, each changed there and back
        for b in ("START SELECT " + "DOWN LEFT LEFT RIGHT " * 4 + "DOWN RIGHT LEFT UP UP START START").split():
            lines += [f"{at} {b}", f"{at + 6} -"]
            at += 40
        if players == 2:  # and the second player's
            lines += [f"{at} 2:START", f"{at + 6} -", f"{at + 40} 2:SELECT", f"{at + 46} -",
                      f"{at + 80} 2:DOWN", f"{at + 86} -"]
    return "\n".join(lines) + "\n"


def commands(name, end, args):
    act = {
        "play": "",
        "win": "set var D_8009FA94->unk40 = D_8009FA94->unk44\nset var D_8009FA00 = 0xB\n",
        "end": "set var D_8009FA70 = 1\n",
        "menu": "",
        "die": "call (void) func_80058378(D_8009FA58[0], 30000, 0)\n",
    }[end]
    return f"""set pagination off
set confirm off
break func_800287F4 if other == 0
commands
silent
printf "mission: %s\\n", "{name}"
set var D_8009B300 = "{name}.mis"
tbreak func_8004DB74 if D_8009FAA4 > {CLOCK}
commands
silent
printf "clock: {CLOCK}\\n"
{act}continue
end
disable 1
continue
end
run {args}
"""


def children(pid):
    """The processes gdb started (the port has a session of its own)."""
    try:
        kids = [int(p) for p in Path(f"/proc/{pid}/task/{pid}/children").read_text().split()]
    except OSError:
        return []
    return [q for p in kids for q in children(p) + [p]]


def run(port, cue, tmp, version, french, options, name, players, end):
    what = f"{name}.{players}.{end}"
    pa = name in PRECINCT
    (tmp / f"{what}.txt").write_text(script(version, french, 2 * pa + players - 1, players, end))
    args = f"--headless --no-sound --frames {FRAMES[end]} --input {tmp / what}.txt --card1 blank --card2 blank{options} '{cue}'"
    (tmp / f"{what}.gdb").write_text(commands(name, end, args))
    env = dict(os.environ, ASAN_OPTIONS="detect_leaks=0", UBSAN_OPTIONS="print_stacktrace=1", DEBUGINFOD_URLS="")
    # (a sanitizer that goes on after a report can say the same for ever)
    proc = subprocess.Popen(["nice", "-n", "10", "gdb", "-q", "-batch", "-x", str(tmp / f"{what}.gdb"), str(port)],
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env, start_new_session=True)
    stop = []

    def kill(why):
        stop.append(why)
        for pid in children(proc.pid) + [proc.pid]:
            try:
                os.kill(pid, signal.SIGKILL)
            except ProcessLookupError:
                pass

    timer = threading.Timer(TIME, kill, [f"not done after {TIME} s"])
    timer.start()
    log = b""
    while part := proc.stdout.read1(1 << 16):
        if len(log) <= LOG:
            log += part
            if len(log) > LOG:
                kill(f"its log is over {LOG >> 20} MB")
    proc.wait()
    timer.cancel()
    text = log.decode(errors="replace")
    bad = re.findall(r"runtime error: .*|(?:ERROR|SUMMARY): \w+Sanitizer.*|received signal .*", text)
    for sign in (f"mission: {name}", f"clock: {CLOCK}", f"{FRAMES[end]} frames"):
        if sign not in text:
            bad.append(f"no '{sign}'")
    bad = stop + list(dict.fromkeys(bad))  # each once
    return what, bad, text


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--only", help="these missions")
    ap.add_argument("--end", default="play,win,end,die,menu")
    ap.add_argument("--french", action="store_true", help="eu in French")
    ap.add_argument("--more-memory", action="store_true", help="without the PlayStation's memory limits")
    ap.add_argument("--fast-loads", action="store_true", help="without the PlayStation's drive's time")
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--keep", type=Path, help="keep the runs' logs in this directory")
    a = ap.parse_args()
    if a.french and a.version != "eu":
        ap.error("--french is eu's")
    port = (a.port or ROOT / f"build/port-{a.version}/mechajudgela").resolve()
    cue = ROOT / f"build/{a.version}/fc.{a.version}.cue"
    names = a.only.split(",") if a.only else CRIME_WAR + PRECINCT
    options = " --more-memory" * a.more_memory + " --fast-loads" * a.fast_loads
    jobs = [(n, p, e) for e in a.end.split(",") for n in names for p in (1, 2)]
    failed = 0
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep.resolve() if a.keep else Path(d)
        tmp.mkdir(parents=True, exist_ok=True)
        with ThreadPoolExecutor(a.j) as pool:
            for what, bad, text in pool.map(lambda j: run(port, cue, tmp, a.version, a.french, options, *j), jobs):
                if a.keep:
                    (tmp / f"{what}.log").write_text(text)
                if bad:
                    failed += 1
                    print(f"{a.version} {what}: {'; '.join(bad[:3])}")
    print(f"{a.version}: {len(jobs) - failed} of {len(jobs)} runs through")
    sys.exit(failed != 0)


if __name__ == "__main__":
    main()
