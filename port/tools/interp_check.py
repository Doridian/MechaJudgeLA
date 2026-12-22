#!/usr/bin/env python3
"""The pictures between the game's frames, over every mission and the attract
loop (docs/PORT.md, "Pictures between the frames").

  interp_check.py <version> [--port EXE] [--only RUN[,RUN...]] [--frames N] [--break N] [-j N] [--keep DIR]

Each run is played twice, without --interpolate and with it, and:

- the game's variables (--digest-log), its own picture (--hash), the OpenGL
  renderer's picture of it at the run's options (--gl-hash) and the sound
  (--wav) have to be the same, every frame;
- the frames drawn again as the pictures between are, but not moved, have
  to be the frames (--interp-check);
- a picture half way may hold hardly anything that is in neither frame
  (--interp-check's count: what streaks across the screen, what is left
  out), and has to differ from the next frame, most of the time;
- what a model does may not leap: a wrong pair does (--interp-stats).

The missions are missions.py's, with one player and with two; the ways of
drawing take turns over them (WAYS), and so do the two views of a match.
--break 1, 2 and 3 draw pictures across cuts, pair what doesn't belong
together and move nothing, on purpose: the check has to fail then.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import missions

ROOT = Path(__file__).resolve().parent.parent.parent

FINE = ["--scale", "2", "--perspective", "--no-wobble", "--bilinear", "--no-dither"]
WAYS = {
    1: [[], ["--aspect", "16:9"], FINE + ["--msaa", "4", "--aspect", "16:9", "--more-memory"], ["--scale", "2", "--no-wobble"],
        ["--scale", "3", "--msaa", "4"]],
    2: [[], ["--view", "1", "--aspect", "16:9"], FINE + ["--view", "2", "--aspect", "21:9"], ["--aspect", "16:9"],
        ["--view", "2"]],
}
# of a run: the frames with a picture before them at least; the pixels in neither frame (the PlayStation's, of 76800)
# a picture on average, and in one at most; the pictures over 200 of them; the pictures that are but the next frame;
# the primitives that stretch and leap (of those drawn)
# (us's m1a1 with two has 1569 after frame 3113, and rightly: the camera swings past a wall beside it, whose edge goes
# 60 pixels in that frame)
LEAST, MEAN, WORST, OVER, UNMOVED, STRETCHED, LEAPT = 1000, 12, 2500, 0.01, 0.2, 1e-4, 1e-5
# a demo's picture is two or three vertical blanks after the last, and up to seven, not one: what moves is that much
# further from both frames (de's wide run has 19.3 and 1.9%; eu's helicopter close by, after 14250: 3833; wrong pairs,
# --break 2, give 26405)
MEAN_DEMO, WORST_DEMO, OVER_DEMO = 22, 4500, 0.025
FRAMES = 6000


def runs():
    out = {}
    for players in (1, 2):
        for i, name in enumerate(missions.CRIME_WAR + missions.PRECINCT):
            out[f"{name}.{players}"] = (name, players, WAYS[players][i % len(WAYS[players])])
    out["attract"] = (None, 2, [])
    out["attract-wide"] = (None, 2, FINE + ["--aspect", "16:9"])
    return out


def play(port, cue, tmp, version, what, run, frames, more, broken):
    name, players, way = run
    tag = f"{what}{'.between' if more else ''}"
    out = {x: tmp / f"{tag}.{x}" for x in ("digest", "hash", "wav", "log", "gdb")}
    script = ROOT / f"tools/inputs/attract.{version}.txt"
    if name:
        script = tmp / f"{tag}.txt"
        script.write_text(missions.script(version, False, 2 * (name in missions.PRECINCT) + players - 1, players, "play"))
    options = way + (["--interpolate", "--interp-check", "--interp-stats"] + (["--interp-break", str(broken)] if broken else [])
                     if more else [])
    args = (f"--no-settings --any-disc --headless -q --frames {frames if name else missions.ATTRACT if not way else missions.ATTRACT_HALF} --input '{script}' "
            f"--card1 blank --card2 blank --hash --gl-hash --digest-log '{out['digest']}' --wav '{out['wav']}' "
            f"{' '.join(options)} '{cue}' > '{out['hash']}' 2> '{out['log']}' < /dev/null")
    if name:
        out["gdb"].write_text(missions.commands(name, "play", args))
        command = ["gdb", "-q", "-batch", "-x", str(out["gdb"]), str(port)]
    else:
        command = ["sh", "-c", f"exec '{port}' {args}"]
    code = subprocess.run(["nice", "-n", "10"] + command, stdin=subprocess.DEVNULL, capture_output=True,
                          env=dict(os.environ, DEBUGINFOD_URLS="", LP_NUM_THREADS="1"), timeout=3600).returncode
    return code, out


def compare(a, b, demo):
    bad = [f"exit {code}" for code, _ in (a, b) if code]
    (_, a), (_, b) = a, b
    if not a["digest"].read_bytes():
        bad.append("no digests")
    for x in ("digest", "hash"):
        la, lb = a[x].read_bytes().splitlines(), b[x].read_bytes().splitlines()
        if la != lb:
            n = next((i for i, (p, q) in enumerate(zip(la, lb)) if p != q), min(len(la), len(lb)))
            bad.append(f"the {x} differs from line {n + 1}")
    if a["wav"].read_bytes() != b["wav"].read_bytes():
        bad.append("the sound differs")
    log = b["log"].read_text(errors="replace")
    again = re.search(r"interp-check: (\d+) frames drawn again, (\d+) differ \(the first: (\d+); by \d+ pixels at most\)", log)
    half = re.search(r"half way ([\d.]+) pixels a picture .*? at most (\d+) \((\d+)\), (\d+) pictures have over \d+ "
                     r"\(the first: (\d+)\), (\d+) are but", log)
    stats = re.search(r"interp-stats: (\d+) primitives, (\d+) stretched \(the first at (\d+)\), (\d+) leapt "
                      r"\(the first at (\d+)\)", log)
    if not again or not half or not stats:
        return bad + ["no counts"], ""
    n, differ, at = map(int, again.groups())
    ways = re.search(r"interp-check: (\d+) pictures in place of one that stays, (\d+) are the one before", log)
    steps, stuck = map(int, ways.groups())
    mean, worst, worst_at, over, over_at, unmoved = float(half[1]), *map(int, half.groups()[1:])
    prims, stretched, stretched_at, leapt, leapt_at = map(int, stats.groups())
    if n < LEAST:
        bad.append(f"pictures before {n} frames only")
    if differ:
        bad.append(f"{differ} frames drawn again differ, the first {at}")
    if mean > (MEAN_DEMO if demo else MEAN):
        bad.append(f"{mean} pixels a picture in neither frame")
    if worst > (WORST_DEMO if demo else WORST):
        bad.append(f"{worst} pixels in neither frame after {worst_at}")
    if over > n * (OVER_DEMO if demo else OVER):
        bad.append(f"{over} pictures with much that is in neither frame, the first after {over_at}")
    if unmoved > n * UNMOVED:
        bad.append(f"{unmoved} of {n} pictures are but the next frame")
    if demo and steps < n / 2:
        bad.append(f"only {steps} pictures in place of one that stays")
    if stuck > steps * UNMOVED:
        bad.append(f"{stuck} of {steps} pictures in place of one that stays don't move")
    if stretched > prims * STRETCHED:
        bad.append(f"{stretched} primitives stretched, the first at {stretched_at}")
    if leapt > prims * LEAPT:
        bad.append(f"{leapt} leapt, the first at {leapt_at}")
    return bad, (f"{n} pictures, {mean} pixels in neither frame, at most {worst} ({worst_at}), {over} over 200, "
                 f"{unmoved} unmoved, {stretched} stretched, {leapt} leapt"
                 + (f", {stuck} of {steps} stay" if steps else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--only", help="these runs: a mission and the players (m1a1.1), attract, attract-wide")
    ap.add_argument("--frames", type=int, default=FRAMES)
    ap.add_argument("--break", dest="broken", type=int, choices=[1, 2, 3], help="wrong on purpose: it has to fail")
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--keep", type=Path, help="keep the runs' files in this directory")
    a = ap.parse_args()
    port = (a.port or ROOT / f"build/port-{a.version}/mechajudgela").resolve()
    cue = ROOT / f"build/{a.version}/fc.{a.version}.cue"
    every = runs()
    names = a.only.split(",") if a.only else list(every)
    failed = 0
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep.resolve() if a.keep else Path(d)
        tmp.mkdir(parents=True, exist_ok=True)

        def both(name):
            one, two = (play(port, cue, tmp, a.version, name, every[name], a.frames, more, a.broken) for more in (0, 1))
            bad, text = compare(one, two, every[name][0] is None)
            if not a.keep:
                for _, out in (one, two):
                    for f in out.values():
                        f.unlink(missing_ok=True)
            return bad, text

        with ThreadPoolExecutor(a.j) as pool:
            for name, (bad, text) in zip(names, pool.map(both, names)):
                failed += bool(bad)
                print(f"{a.version} {name} {' '.join(every[name][2])}: {'; '.join(bad) or 'ok'} ({text})", flush=True)
    if failed:
        sys.exit(f"{failed} of {len(names)} runs are wrong")


if __name__ == "__main__":
    main()
