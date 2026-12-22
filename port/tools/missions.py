#!/usr/bin/env python3
"""Every mission in the port, played by a script, won and lost
(docs/PORT.md, "The missions").

  missions.py <version> [--port EXE] [--only NAME[,NAME...]] [--end play,win,die] [-j N]

The menus are walked to a match (Crime War or Precinct Assault, one player or
two), gdb gives main another mission's file (670C4's D_8009B300), and the pads
drive and shoot.  `play` leaves it at that; `win` ends the match as the
game's own password does (48F14's func_80060A0C); `die` has the first player hit for
more than he has.  A run passes if it gets to its last frame and the
sanitizers (build with PORT_SANITIZE=ON) say nothing.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
CRIME_WAR = ["m1a1", "lax1", "lax2", "m2c", "m3a", "m3b", "m4a1", "ov", "un"]
PRECINCT = ["conft", "hk", "joke", "ovmp", "slim"]
FRAMES = {"play": 8000, "win": 6500, "die": 9000}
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


def script(version, item, players):
    """The pads: to the menu's `item` (0 to 3), its match, then WALK."""
    def buttons(s):
        one, two = re.fullmatch(r"([^(]*)\((.*)\)", s).groups()
        return " ".join(one.split() + (["2:" + b for b in two.split()] if players == 2 else []))

    lines, at = ["300 - every 60 START", "900 -"], 1000
    if version == "eu":  # its languages first
        lines, at = ["300 - every 60 START", "1200 -"], 1300
    for _ in range(item):
        lines += [f"{at} DOWN", f"{at + 4} -"]
        at += 30
    lines += [f"{at + 30} - every 90 " + buttons("CROSS (CROSS)"), "2500 -"]
    lines += [f"{f} {buttons(held)} every {n} {buttons(tapped)}" for f, held, tapped, n in WALK]
    return "\n".join(lines) + "\n"


def commands(name, end, args):
    act = {
        "play": "",
        "win": "set var D_8009FA94->unk40 = D_8009FA94->unk44\nset var D_8009FA00 = 0xB\n",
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


def run(port, cue, tmp, version, name, players, end):
    what = f"{name}.{players}.{end}"
    pa = name in PRECINCT
    (tmp / f"{what}.txt").write_text(script(version, 2 * pa + players - 1, players))
    args = f"--headless --no-sound --frames {FRAMES[end]} --input {tmp / what}.txt --card1 blank --card2 blank '{cue}'"
    (tmp / f"{what}.gdb").write_text(commands(name, end, args))
    env = dict(os.environ, ASAN_OPTIONS="detect_leaks=0", UBSAN_OPTIONS="print_stacktrace=1", DEBUGINFOD_URLS="")
    out = subprocess.run(["nice", "-n", "10", "gdb", "-q", "-batch", "-x", str(tmp / f"{what}.gdb"), str(port)],
                         capture_output=True, text=True, errors="replace", env=env)
    text = out.stdout + out.stderr
    bad = re.findall(r"runtime error: .*|ERROR: \w+Sanitizer.*|received signal .*", text)
    for sign in (f"mission: {name}", f"clock: {CLOCK}", f"{FRAMES[end]} frames"):
        if sign not in text:
            bad.append(f"no '{sign}'")
    return what, bad, text


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--only", help="these missions")
    ap.add_argument("--end", default="play,win,die")
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--keep", type=Path, help="keep the runs' logs in this directory")
    a = ap.parse_args()
    port = (a.port or ROOT / f"build/port-{a.version}/mechajudgela").resolve()
    cue = ROOT / f"build/{a.version}/fc.{a.version}.cue"
    names = a.only.split(",") if a.only else CRIME_WAR + PRECINCT
    jobs = [(n, p, e) for e in a.end.split(",") for n in names for p in (1, 2)]
    failed = 0
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep.resolve() if a.keep else Path(d)
        tmp.mkdir(parents=True, exist_ok=True)
        with ThreadPoolExecutor(a.j) as pool:
            for what, bad, text in pool.map(lambda j: run(port, cue, tmp, a.version, *j), jobs):
                if a.keep:
                    (tmp / f"{what}.log").write_text(text)
                if bad:
                    failed += 1
                    print(f"{a.version} {what}: {'; '.join(bad[:3])}")
    print(f"{a.version}: {len(jobs) - failed} of {len(jobs)} runs through")
    sys.exit(failed != 0)


if __name__ == "__main__":
    main()
