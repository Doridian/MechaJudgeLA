#!/usr/bin/env python3
"""That what is drawn beside the game's own picture changes nothing of the
game (docs/PORT.md, "Two players, two screens" and "Widescreen").

  view_check.py <version> [--port EXE] [--only RUN[,RUN...]] [-j N] [--keep DIR]
  view_check.py <version> --script RUN    (its pads, for web_check.mts)

Each run is played as the PlayStation's picture has it, then with --view 1,
--view 2 and --aspect, and compared:

- the game's variables (--digest-log) and its own picture (--hash), every
  frame; the sound (--wav), which --view has for its player alone, so there
  it has to differ;
- the OpenGL renderer's copy of the game's own picture (--gl-check);
- every variable of the program, as it was before each view and after it
  (--view-check, port/host/wide.c): what isn't in KEPT_OUT has to be the
  same.  Every view has to have been built, too.

The runs: the attract loop, whose last two demos are of two players, and
matches played by a script, in which each player stops the game for its map
and its menu.  Precinct Assault's is ended (by gdb) for its results.  One
of each kind is played without the PlayStation's memory limits too, against
the same without a view.
"""
import argparse
import bisect
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import missions

ROOT = Path(__file__).resolve().parent.parent.parent

# the variables a view may leave changed, and why
KEPT_OUT = {
    **dict.fromkeys(["st", "count34", "count1C", "ready", "columns", "full", "narrow", "hud", "nhud", "kept",
                     "kept_room", "heap_bytes", "prims34", "prims1C", "table", "pages",
                     "npages", "pages_room", "before", "told", "open.0"],
                    "wide.c's own: the view, until it is drawn"),
    **dict.fromkeys([f"__compound_literal.{n}" for n in range(10)],
                    "the menu's texts (14FA8's TEXT()s) with the volumes in them: the game writes the same there "
                    "for its own menu, right after the view's"),
}

# the first player's map, moved, and its menu: the volume, back; then the second's
PAUSES = [
    (5000, "START"), (5004, "-"), (5060, "RIGHT"), (5100, "DOWN"), (5140, "-"), (5160, "SELECT"), (5164, "-"),
    (5200, "DOWN"), (5204, "-"), (5240, "LEFT"), (5290, "-"), (5320, "DOWN"), (5324, "-"), (5340, "RIGHT"),
    (5380, "-"), (5400, "TRIANGLE"), (5404, "-"), (5440, "START"), (5444, "-"),
]
SECOND = 600  # frames later


def match(version, item, players):
    lines = {}
    for line in missions.script(version, False, item, players, "play").splitlines():
        at, what = line.split(" ", 1)
        lines[int(at)] = what
    for player in range(players):
        first = PAUSES[0][0] + SECOND * player
        last = PAUSES[-1][0] + SECOND * player
        resume = lines[max(at for at in lines if at <= last)]
        lines = {at: what for at, what in lines.items() if not first <= at <= last}
        for at, what in PAUSES:
            lines[at + SECOND * player] = "2:" + what if player and what != "-" else what
        lines[last + 30] = resume
    return "".join(f"{at} {what}\n" for at, what in sorted(lines.items()))


VIEWS = [["--view", "1", "--aspect", "16:9"], ["--view", "2"], ["--view", "2", "--aspect", "21:9"]]
WIDE = [["--aspect", "16:9"]]
MORE = ["--more-memory"]
# frames, the menu's item (None: the attract loop's script), players, options, the match ended at this frame's
# clock, options of the run without a view too
RUNS = {
    "attract": (missions.ATTRACT, None, 2, VIEWS + WIDE, False, []),
    "cw1": (7500, 0, 1, WIDE, False, []),
    "cw2": (8000, 1, 2, VIEWS, False, []),
    "pa2": (8000, 3, 2, VIEWS, False, []),
    "pa2-results": (6500, 3, 2, VIEWS, True, []),
    "cw1-more": (7500, 0, 1, WIDE, False, MORE),
    "cw2-more": (8000, 1, 2, VIEWS, False, MORE),
    "pa2-more": (8000, 3, 2, VIEWS, False, MORE),
}
END = """set pagination off
set confirm off
tbreak func_8004DB74 if D_8009FAA4 > 6000
commands
silent
set var D_8009FA70 = 1
continue
end
run {args}
"""


def play(port, cue, tmp, version, name, options, pictures):
    frames, item, _, _, end, always = RUNS[name]
    what = name + "".join(options).replace("--", ".").replace(":", "x")
    script = ROOT / f"tools/inputs/attract.{version}.txt"
    if item is not None:
        script = tmp / f"{name}.txt"
    out = {x: tmp / f"{what}.{x}" for x in ("digest", "hash", "wav", "log", "gdb")}
    args = (f"--no-settings --any-disc --headless -q --frames {frames} --input '{script}' --card1 blank --card2 blank "
            f"--hash --digest-log '{out['digest']}' --wav '{out['wav']}' {' '.join(always + options)} "
            + ("--gl-check --view-check --pace-stats " if options else "")
            + (f"--{'gl-' if options else ''}shots '{tmp / what}' " if pictures else "")
            + f"'{cue}' > '{out['hash']}' 2> '{out['log']}' < /dev/null")
    if pictures:
        (tmp / what).mkdir(exist_ok=True)
    if end:
        out["gdb"].write_text(END.format(args=args))
        command = ["gdb", "-q", "-batch", "-x", str(out["gdb"]), str(port)]
    else:
        command = ["sh", "-c", f"exec '{port}' {args}"]
    code = subprocess.run(["nice", "-n", "10"] + command, stdin=subprocess.DEVNULL, capture_output=True,
                          env=dict(os.environ, DEBUGINFOD_URLS=""), timeout=3600).returncode
    return what, code, out


def symbols(port):
    out = subprocess.run(["nm", "-S", str(port)], capture_output=True, text=True, check=True).stdout
    found = sorted((int(p[0], 16), int(p[1], 16), p[3]) for p in map(str.split, out.splitlines()) if len(p) == 4)
    at = [s for s in found if s[2] == "port_wide"][0][0]
    return at, found, [s[0] for s in found]


def changed(syms, log):
    """The variables --view-check found changed: 8 bytes at each distance from port_wide."""
    base, found, starts = syms
    names = set()
    for d in re.findall(r"^view-check: (-?\d+)$", log, re.M):
        a = base + int(d)
        i = bisect.bisect_left(starts, a + 8) - 1
        here = []
        while i >= 0 and starts[i] + 0x200000 > a:
            if starts[i] + found[i][1] > a:
                here.append(found[i][2])
            i -= 1
        names.add(next((n for n in here if n not in KEPT_OUT), None) if here else hex(a))
    return sorted(names - {None})


def compare(syms, base, run, options):
    _, _, a = base
    _, code, b = run
    log = b["log"].read_text(errors="replace")
    bad = [f"exit {code}"] if code else []
    if not a["digest"].read_bytes():
        bad.append("no digests")
    for x in ("digest", "hash"):
        la, lb = a[x].read_bytes().splitlines(), b[x].read_bytes().splitlines()
        if la != lb:
            n = next((i for i, (p, q) in enumerate(zip(la, lb)) if p != q), min(len(la), len(lb)))
            bad.append(f"the {x} differs from line {n + 1}")
    same = a["wav"].read_bytes() == b["wav"].read_bytes()
    if "--view" in options and same:
        bad.append("the sound is both players'")
    if "--view" not in options and not same:
        bad.append("the sound differs")
    check = re.search(r"gl-check: (\d+) frames compared, (\d+) differ", log)
    if not check or int(check[1]) == 0 or int(check[2]):
        bad.append(check[0] if check else "no gl-check")
    views = re.search(r"wide: (\d+) views", log)
    if not views or int(views[1]) < 100:
        bad.append(views[0] if views else "no views")
    if changed(syms, log):
        bad.append("left changed by a view: " + ", ".join(changed(syms, log)))
    return bad, int(views[1]) if views else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--only", help="these runs: " + ", ".join(RUNS))
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--keep", type=Path, help="keep the runs' files in this directory, and pictures of them")
    ap.add_argument("--script", choices=[n for n in RUNS if RUNS[n][1] is not None], help="print this run's pads")
    a = ap.parse_args()
    if a.script:
        print(match(a.version, RUNS[a.script][1], RUNS[a.script][2]), end="")
        return
    port = (a.port or ROOT / f"build/port-{a.version}/mechajudgela").resolve()
    cue = ROOT / f"build/{a.version}/fc.{a.version}.cue"
    names = a.only.split(",") if a.only else list(RUNS)
    failed = 0
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep.resolve() if a.keep else Path(d)
        tmp.mkdir(parents=True, exist_ok=True)
        for name in names:
            if RUNS[name][1] is not None:
                (tmp / f"{name}.txt").write_text(match(a.version, RUNS[name][1], RUNS[name][2]))
        syms = symbols(port)
        with ThreadPoolExecutor(a.j) as pool:
            runs = {n: [pool.submit(play, port, cue, tmp, a.version, n, o, a.keep) for o in [[]] + RUNS[n][3]] for n in names}
            for name in names:
                base = runs[name][0].result()
                for options, run in zip(RUNS[name][3], runs[name][1:]):
                    bad, views = compare(syms, base, run.result(), options)
                    failed += bool(bad)
                    print(f"{a.version} {name} {' '.join(options)}: {'; '.join(bad) or f'the same, {views} views'}",
                          flush=True)
    if failed:
        sys.exit(f"{failed} differ")


if __name__ == "__main__":
    main()
