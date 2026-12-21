#!/usr/bin/env python3
"""The movies (.WVE, and EA_LOGO.FSV) decoded, to look at and to check
(docs/ASSETS.md, "Movies").  One way: nothing builds a movie.

    movie.py check [<version> ...]    every picture and sound of every movie of
                                      the original discs decodes (make movies-check)
    movie.py export <movie> <dir> [<every>]
                                      its sound as sound.wav, and its pictures (one
                                      of `every`) as <number>.png

A movie is chunks (74FE0.c's func_80087930 and what follows it): a tag and
the size with this, both big-endian, then

- VLC0: what the pictures' codes mean (tools/src/mdec.c), once, first;
- au00, au01 (the last): sound: where it starts, in samples, the pitch
  (0x1000 is 44100 Hz) and the channels, big-endian; then the left channel's
  ADPCM blocks and the right's, without their second bytes, the flags
  (func_80087430);
- MDEC: a picture: width, height and number, big-endian, then its codes.
"""
import multiprocessing
import os
import struct
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import disc  # noqa: E402
import mdec  # noqa: E402
import vag  # noqa: E402

FPS = 15  # four vertical blanks a picture (func_80086F58)


def chunks(data):
    i = 0
    while i < len(data):
        t, n = struct.unpack_from(">4sI", data, i)
        if n < 8 or i + n > len(data):
            raise ValueError(f"0x{i:X}: no chunk")
        yield t.decode("ascii"), data[i + 8:i + n]
        i += n


def sound_blocks(d):
    """(where it starts, the rate, the channels' ADPCM) of an au00 or au01."""
    at, pitch, channels = struct.unpack_from(">IHB", d)
    size = (len(d) - 8) // 2 // 15 * 15
    if channels != 2:
        raise ValueError(f"{channels} channels")
    out = []
    for c in range(2):
        b = d[8 + c * size:8 + (c + 1) * size]
        out.append(b"".join(b[i:i + 1] + b"\0" + b[i + 1:i + 15] for i in range(0, size, 15)))
    return at, pitch * 44100 // 0x1000, out


class Movie:
    def __init__(self, data):
        self.meanings, self.pictures, self.rate = None, [], None
        self.sound = [bytearray(), bytearray()]
        for t, d in chunks(data):
            if t == "VLC0":
                self.meanings = d
            elif t in ("au00", "au01"):
                at, rate, blocks = sound_blocks(d)
                if at != len(self.sound[0]) // 16 * 28 or self.rate not in (None, rate):
                    raise ValueError(f"a sound at {at}, not {len(self.sound[0]) // 16 * 28}")
                self.rate = rate
                for c in range(2):
                    self.sound[c] += blocks[c]
            elif t == "MDEC":
                w, h, n = struct.unpack_from(">HHI", d)
                if n != len(self.pictures):
                    raise ValueError(f"picture {n}, not {len(self.pictures)}")
                self.pictures.append((w, h, d[8:]))
            else:
                raise ValueError(f"unknown chunk {t}")

    def wav(self):
        return vag.to_wav([bytes(c) for c in self.sound], self.rate)

    def check(self):
        """Every picture's codes end where the picture does."""
        for n, (w, h, d) in enumerate(self.pictures):
            _, used, codes = mdec.unpack(d, w, h, self.meanings)
            if not 0 <= len(d) - used < 4:
                raise ValueError(f"picture {n}: {len(d) - used} bytes are left")
        seconds = len(self.sound[0]) / 16 * 28 / self.rate
        w, h, _ = self.pictures[0]
        return (f"{len(self.pictures)} pictures of {w}x{h}, {len(self.pictures) / FPS:.1f} s; "
                f"sound {self.rate} Hz, {seconds:.1f} s")


def is_movie(path):
    return path.endswith((".WVE", ".FSV"))


def _check_one(args):
    v, path, lba, size = args
    with open(disc.track_path(v), "rb") as f:
        f.seek(lba * disc.SECTOR)
        n = (size + 2047) // 2048
        data = disc.Track(f.read(n * disc.SECTOR)).user(0, n)[:size]
    try:
        return v, path, Movie(data).check(), True
    except (ValueError, struct.error) as e:
        return v, path, f"{type(e).__name__}: {e}", False


def cmd_check(versions):
    mdec._need()
    jobs = []
    for v in versions:
        with open(disc.track_path(v), "rb") as f:
            jobs += [(v, p, lba, n) for p, lba, n in sorted(disc.walk_iso(disc.Track(f.read()))[0]) if is_movie(p)]
    bad = 0
    with ProcessPoolExecutor(mp_context=multiprocessing.get_context("fork")) as pool:
        for v, path, what, ok in pool.map(_check_one, jobs):
            print(f"{v} {path}: {what}")
            bad += not ok
    if bad:
        sys.exit(f"movies: {bad} FAILED")
    print(f"movies: all {len(jobs)} decode")


def cmd_export(path, outdir, every=1):
    with open(path, "rb") as f:
        m = Movie(f.read())
    os.makedirs(outdir, exist_ok=True)
    with open(os.path.join(outdir, "sound.wav"), "wb") as f:
        f.write(m.wav())
    import images
    for n in range(0, len(m.pictures), every):
        w, h, d = m.pictures[n]
        with open(os.path.join(outdir, f"{n:05}.png"), "wb") as f:
            f.write(images.write_rgb(mdec.picture(d, w, h, m.meanings), w, h))
    print(m.check())


def main():
    if sys.argv[1:2] == ["check"]:
        return cmd_check(sys.argv[2:] or list(disc.VERSIONS))
    if sys.argv[1:2] == ["export"] and len(sys.argv) in (4, 5):
        return cmd_export(sys.argv[2], sys.argv[3], int(sys.argv[4]) if len(sys.argv) > 4 else 1)
    sys.exit(__doc__)


if __name__ == "__main__":
    main()
