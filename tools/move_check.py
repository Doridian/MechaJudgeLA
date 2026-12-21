#!/usr/bin/env python3
"""Shows that the game finds its files wherever they are on the disc, and
whatever their sizes (docs/LAYOUT.md, "Files that move").

  move_check.py <version> [--input SCRIPT] [--frames N] [--keep]

Builds build/<v>-moved/fc.<v>.cue, the original's disc (assets/disc/) with
every file of the game's but the executable and SYSTEM.CNF grown: a mission
file by a buffer of FILL (0x6000 bytes: the game reads it in those), the
others but the demo recordings by a sector of zeros.  So every file after the first is somewhere
else, further and further from where it was.  Both discs run headless in
PCSX-ReARMed (tools/shift_check.py) with the same pad script, by default
tools/inputs/attract.<v>.txt: the main menu, then the game's attract loop,
which plays movies, two Crime War missions, two Precinct Assault matches and
the credits with nobody at the pads.

A file further away takes the drive longer to get to, so the frames aren't
the same ones: a loading screen stays up a frame more or less, and the game
then shows a picture a frame sooner or later.  What is shown is compared
instead: a picture of the original's counts as found if the moved disc shows
it within SLACK frames of then, and all but MISSED of them must be (a picture
shown for one frame between two others can be skipped).

The demo recordings move but don't grow: with a sector more, a few details of
one player's view differ in us's third demo (what the game takes the longer
file's block for isn't known).
"""
import argparse
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import disc  # noqa: E402
import shift_check  # noqa: E402

SLACK = 120
MISSED = 0.001
FILL = b"LLIF" + (0x6000).to_bytes(4, "little") + bytes(0x6000 - 8)


def moved_disc(v, outdir):
    """The disc with its files grown; how many sectors it has more."""
    lay = disc.load_layout()
    assert lay["version"] == v, f"assets/disc/ holds {lay['version']}, not {v}"
    override = {}
    for e in lay["entries"]:
        path = e.get("file", "")
        if "/" not in path and not path.endswith(".FSV") or path.endswith(".DEM"):
            continue
        data = Path(disc.ASSETS, "files", path).read_bytes()
        if path.endswith(".MIS"):
            assert len(data) % 0x6000 == 0
            data += FILL
        else:
            data += bytes(-len(data) % 2048 + 2048)
        out = outdir / "files" / path
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
        override[path] = str(out)
    data = disc.build(lay, override=override)
    (outdir / f"fc.{v}.bin").write_bytes(data)
    disc.cmd_image(v, str(outdir), check=False)
    before, _ = disc.walk_iso(disc.Track(Path(disc.track_path(v)).read_bytes()))
    after, _ = disc.walk_iso(disc.Track(data))
    after = {p: (lba, n) for p, lba, n in after}
    moved = [after[p][0] - lba for p, lba, _ in before]
    grown = sum(after[p][1] != n for p, _, n in before)
    print(f"move_check {v}: {grown} files grown, {sum(map(bool, moved))} of {len(before)} moved, "
          f"by {min(filter(None, moved))} to {max(moved)} sectors")


def pictures(path):
    """{picture: the frames it is shown on} and [(frame, picture)]."""
    at, seq = {}, []
    for frame, (w, h, video, _) in sorted(shift_check.read_frames(path).items()):
        at.setdefault((w, h, video), []).append(frame)
        seq.append((frame, (w, h, video)))
    return at, seq


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version")
    ap.add_argument("--input", help="input script (default tools/inputs/attract.<v>.txt)")
    ap.add_argument("--frames", type=int, default=30000, help="how long to run (default 30000)")
    ap.add_argument("--keep", action="store_true", help="keep build/<v>-moved/")
    a = ap.parse_args()
    v = a.version
    script = Path(a.input or ROOT / f"tools/inputs/attract.{v}.txt")
    outdir = ROOT / f"build/{v}-moved"
    outdir.mkdir(parents=True, exist_ok=True)
    moved_disc(v, outdir)
    cues = {"orig": Path(disc.cue_path(v)), "moved": outdir / f"fc.{v}.cue"}
    with ThreadPoolExecutor(2) as pool:
        runs = dict(zip(cues, pool.map(
            lambda r: pictures(shift_check.run(cues[r], [a.frames], script, outdir / r) / "frames.txt"), cues)))
    if not a.keep:
        for p in sorted(outdir.rglob("*"), reverse=True):
            os.rmdir(p) if p.is_dir() else os.unlink(p)
        os.rmdir(outdir)
    at = runs["moved"][0]
    distinct, seq = runs["orig"]
    lost = [f for f, p in seq if f <= a.frames - SLACK and not any(abs(g - f) <= SLACK for g in at.get(p, ()))]
    print(f"move_check {v}: {len(distinct)} different pictures in {len(seq)} frames; {len(lost)} frames' "
          "not shown with the files moved" + (f" (the first at {lost[0]})" if lost else ""))
    if len(lost) > MISSED * len(seq) or len(distinct) < 1000:
        sys.exit(f"move_check {v}: the moved disc plays differently")
    print(f"move_check {v}: the game finds its files")


if __name__ == "__main__":
    main()
