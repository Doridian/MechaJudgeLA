#!/usr/bin/env python3
"""The game's files as ones that can be read and changed, and back byte for
byte (docs/ASSETS.md).

    assets.py extract <version>     assets/disc/files/ to assets/game/
    assets.py build <version> <dir> the files made from assets/game/, those
                                    that have changed since they were last made
    assets.py test [<version> ...]  every file of the original discs there and
                                    back (all three if none is named)
    assets.py selftest

assets/game/ has a directory for each file it has a converter for, named as
the file: .MIS (tools/mission.py), .LSC, .DEM, and eu's .VKH, .VKB and .SPX.
What each is made of is in docs/ASSETS.md.  make assets extracts them, and
from then on make builds the disc with what is made from them.
"""
import multiprocessing
import os
import shutil
import struct
import sys
import tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import disc  # noqa: E402
import edited  # noqa: E402
import images  # noqa: E402
import mdec  # noqa: E402
import mission  # noqa: E402
import mission_files  # noqa: E402
import rpn  # noqa: E402
import vag  # noqa: E402
from cstruct import Structs  # noqa: E402

GAME = edited.GAME
NEW = GAME + ".new"  # until all of it is there
_structs = {}


def structs():
    """us's structs: what the files have is the same in every version."""
    if "us" not in _structs:
        _structs["us"] = Structs("us")
    return _structs["us"]


def pool_of():
    # fork: the discs and the structs are already read
    return ProcessPoolExecutor(mp_context=multiprocessing.get_context("fork"))


def read(path):
    with open(path, "rb") as f:
        return f.read()


def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)


# --- .MIS

def extract_mission(data, out):
    return mission.Mission.parse(data).extract(out, structs())


def load_mission(src):
    return mission.Mission.load(src, structs())


def build_mission(src):
    return load_mission(src).build()


# --- .LSC, a loading screen: 14FA8.c's UnkStruct_80025370, the sizes of the
# screen's left and right halves, then the halves (UnkStruct_800861E4: width,
# height and an MDEC picture)

def extract_screen(data, out):
    a, b = struct.unpack_from("<2I", data)
    assert 8 + a + b == len(data)
    halves, size = [data[8:8 + a], data[8 + a:]], struct.unpack_from("<2H", data, 8)
    for name, half in zip(("left", "right"), halves):
        assert struct.unpack_from("<2H", half) == size
        write(os.path.join(out, name + ".bs"), half[4:])
    write(os.path.join(out, "size.yaml"), mission.dump_yaml(list(size)))
    if mdec._lib:
        w, h = size
        left, right = (mdec.picture(half[4:], w, h) for half in halves)
        rows = b"".join(p[y * w * 3:(y + 1) * w * 3] for y in range(h) for p in (left, right))
        write(os.path.join(out, "screen.png"), images.write_rgb(rows, w * 2, h))
    return Counter({("LSC", "typed"): 1})


def build_screen(src):
    w, h = mission.load_yaml(os.path.join(src, "size.yaml"))
    halves = [read(os.path.join(src, name + ".bs")) for name in ("left", "right")]
    path = os.path.join(src, "screen.png")
    if os.path.exists(path) and mdec._lib:
        rgb, pw, ph = images.read_rgb(read(path))
        assert (pw, ph) == (w * 2, h), f"the screen is {pw} by {ph}, not {w * 2} by {h}"
        for i in range(2):
            half = b"".join(rgb[(y * pw + i * w) * 3:(y * pw + i * w + w) * 3] for y in range(h))
            if half != mdec.picture(halves[i], w, h):
                halves[i] = mdec.from_rgb(half, w, h, len(halves[i])).ljust(len(halves[i]), b"\0")
    halves = [struct.pack("<2H", w, h) + p for p in halves]
    return struct.pack("<2I", *map(len, halves)) + b"".join(halves)


# --- .DEM, a demo's recording: 48F14.h's UnkStruct_80059BFC, each player's
# runs of frames with the same buttons, and the runs of frames that took the
# same time

# the bits of a run's buttons, by the pad's button that sets each (EB18.c's
# func_8001E620, with the buttons as func_8001E588 has them at first; the
# upper half of what it returns)
BUTTONS = {0x4000: "UP", 0x8000: "DOWN", 0x1000: "LEFT", 0x2000: "RIGHT",
           0x0400: "CROSS", 0x0800: "SQUARE", 0x0200: "CIRCLE", 0x0100: "TRIANGLE",
           0x0040: "L1", 0x0080: "R1", 0x0010: "L2", 0x0020: "R2", 0x0008: "START", 0x0004: "SELECT"}
BITS = {name: bit for bit, name in BUTTONS.items()}


def buttons_of(bits):
    assert not bits & ~sum(BUTTONS), f"0x{bits:04X}: no button has these bits"
    return [name for bit, name in BUTTONS.items() if bits & bit]


def buttons_text(count, bits):
    # (a list ends with a run of 0 frames, whatever its buttons are)
    if not count or bits & ~sum(BUTTONS):
        return f"0x{bits:04X}"
    return " ".join(buttons_of(bits)) or "-"


def buttons_bits(text):
    text = str(text).strip()
    if text[:1].isdigit():
        return int(text, 0)
    return sum({BITS[name] for name in text.split() if name != "-"})


def read_demo(data):
    """demo: its head; players: each one's [[frames, buttons' bits]]; times:
    [[frames, how long each took]]."""
    s = structs()
    size = s.size("UnkStruct_80059BFC")
    head = s.read("UnkStruct_80059BFC", data[:size])
    at, players = size, []
    for i in range(head["unk0"]):
        n = head["unk8"][i]
        players.append([list(run) for run in struct.iter_unpack("<2H", data[at:at + n * 4])])
        at += n * 4
    return {"demo": head, "players": players, "times": [list(x) for x in struct.iter_unpack("<2B", data[at:])]}


def write_demo(v):
    head = v["demo"]
    assert len(v["players"]) == head["unk0"]
    for i, runs in enumerate(v["players"]):
        head["unk8"][i] = len(runs)
    out = structs().write("UnkStruct_80059BFC", head)
    for runs in v["players"]:
        out += b"".join(struct.pack("<2H", *run) for run in runs)
    return out + b"".join(map(bytes, v["times"]))


def extract_demo(data, out):
    v = read_demo(data)
    v["players"] = [[[n, buttons_text(n, b)] for n, b in runs] for runs in v["players"]]
    write(os.path.join(out, "demo.yaml"),
          b"# A demo's recording (docs/ASSETS.md, \"Demos\").  Each player's runs: how many\n"
          b"# frames, and the buttons held.  The times: how many frames, and how long each\n"
          b"# took.\n" + mission.dump_yaml(v))
    return Counter({("DEM", "typed"): 1})


def build_demo(src):
    v = mission.load_yaml(os.path.join(src, "demo.yaml"))
    v["players"] = [[[n, buttons_bits(b)] for n, b in runs] for runs in v["players"]]
    return write_demo(v)


def selftest_demo():
    """A made-up recording, there and back."""
    head = structs().read("UnkStruct_80059BFC", bytes(structs().size("UnkStruct_80059BFC")))
    head["unk0"], head["unk8"] = 2, [3, 2]
    data = write_demo({"demo": head, "players": [[[2, 0], [3, 0x4408], [0, 0x1401]], [[5, 0x0003], [0, 0]]],
                       "times": [[4, 8], [1, 20]]})
    with tempfile.TemporaryDirectory() as tmp:
        extract_demo(data, tmp)
        text = read(os.path.join(tmp, "demo.yaml")).decode()
        assert "UP CROSS START" in text and "0x1401" in text and "0x0003" in text
        assert build_demo(tmp) == data
    assert buttons_bits("CROSS UP") == 0x4400 and buttons_bits("-") == 0
    print("selftest: a demo's recording there and back")


# --- eu's XLATBANK, the sounds of its language menu: a mission's Cshd, Cvkh
# and Cvkb on their own (670C4's func_80077110_eu gives them those kinds)

BANK = {".SPX": "Cshd", ".VKH": "Cvkh", ".VKB": "Cvkb"}


def bank_files(load, path):
    """The three together: they need each other."""
    base = os.path.splitext(path)[0]
    m = mission.Mission()
    for ext, kind in BANK.items():
        f = mission.File(kind, 0)
        f.data = load(base + ext)
        m.files.append(f)
    return m


def extract_bank(data, out, load, path):
    m = bank_files(load, path)
    ctx = mission_files.Context(structs(), m)
    f = ctx.file(BANK[os.path.splitext(path)[1]], 0)
    files, typed = mission_files.extract(f, ctx)
    for name, content in files.items():
        name = name[1:] if name[0] == "/" else "bank" + name
        write(os.path.join(out, name), content if isinstance(content, bytes) else mission.dump_yaml(content))
    return Counter({(os.path.splitext(path)[1][1:], "typed" if typed else "bytes"): 1})


def build_bank(src):
    ext = os.path.splitext(src)[1]
    m = mission.Mission()
    for kind in (BANK.values() if ext == ".VKH" else (BANK[ext],)):
        m.files.append(mission.File(kind, 0))
    ctx = mission_files.Context(structs(), m)

    def files(path):
        return {("." + n.split(".", 1)[1] if n.startswith("bank") else "/" + n):
                mission.load_yaml(os.path.join(path, n)) if n.endswith(".yaml") else read(os.path.join(path, n))
                for n in os.listdir(path)}
    if ext == ".VKH":  # (where its samples are)
        f = ctx.file("Cvkb", 0)
        f.data = mission_files.build(f, files(src[:-4] + ".VKB"), ctx)
    f = ctx.file(BANK[ext], 0)
    return mission_files.build(f, files(src), ctx)


CONVERTERS = {
    ".MIS": (extract_mission, build_mission),
    ".LSC": (extract_screen, build_screen),
    ".DEM": (extract_demo, build_demo),
    ".VKB": (extract_bank, build_bank),
    ".VKH": (extract_bank, build_bank),
    ".SPX": (extract_bank, build_bank),
}


def convert(path, load, out):
    """A file of the disc into the directory out."""
    ex, _ = CONVERTERS[os.path.splitext(path)[1]]
    if ex is extract_bank:
        return ex(load(path), out, load, path)
    return ex(load(path), out)


def make(path, src, build=None):
    try:
        return (build or CONVERTERS[os.path.splitext(path)[1]][1])(src)
    except (KeyError, FileNotFoundError, TypeError, ValueError, AssertionError, struct.error) as e:
        raise RuntimeError(f"{src}: {type(e).__name__}: {e}\n(if a struct's fields changed since it was extracted, "
                           "extract it again: make assets; copy what you changed first)") from e


# --- the tree's version

def disc_files():
    return sorted(e["file"] for e in disc.load_layout()["entries"]
                  if "file" in e and os.path.splitext(e["file"])[1] in CONVERTERS)


def original(path):
    return read(os.path.join(disc.ASSETS, "files", path))


def _extract_one(path):
    return convert(path, original, os.path.join(NEW, path))


def cmd_extract(v):
    assert disc.load_layout()["version"] == v, f"assets/disc/ isn't {v}'s"
    edited.check()
    for d in (GAME, NEW):
        if os.path.isdir(d):
            shutil.rmtree(d)
    structs()
    stats, files = Counter(), disc_files()
    with pool_of() as pool:
        for s in pool.map(_extract_one, files):
            stats += s
    edited.record(NEW)
    os.rename(NEW, GAME)
    print(f"assets/game: {len(files)} files of {v}'s disc")
    report(stats)


def report(stats):
    left = [f"{n} {kind} ({how})" for (kind, how), n in sorted(stats.items()) if how != "typed"]
    total = sum(stats.values())
    print(f"  {sum(n for (_, how), n in stats.items() if how == 'typed')} of the {total} files in them typed"
          + (f"; not (all) typed yet: {', '.join(left)}" if left else ""))


def newest(src):
    out = os.path.getmtime(src)
    for d, _, fs in os.walk(src):
        out = max([out, os.path.getmtime(d)] + [os.path.getmtime(os.path.join(d, f)) for f in fs])
    return out


def _build_one(args):
    path, out = args
    data = make(path, os.path.join(GAME, path))
    write(out, data)
    return path, data == original(path)


def cmd_build(v, outdir):
    """The files in outdir that differ from the disc's are what disc.py takes;
    outdir/.stamp is touched only if one was made again."""
    os.makedirs(outdir, exist_ok=True)
    todo, files = [], [p for p in disc_files() if os.path.isdir(os.path.join(GAME, p))]
    for path in files:
        out, src = os.path.join(outdir, path), os.path.join(GAME, path)
        when = newest(src)
        if path.endswith(".VKH"):
            when = max(when, newest(src[:-4] + ".VKB"))
        if not os.path.exists(out) or os.path.getmtime(out) < when:
            todo.append((path, out))
    gone = [os.path.join(d, f) for d, _, fs in os.walk(outdir) for f in fs
            if f != ".stamp" and os.path.relpath(os.path.join(d, f), outdir) not in files]
    for path in gone:
        os.remove(path)
    if todo:
        structs()
        with pool_of() as pool:
            for path, same in pool.map(_build_one, todo):
                if not same:
                    print(f"{path}: not the original's any more")
    if todo or gone or not os.path.exists(os.path.join(outdir, ".stamp")):
        write(os.path.join(outdir, ".stamp"), b"")


# --- the round trip over the original discs

def _test_one(args):
    v, path = args
    with tempfile.TemporaryDirectory(dir=os.path.join(disc.ROOT, "build")) as tmp:
        out = os.path.join(tmp, path)
        try:
            stats = convert(path, _loaders[v], out)
            if path.endswith(".VKH"):  # (it is made with its samples)
                convert(path[:-4] + ".VKB", _loaders[v], out[:-4] + ".VKB")
            return v, path, stats, make(path, out) == _loaders[v](path)
        except (RuntimeError, AssertionError, ValueError, struct.error) as e:
            return v, path, Counter(), f"{type(e).__name__}: {e}"


_loaders = {}


def cmd_test(versions):
    os.makedirs(os.path.join(disc.ROOT, "build"), exist_ok=True)
    jobs = []
    for v in versions:
        track = disc.Track(read(disc.track_path(v)))
        files = {p.lstrip("/"): (lba, n) for p, lba, n in disc.walk_iso(track)[0]}

        def load(path, track=track, files=files):
            lba, n = files[path]
            return track.user(lba, (n + 2047) // 2048)[:n]
        _loaders[v] = load
        jobs += [(v, p) for p in sorted(files) if os.path.splitext(p)[1] in CONVERTERS]
    structs()
    bad, count, stats = [], Counter(), {v: Counter() for v in versions}
    with pool_of() as pool:
        for v, path, s, ok in pool.map(_test_one, jobs):
            count[v] += 1
            stats[v] += s
            if ok is not True:
                bad.append(f"{v} {path}: {ok if ok else 'differs'}")
    for v in versions:
        print(f"{v}: {count[v]} files extracted and made again")
        report(stats[v])
    if bad:
        sys.exit("\n".join(["assets: FAILED"] + bad))
    print("assets: every file comes back byte for byte")


def selftest():
    edited.selftest()
    for m in (rpn, vag, images, mdec):
        m.selftest()
    selftest_demo()
    mission.selftest(structs())


def main():
    cmd = sys.argv[1:2]
    if cmd == ["selftest"]:
        return selftest()
    if cmd == ["test"]:
        return cmd_test(sys.argv[2:] or list(disc.VERSIONS))
    if cmd == ["extract"] and len(sys.argv) == 3:
        return cmd_extract(sys.argv[2])
    if cmd == ["build"] and len(sys.argv) == 4:
        return cmd_build(sys.argv[2], sys.argv[3])
    sys.exit(__doc__)


if __name__ == "__main__":
    main()
