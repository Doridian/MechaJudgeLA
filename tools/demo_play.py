#!/usr/bin/env python3
"""The game's demo recordings played on the pads (docs/ASSETS.md, "Demos").

  demo_play.py <version> [--mode MODE,...] [--dem DIR] [--keep DIR]

The attract loop (tools/inputs/attract.<v>.txt) runs twice in PCSX-ReARMed
(tools/shift_check.py): as it is, and with each demo turned off as the game
reads its pads, and the recording (the disc's .DEM files) held on the
emulator's pads instead, in step with the game's frames, with its frame
lengths on the game's clock (tools/src/psx_run.c, $PSX_RUN_PLAY).  Then every
frame of the four matches is compared: the buttons, the clock, both random
generators, where the players are, their health.  All must be the same.

--mode says how they are played (see psx_run.c): `play` (the default) is
checked; `own` (the player's own view in place of the demo's) and `pads` (the
buttons without the recorded frame lengths) play other games, and are only
reported.  --dem takes the recordings from another directory than the disc's
files (its CW/ and PA/).  --keep keeps the logs.
"""
import argparse
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import disc  # noqa: E402
import shift_check  # noqa: E402

# the attract loop's demos (67EB8.c's D_8009B734), its order
DEMOS = ["CW/M2C_A1", "PA/CONFT_A1", "CW/M3B_B1", "PA/SLIM_B1"]
FRAMES = {"watch": 30000, "play": 34000, "own": 34000, "pads": 34000}  # the emulator's, past the last one's end
CLOCK_WORDS = ["D_8009FA60", "D_8009FA30", "D_8009F690", "D_8009FA84", "D_8009FA00"]


def offset(s, name, *fields):
    """Where a struct's field is, down through the structs in it."""
    t, out = s.layout(name), 0
    for field in fields:
        at = next(f for f in t[3] if f[0] == field)
        out, t = out + at[1], at[2]
    return out


def records(s, sym):
    """[(name, the words that lead to it)] of what is logged each frame."""
    obj, pos = "UnkStruct_80047088", offset(assets.structs(), "UnkStruct_80047088", "unk0", "unk28", "unk4", "unk24")
    out = [("time", [sym["D_8009F9FC"]]), ("clock", [sym["D_8009FAA4"]]),
           ("buttons 1", [sym["D_8009F7C0"]]), ("buttons 2", [sym["D_8009F7C0"] + 4]), ("random 1", [sym["D_8009F5A8"]]), ("random 1's", [sym["D_800A0480"]]),
           ("random 2", [sym["D_8009F5AC"]]), ("random 2's", [sym["D_800A04D0"]])]
    for i in range(2):
        actor = sym["D_8009FA58"] + 4 * i
        out += [(f"player {i + 1} {c}", [actor, pos + 4 * k]) for k, c in enumerate("xyz")]
        out += [(f"player {i + 1} heading", [actor, offset(s, obj, "unkB0")]),
                (f"player {i + 1} health", [actor, offset(s, obj, "unk0", "unk1C")])]
    return out


def recording(data):
    """[(time, [each player's buttons])] of a .DEM file's frames."""
    demo = assets.read_demo(data)
    pads = [[b for n, b in runs for _ in range(n)] for runs in demo["players"]]
    times = [t for n, t in demo["times"] for _ in range(n)]
    return [(times[i], [p[i] for p in pads]) for i in range(len(pads[0]))]


def play_file(sym, frames_of, mode):
    s = assets.structs()
    lines = ["frame " + " ".join(f"{sym[f]:08x}" for f in ("func_8002703C", "func_8004DB74")),
             "words " + " ".join(f"{sym[f]:08x}" for f in CLOCK_WORDS),
             "pads " + " ".join(f"{sym['D_800A78F0'] + i * s.size('UnkStruct_800A78F0'):08x}" for i in range(2))]
    lines += ["record " + " ".join(f"{w:x}" for w in chain) for _, chain in records(s, sym)]
    for name, frames in frames_of.items():
        lines.append(f"match {mode}  # {name}")
        for time, pads in frames:
            names = ["2:" * i + b for i, p in enumerate(pads) for b in assets.buttons_of(p)]
            lines.append(" ".join([str(time)] + names))
    return "\n".join(lines) + "\n"


def run(cue, frames, script, out, play, **more):
    out.mkdir(parents=True, exist_ok=True)
    (out / "play.txt").write_text(play)
    env = dict(os.environ, PSX_RUN_PLAY=str(out / "play.txt"), PSX_RUN_PLAY_LOG=str(out / "play.log"), **more)
    subprocess.run(["nice", "-n", "10", str(shift_check.RUNNER), str(shift_check.CORE), str(cue), str(out),
                    str(frames), str(script)], check=True, env=env)
    log = {}
    for line in (out / "play.log").read_text().splitlines():
        match, frame, at, *words = line.split()
        log.setdefault(int(match) - 1, []).append((int(frame), int(at), [int(w, 16) for w in words]))
    return log


def differences(names, a, b):
    """[(what, how many frames of it differ, the first)]."""
    out = []
    for i, name in enumerate(names):
        bad = [x[0] for x, y in zip(a, b) if x[2][i] != y[2][i]]
        if bad:
            out.append((name, len(bad), bad[0]))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=disc.VERSIONS)
    ap.add_argument("--mode", default="play", help="play, own, pads, or several with commas")
    ap.add_argument("--dem", type=Path, default=Path(disc.ASSETS, "files"), help="where CW/ and PA/ are")
    ap.add_argument("--keep", type=Path, help="keep the runs' logs in this directory")
    a = ap.parse_args()
    v, modes = a.version, a.mode.split(",")
    if set(modes) - {"play", "own", "pads"}:
        ap.error("--mode: play, own or pads")
    lay = disc.load_layout()["version"]
    assert lay == v, f"assets/disc/ holds {lay}, not {v}"
    sym = shift_check.symbols(ROOT / f"build/{v}/fc.{v}.elf")
    frames_of = {name: recording((a.dem / (name + ".DEM")).read_bytes()) for name in DEMOS}
    cue, script = ROOT / f"build/{v}/fc.{v}.cue", ROOT / f"tools/inputs/attract.{v}.txt"
    names = [name for name, _ in records(assets.structs(), sym)]
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as tmp:
        base = a.keep.resolve() if a.keep else Path(tmp)
        with ThreadPoolExecutor(3) as pool:
            logs = dict(zip(["watch"] + modes, pool.map(
                lambda m: run(cue, FRAMES[m], script, base / m, play_file(sym, frames_of, m)), ["watch"] + modes)))
    failed = []
    for i, (name, frames) in enumerate(frames_of.items()):
        seen = logs["watch"].get(i, [])
        # (and the frame that finds the recording at its end)
        assert len(seen) == len(frames) + 1, f"{name}: {len(seen)} frames in the attract loop, not {len(frames) + 1}"
        for mode in modes:
            played = logs[mode].get(i, [])
            diff = differences(names, seen, played)
            if len(played) == len(seen) and not diff:
                print(f"{v} {name}: {mode}: {len(frames)} frames, the same game")
                continue
            print(f"{v} {name}: {mode}: another game, {len(played) - 1} frames of {len(frames)}: "
                  + ", ".join(f"{what} from {first}" for what, _, first in diff))
            if mode == "play":
                failed.append(name)
    if failed:
        sys.exit(f"demo_play {v}: FAILED: {', '.join(failed)}")


if __name__ == "__main__":
    main()
