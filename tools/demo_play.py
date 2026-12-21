#!/usr/bin/env python3
"""The game's demo recordings played on the pads (docs/ASSETS.md, "Demos").

  demo_play.py <version> [--mode play|pads] [--demos N[,N...]] [--keep]
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import disc  # noqa: E402
import shift_check  # noqa: E402

# the attract loop's demos (67EB8.c's D_8009B734), its order
DEMOS = ["CW/M2C_A1", "PA/CONFT_A1", "CW/M3B_B1", "PA/SLIM_B1"]
MATCH_FRAMES = 32000  # the emulator's, that reach the last one's end
CLOCK_WORDS = ["D_8009FA60", "D_8009FA30", "D_8009F690", "D_8009FA84", "D_8009FA00"]
SHOWN = 12


def offset(s, name, *fields):
    """Where a struct's field is, down through the structs in it."""
    t, out = s.layout(name), 0
    for field in fields:
        at = next(f for f in t[3] if f[0] == field)
        out, t = out + at[1], at[2]
    return out


def records(s, sym):
    """[(name, the words that lead to it)] of what is logged each frame."""
    obj, pos = "UnkStruct_80047088", offset(structs_of(), "UnkStruct_80047088", "unk0", "unk28", "unk4", "unk24")
    out = [("time", [sym["D_8009F9FC"]]), ("clock", [sym["D_8009FAA4"]]),
           ("buttons 1", [sym["D_8009F7C0"]]), ("buttons 2", [sym["D_8009F7C0"] + 4]), ("random 1", [sym["D_8009F5A8"]]), ("random 1's", [sym["D_800A0480"]]),
           ("random 2", [sym["D_8009F5A8"] + 4]), ("random 2's", [sym["D_800A04D0"]])]
    for i in range(2):
        actor = sym["D_8009FA58"] + 4 * i
        out += [(f"player {i + 1} {c}", [actor, pos + 4 * k]) for k, c in enumerate("xyz")]
        out += [(f"player {i + 1} heading", [actor, offset(s, obj, "unkB0")]),
                (f"player {i + 1} health", [actor, offset(s, obj, "unk0", "unk1C")])]
    return out


def structs_of():
    return assets.structs()


def recording(data):
    """[(time, [each player's buttons])] of a .DEM file's frames."""
    demo = assets.read_demo(data)
    pads = [[b for n, b in runs for _ in range(n)] for runs in demo["players"]]
    times = [t for n, t in demo["times"] for _ in range(n)]
    return [(times[i], [p[i] for p in pads]) for i in range(len(pads[0]))]


def play_file(v, sym, frames_of, mode, dumps):
    s = structs_of()
    lines = ["frame " + " ".join(f"{sym[f]:08x}" for f in ("func_8002703C", "func_80057864", "func_8004DB74")),
             "words " + " ".join(f"{sym[f]:08x}" for f in CLOCK_WORDS)]
    lines += ["record " + " ".join(f"{w:x}" for w in chain) for _, chain in records(s, sym)]
    if dumps:
        lines.append("dump " + ",".join(map(str, dumps)))
    for name, frames in frames_of.items():
        lines.append(f"match {mode}  # {name}")
        for time, pads in frames:
            names = ["2:" * i + b for i, p in enumerate(pads) for b in assets.buttons_of(p)]
            lines.append(" ".join([str(time)] + names))
    return "\n".join(lines) + "\n"


def run(cue, frames, script, out, play):
    out.mkdir(parents=True, exist_ok=True)
    (out / "play.txt").write_text(play)
    env = dict(os.environ, PSX_RUN_PLAY=str(out / "play.txt"), PSX_RUN_PLAY_LOG=str(out / "play.log"))
    subprocess.run(["nice", "-n", "10", str(shift_check.RUNNER), str(shift_check.CORE), str(cue), str(out),
                    str(frames), str(script)], check=True, env=env)
    log = {}
    for line in (out / "play.log").read_text().splitlines():
        match, frame, at, *words = line.split()
        log.setdefault(int(match) - 1, []).append((int(frame), int(at), [int(w, 16) for w in words]))
    return log
