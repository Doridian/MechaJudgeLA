#!/usr/bin/env python3
"""The game's demos in the port and in the emulator, frame by frame
(docs/PORT.md, "The demos against the emulator").

  port_demos.py <version> [--port EXE] [--keep DIR]

The attract loop (tools/inputs/attract.<v>.txt) runs in PCSX-ReARMed
(tools/src/psx_run.c), which gives what the PlayStation has in the memory the
game reads and never set (docs/PORT.md, "What was never set") and
tools/demo_play.py's log of the four demos' frames.  Then it runs in the
port, with the first (--unset), and its log (--game-log) is compared: the
clock, the buttons, both random generators, where the players are, their
headings and health.  All must be the same.  --keep keeps the files.
"""
import argparse
import bisect
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import demo_play  # noqa: E402
import disc  # noqa: E402
import shift_check  # noqa: E402

FRAMES = demo_play.FRAMES["watch"]


def signed(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


def field(s, struct, *names):
    return demo_play.offset(s, struct, *names)


def unset(v, s, sym, cue, script, out):
    """The lines for --unset, from a trace of the emulator's run."""
    walk, player, turner = "UnkStruct_8005027C", "UnkStruct_80047088", "UnkStruct_8002C3F0"
    hooks = [("func_800197A8", "seed", "E"), ("func_80056924", "cameras", "E"), ("func_8004F330", "path", "R@4x16"),
             ("func_800579D4", "player", "R@4x48"), ("func_8002AF94", "turner", "R@5x88")]
    out.mkdir(parents=True, exist_ok=True)
    (out / "hooks.txt").write_text("".join(f"{sym[f]:x} {name} {flags}\n" for f, name, flags in hooks))
    env = dict(os.environ, PSX_RUN_HOOKS=str(out / "hooks.txt"), PSX_RUN_TRACE=str(out / "trace.txt"))
    subprocess.run(["nice", "-n", "10", str(shift_check.RUNNER), str(shift_check.CORE), str(cue), str(out),
                    str(FRAMES), str(script)], check=True, env=env)
    starts = sorted(a for name, a in sym.items() if name.startswith("func_"))
    start = sym["func_80050E0C"]
    end = starts[bisect.bisect_right(starts, start)]
    lines, seed, new = [], 0, False

    def at(words, offset, bits):
        return signed(words[offset // 4] >> (offset % 4 * 8), bits)

    for line in (out / "trace.txt").read_text().splitlines():
        _, kind, name, *rest = line.split()
        if kind == "E" and name == "seed":
            seed = int(rest[0])
        elif kind == "E" and name == "cameras":
            lines.append(f"frames {seed}")
        elif kind == "R" and name == "path":
            new = start <= int(rest[1], 16) < end
        elif kind == "M":
            words = [int(w) & 0xFFFFFFFF for w in rest[1:]]
            if name == "path" and new:
                lines.append(f"path3A {at(words, field(s, walk, 'unk3A'), 16)}")
                lines.append(f"path2E {at(words, field(s, walk, 'unk2E'), 16)}")
            elif name == "player":
                lines.append(f"halves {at(words, field(s, player, 'unkB7'), 8)}")
            elif name == "turner":
                lines.append(f"turn {at(words, field(s, turner, 'unk15C'), 16)}")
    path = out / "unset.txt"
    path.write_text("\n".join(lines) + "\n")
    return path


def read_log(path):
    log = {}
    for line in path.read_text().splitlines():
        match, frame, at, *words = line.split()
        log.setdefault(int(match) - 1, []).append((int(frame), int(at), [int(w, 16) for w in words]))
    return log


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=disc.VERSIONS)
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--keep", type=Path, help="keep the runs' files in this directory")
    a = ap.parse_args()
    v = a.version
    lay = disc.load_layout()["version"]
    assert lay == v, f"assets/disc/ holds {lay}, not {v}"
    port = (a.port or ROOT / f"build/port-{v}/mechajudgela").resolve()
    s = assets.structs()
    sym = shift_check.symbols(ROOT / f"build/{v}/fc.{v}.elf")
    cue, script = ROOT / f"build/{v}/fc.{v}.cue", ROOT / f"tools/inputs/attract.{v}.txt"
    names = [name for name, _ in demo_play.records(s, sym)]
    frames_of = {name: demo_play.recording(Path(disc.ASSETS, "files", name + ".DEM").read_bytes())
                 for name in demo_play.DEMOS}
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as tmp:
        base = a.keep.resolve() if a.keep else Path(tmp)
        with ThreadPoolExecutor(2) as pool:
            values = pool.submit(unset, v, s, sym, cue, script, base / "unset")
            seen = pool.submit(demo_play.run, cue, FRAMES, script, base / "watch",
                               demo_play.play_file(sym, frames_of, "watch"))
            values, seen = values.result(), seen.result()
        log = base / "port.log"
        subprocess.run(["nice", "-n", "10", str(port), "--headless", "--no-sound", "-q", "--frames", str(FRAMES),
                        "--input", str(script), "--card1", "blank", "--card2", "blank", "--unset", str(values),
                        "--game-log", str(log), str(cue)], check=True)
        mine = read_log(log)
    failed = []
    for i, (name, frames) in enumerate(frames_of.items()):
        ps, pc = seen.get(i, []), mine.get(i, [])
        diff = demo_play.differences(names, ps, pc)
        if len(ps) == len(pc) == len(frames) + 1 and not diff:
            print(f"{v} {name}: {len(frames)} frames, the same game")
            continue
        failed.append(name)
        print(f"{v} {name}: another game, {len(pc)} frames, {len(ps)} in the emulator: "
              + ", ".join(f"{what} from {first}" for what, _, first in diff))
    if failed:
        sys.exit(f"port_demos {v}: FAILED: {', '.join(failed)}")


if __name__ == "__main__":
    main()
