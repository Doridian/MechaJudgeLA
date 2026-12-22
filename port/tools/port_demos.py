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
headings and health.  All must be the same, and each demo has to take the port
the time its recording says, to a vertical blank or two: a minute.  (The
emulator draws faster than the console it was recorded on, and takes less.)
--keep keeps the files.
"""
import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import demo_play  # noqa: E402
import disc  # noqa: E402
import missions  # noqa: E402
import port_unset  # noqa: E402
import shift_check  # noqa: E402

FRAMES = demo_play.FRAMES["watch"]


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
        base.mkdir(parents=True, exist_ok=True)
        hooks, trace, values = base / "hooks.txt", base / "trace.txt", base / "unset.txt"
        hooks.write_text(port_unset.hooks(sym))
        seen = demo_play.run(cue, FRAMES, script, base, demo_play.play_file(sym, frames_of, "watch"),
                             PSX_RUN_HOOKS=str(hooks), PSX_RUN_TRACE=str(trace))
        port_unset.values(s, sym, trace, values)
        log = base / "port.log"
        subprocess.run(["nice", "-n", "10", str(port), "--headless", "--no-sound", "-q", "--frames", str(missions.ATTRACT),
                        "--input", str(script), "--card1", "blank", "--card2", "blank", "--unset", str(values),
                        "--game-log", str(log), str(cue)], check=True)
        mine = read_log(log)
    failed = []
    for i, (name, frames) in enumerate(frames_of.items()):
        ps, pc = seen.get(i, []), mine.get(i, [])
        diff = demo_play.differences(names, ps, pc)
        # (from the first frame to the one that finds the recording at its end)
        want = sum(time for time, _ in frames) / (5 if v == "us" else 6)
        took, theirs = (log[-1][1] - log[0][1] if log else 0 for log in (pc, ps))
        if len(ps) == len(pc) == len(frames) + 1 and not diff:
            times = f"{took} vertical blanks, {want:.1f} recorded, {theirs} in the emulator"
            if abs(took - want) > 2:
                failed.append(name)
                times += ": not its recording's time"
            print(f"{v} {name}: {len(frames)} frames, the same game; {times}")
            continue
        failed.append(name)
        print(f"{v} {name}: another game, {len(pc)} frames, {len(ps)} in the emulator: "
              + ", ".join(f"{what} from {first}" for what, _, first in diff))
    if failed:
        sys.exit(f"port_demos {v}: FAILED: {', '.join(failed)}")


if __name__ == "__main__":
    main()
