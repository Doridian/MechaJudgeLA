#!/usr/bin/env python3
"""A mission file (.MIS) as the files, speeches and music in it, and back
byte for byte (docs/ASSETS.md, "Missions").

    mission.py extract <file.MIS> <dir>
    mission.py build <dir> <file.MIS>
    mission.py ls <file.MIS>

The container is what 190BC's stream reads: buffers of 0x6000 bytes, chunks
in them (a tag, the chunk's size, its data), none crossing from one buffer
into the next.  In order:

- CTRL: how long the three parts are;
- the mission's own files, each a SHOC/SHDR chunk (its kind, number, size
  and texts) and its data in SHOC/SDAT chunks of up to 0x1000 bytes;
- the speeches: a SWVR chunk (the name), the pictures with it (CANM), the
  sound (VAGB, one or two);
- the music: the same with VAGM chunks, a buffer each;
- FILL wherever the next chunk doesn't fit, or a speech starts.

So a mission is <dir>/mission.yaml, which lists the files and the speeches in
their order, and a file for each: tools/mission_files.py knows their kinds.
What the mastering tool left in the FILLs (old memory) is kept in fills.bin.
Building puts it back where the space it was in is still the same, and zeros
elsewhere, so an unchanged mission rebuilds to the same bytes, and a changed
one has its chunks and offsets where they belong.
"""
import os
import struct
import sys
from collections import Counter

import yaml

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mission_files  # noqa: E402
import rpn  # noqa: E402
import vag  # noqa: E402

BUFFER = 0x6000     # 190BC's STREAM_SIZE
SDAT_SIZE = 0x1000  # an SDAT chunk's most, with its header
SPEECH_SIZE = 0x5FC0  # a VAGB chunk's most
MUSIC_SIZE = 0x2FC0   # each side's of a VAGM chunk
SPEECH_RATE = 11025   # (13B14's func_80023F08: pitch 0x400)
MUSIC_RATE = 14260    # (13B14's func_800244A4)
# a file header's unk14 (what its block is allocated with) by kind, as the
# discs have it
UNK14 = {k: 1 for k in ("Ctdt", "Cvkb", "Cmic", "Cctr", "Cpyr", "Csfx")}
UNK14["Cact"] = 3

Loader = getattr(yaml, "CSafeLoader", yaml.SafeLoader)
Dumper = getattr(yaml, "CSafeDumper", yaml.SafeDumper)


def tag(b):
    return b[::-1].decode("latin1")


def untag(t):
    return t.encode("latin1")[::-1]


def u32(b, o=0):
    return struct.unpack_from("<I", b, o)[0]


def load_yaml(path):
    with open(path) as f:
        return yaml.load(f, Loader=Loader)


def dump_yaml(value):
    # (leaves on a line of their own)
    return yaml.dump(value, Dumper=Dumper, sort_keys=False, default_flow_style=None, width=110,
                     allow_unicode=True).encode()


def chunks(data):
    """(offset, tag, chunk) of each, a FILL's to its buffer's end."""
    i = 0
    while i < len(data):
        t = data[i:i + 4]
        end = (i // BUFFER + 1) * BUFFER if t == b"LLIF" else i + u32(data, i + 4)
        assert i + 4 <= end <= (i // BUFFER + 1) * BUFFER, f"0x{i:X}: chunk {tag(t)} goes past its buffer"
        yield i, tag(t), data[i:end]
        i = end


class File:
    """One of the mission's own: its kind (four letters), its number, the
    places of its three texts in the RPNS file, its two own texts, its data."""

    def __init__(self, kind, id_, refs=(None,) * 3, texts=(b"\0", b"\0"), unk14=None):
        self.kind, self.id = kind, id_
        self.refs, self.texts = refs, texts
        self.unk14 = UNK14.get(kind, 2) if unk14 is None else unk14
        self.data = b""


class Speech:
    def __init__(self, name):
        self.name = name        # the SWVR chunk's 16 bytes
        self.pictures = []      # the CANM chunks' data
        self.sound = b""
        self.music = []         # the VAGM chunks' (left, right)


class Mission:
    def __init__(self):
        self.files, self.speeches, self.fills = [], [], {}

    # --- the container

    @classmethod
    def parse(cls, data):
        m = cls()
        assert len(data) % BUFFER == 0 and data[:4] == untag("CTRL"), "not a mission file"
        music, speech, own = struct.unpack_from("<3I", data, 12)
        assert own + speech + music == len(data) and u32(data, 8) == 0, "CTRL doesn't add up"
        left, now = 0, None
        for at, t, c in chunks(data):
            if t == "SHOC":
                if c[16:20] == untag("SHDR"):
                    unk14, kind, id_, size, a, b, d, n1, n2 = struct.unpack_from("<I4s7I", c, 20)
                    now = File(tag(kind), id_, tuple(None if x == 0xFFFFFFFF else x for x in (a, b, d)),
                               (c[56:56 + n1], c[56 + n1:56 + n1 + n2]), unk14)
                    left = size
                    parts = []
                    m.files.append(now)
                else:
                    parts.append(c[20:])
                    left -= len(c) - 20
                    if left == 0:
                        now.data = b"".join(parts)
            elif t == "SWVR":
                now = Speech(c[20:36])
                m.speeches.append(now)
            elif t == "CANM":
                now.pictures.append(c[8:])
            elif t == "VAGB":
                now.sound += c[24:]
            elif t == "VAGM":
                now.music.append((c[28:28 + MUSIC_SIZE], c[28 + MUSIC_SIZE:]))
            elif t == "FILL":
                junk = c[8:].rstrip(b"\0")
                if junk:
                    m.fills[at] = junk
            else:
                assert t == "CTRL", f"0x{at:X}: unknown chunk {t}"
        return m

    def build(self):
        out = bytearray()

        def fill():
            space = -len(out) % BUFFER
            if space:
                junk = self.fills.get(len(out), b"")
                out.extend((b"LLIF" + struct.pack("<I", space))[:space])
                if space > 8:
                    out.extend(junk.ljust(space - 8, b"\0") if len(junk) <= space - 8 else bytes(space - 8))

        def put(t, *parts):
            size = 8 + sum(map(len, parts))
            assert size <= BUFFER, f"a {t} chunk of 0x{size:X} bytes doesn't fit a buffer"
            if len(out) % BUFFER + size > BUFFER:
                fill()
            out.extend(untag(t) + struct.pack("<I", size))
            for p in parts:
                out.extend(p)

        put("CTRL", bytes(16))
        for n, f in enumerate(self.files):
            # (the last file, the Cctr that starts the mission, has this)
            unk8 = struct.pack("<II", 0x280000 if n == len(self.files) - 1 else 0, 0)
            pad = bytes(2) if f.kind == "RPNS" else b"\0COH"[1:]
            texts = f.texts[0] + f.texts[1]
            texts += pad[:-len(texts) % 4]
            refs = [0xFFFFFFFF if x is None else x for x in f.refs]
            put("SHOC", unk8, untag("SHDR"), struct.pack("<I4s7I", f.unk14, untag(f.kind), f.id, len(f.data), *refs,
                                                         len(f.texts[0]), len(f.texts[1])), texts)
            for i in range(0, len(f.data), SDAT_SIZE - 20):
                put("SHOC", unk8, untag("SDAT"), f.data[i:i + SDAT_SIZE - 20])
        fill()
        own = len(out)
        for s in self.speeches:
            if s.music:
                break
            self._put_speech(s, put)
            fill()
        speech = len(out) - own
        for s in self.speeches:
            if s.music:
                self._put_speech(s, put)
                fill()
        struct.pack_into("<3I", out, 12, len(out) - own - speech, speech, own)
        return bytes(out)

    @staticmethod
    def _put_speech(s, put):
        put("SWVR", bytes(8), untag("FILE"), s.name)
        for p in s.pictures:
            put("CANM", p)
        n = (len(s.sound) + SPEECH_SIZE - 1) // SPEECH_SIZE
        for i in range(n):
            put("VAGB", struct.pack("<II4sHH", 2, 0, untag("VAGB"), n, i + 1),
                s.sound[i * SPEECH_SIZE:(i + 1) * SPEECH_SIZE])
        for i, (left, right) in enumerate(s.music):
            put("VAGM", struct.pack("<II4sHHI", 0, 0, untag("VAGM"), len(s.music), i, MUSIC_SIZE), left, right)

    def speech_places(self):
        """Where each speech's SWVR is, from the mission's own files' end."""
        at, out = 0, []
        for s in self.speeches:
            out.append(at)
            size = 0
            # (as put() does)
            for n in [36] + [8 + len(p) for p in s.pictures] + \
                    [24 + len(s.sound[i:i + SPEECH_SIZE]) for i in range(0, len(s.sound), SPEECH_SIZE)] + \
                    [28 + 2 * MUSIC_SIZE] * len(s.music):
                if size % BUFFER + n > BUFFER:
                    size += -size % BUFFER
                size += n
            at += size + -size % BUFFER
        return out

    # --- the directory

    def extract(self, outdir, structs):
        """Writes the directory; every file that comes back from its text is
        written so, any other as its bytes (returned: Counter of both)."""
        stats = Counter()
        os.makedirs(outdir, exist_ok=True)
        texts = RpnTexts.parse(next((f.data for f in self.files if f.kind == "RPNS"), b"\0\0\0\0"))
        ctx = mission_files.Context(structs, self)
        lines, groups, seen = [], {}, Counter()
        for f in self.files:
            seen[f.kind, f.id] += 1
            n = seen[f.kind, f.id]
            name = f"{f.kind} {f.id}" + (f"-{n}" if n > 1 else "")
            e = {"file": name}
            if f.kind == "RPNS":
                assert f.refs == (None,) * 3 and texts.data() == f.data, "the RPNS file isn't a list of texts"
                e["texts"] = [rpn.disassemble(t) for t in texts.texts]
                stats[f.kind, "typed"] += 1
                lines.append(e)
                continue
            refs = [texts.index(r) for r in f.refs]
            if any(r is not None for r in refs):
                e["refs"] = refs
            if f.texts != (b"\0", b"\0"):
                e["own"] = [rpn.disassemble(t) for t in f.texts]
                assert [rpn.assemble(t) for t in e["own"]] == list(f.texts)
            if f.unk14 != UNK14.get(f.kind, 2):
                e["unk14"] = f.unk14
            lines.append(e if len(e) > 1 else name)
            files, typed = mission_files.extract(f, ctx)
            stats[f.kind, typed or "bytes"] += 1
            key = name.split(" ")[1]
            if typed and f.kind in mission_files.GROUPED:
                groups.setdefault(f.kind, {})[key] = files
                continue
            for ext, content in files.items():
                path = os.path.join(outdir, f.kind, key + ext)
                os.makedirs(os.path.dirname(path), exist_ok=True)
                with open(path, "wb") as out:
                    out.write(content if isinstance(content, bytes) else dump_yaml(content))
        for kind, group in groups.items():
            with open(os.path.join(outdir, kind + ".yaml"), "wb") as out:
                out.write(dump_yaml(group))
        speeches = []
        for s in self.speeches:
            name = s.name.split(b"\0")[0].decode("ascii")
            e = {"speech" if not s.music else "music": name}
            rest = s.name[len(name) + 1:]
            if rest.strip(b"\0"):
                e["rest"] = rest.hex()
            base = os.path.join(outdir, "speech" if not s.music else "music", name)
            os.makedirs(os.path.dirname(base), exist_ok=True)
            if s.music:
                wav = vag.to_wav([b"".join(x[0] for x in s.music), b"".join(x[1] for x in s.music)], MUSIC_RATE)
            else:
                wav = vag.to_wav([s.sound], SPEECH_RATE)
            with open(base + ".wav", "wb") as out:
                out.write(wav)
            if s.pictures:
                e["pictures"] = [mission_files.canm_header(p) for p in s.pictures]
                with open(base + ".canm", "wb") as out:
                    out.write(b"".join(p[mission_files.CANM_HEADER:] for p in s.pictures))
            speeches.append(e if len(e) > 1 or s.music else name)
        with open(os.path.join(outdir, "mission.yaml"), "wb") as out:
            out.write(b"# A mission (tools/mission.py; docs/ASSETS.md, \"Missions\"): its files in\n"
                      b"# their order, then its speeches and music.\n")
            out.write(dump_yaml({"files": lines, "speeches": speeches}))
        if self.fills:
            with open(os.path.join(outdir, "fills.bin"), "wb") as out:
                for at, junk in self.fills.items():
                    out.write(struct.pack("<II", at, len(junk)) + junk)
        return stats

    @classmethod
    def load(cls, indir, structs):
        m = cls()
        top = load_yaml(os.path.join(indir, "mission.yaml"))
        path = os.path.join(indir, "fills.bin")
        if os.path.exists(path):
            with open(path, "rb") as f:
                b = f.read()
            i = 0
            while i < len(b):
                at, n = struct.unpack_from("<II", b, i)
                m.fills[at] = b[i + 8:i + 8 + n]
                i += 8 + n

        def read(*parts):
            with open(os.path.join(indir, *parts), "rb") as f:
                return f.read()

        for e in top["speeches"]:
            e = e if isinstance(e, dict) else {"speech": e}
            name = e.get("speech", e.get("music"))
            s = Speech((name.encode("ascii") + b"\0" + bytes.fromhex(e.get("rest", ""))).ljust(16, b"\0"))
            assert len(s.name) == 16, f"{name}: a speech's name has at most 15 letters"
            if "music" in e:
                left, right = vag.from_wav(read("music", name + ".wav"))
                size = -(-max(len(left), len(right)) // MUSIC_SIZE) * MUSIC_SIZE
                left, right = left.ljust(size, b"\0"), right.ljust(size, b"\0")
                s.music = [(left[i:i + MUSIC_SIZE], right[i:i + MUSIC_SIZE]) for i in range(0, size, MUSIC_SIZE)]
            else:
                s.sound, = vag.from_wav(read("speech", name + ".wav"))
            if "pictures" in e:
                frames, i = read("speech", name + ".canm"), 0
                for h in e["pictures"]:
                    head = bytes.fromhex(h)
                    n = mission_files.canm_size(head)
                    s.pictures.append(head + frames[i:i + n])
                    i += n
            m.speeches.append(s)

        texts, groups, sources = RpnTexts([]), {}, []
        for e in top["files"]:
            e = e if isinstance(e, dict) else {"file": e}
            kind, key = e["file"].split(" ")
            f = File(kind, int(key.split("-")[0]), unk14=e.get("unk14"))
            if "own" in e:
                f.texts = tuple(rpn.assemble(t) for t in e["own"])
            if kind == "RPNS":
                texts = RpnTexts([rpn.assemble(t) for t in e["texts"]])
                f.data = texts.data()
            else:
                f.refs = tuple(texts.place(r) for r in e.get("refs", [None] * 3))
            m.files.append(f)
            sources.append(key)
        listings = {}

        def listing(kind):
            """{a file's number: its files' extensions, or /names}"""
            if kind not in listings:
                out = listings[kind] = {}
                base = os.path.join(indir, kind)
                for name in os.listdir(base) if os.path.isdir(base) else ():
                    key, dot, ext = name.partition(".")
                    if os.path.isdir(os.path.join(base, name)):
                        out.setdefault(key, []).extend("/" + x for x in os.listdir(os.path.join(base, name)))
                    else:
                        out.setdefault(key, []).append(dot + ext)
            return listings[kind]

        ctx = mission_files.Context(structs, m)
        later = []
        for f, key in zip(m.files, sources):
            if f.kind == "RPNS":
                continue
            if f.kind not in groups:
                path = os.path.join(indir, f.kind + ".yaml")
                groups[f.kind] = {str(k): v for k, v in load_yaml(path).items()} if os.path.exists(path) else {}
            if key in groups[f.kind]:
                files = groups[f.kind][key]
            else:
                base = os.path.join(indir, f.kind)
                files = {}
                for name in listing(f.kind).get(key, ()):
                    path = os.path.join(base, key + name)
                    files[name] = load_yaml(path) if name == ".yaml" else read(f.kind, key + name)
            later.append((f, files))
        # what another file's converter looks at goes first
        for f, files in sorted(later, key=lambda x: x[0].kind not in mission_files.FIRST):
            f.data = mission_files.build(f, files, ctx)
            f.data += bytes(-len(f.data) % 4)  # (every file is whole words)
        return m


class RpnTexts:
    """The RPNS file: texts one after the other, each said once, then an
    empty one (and zeros to a whole number of words), which whatever has no
    text points to."""

    def __init__(self, texts):
        self.texts, self.at = texts, []
        at = 0
        for t in texts:
            self.at.append(at)
            at += len(t)
        self.at.append(at)

    @classmethod
    def parse(cls, data):
        texts, i = [], 0
        while data[i]:
            n = rpn.length(data, i)
            texts.append(data[i:i + n])
            i += n
        return cls(texts)

    def data(self):
        out = b"".join(self.texts)
        return out + bytes(4 - len(out) % 4)

    def index(self, at):
        """The number of the text at a place, None for the empty one."""
        n = self.at.index(at)
        return None if n == len(self.texts) else n

    def place(self, n):
        return self.at[-1 if n is None else n]


def test(data, structs, tmp):
    """data extracted to tmp and rebuilt: the Counter of its files."""
    m = Mission.parse(data)
    assert m.build() == data, "the container doesn't rebuild"
    stats = m.extract(tmp, structs)
    again = Mission.load(tmp, structs)
    for a, b in zip(m.files, again.files):
        assert a.data == b.data and (a.refs, a.texts) == (b.refs, b.texts), f"{a.kind} {a.id} doesn't rebuild"
    assert again.build() == data, "the mission doesn't rebuild"
    return stats


def selftest(structs):
    """A made-up mission there and back, and one with a file grown."""
    import tempfile
    texts = [rpn.assemble(t) for t in ("5 G@ 3 >=", "1 2 V!")]
    m = Mission()
    m.files.append(File("RPNS", 1))
    m.files[0].data = RpnTexts(texts).data()
    model = mission_files.join_chunks([
        ("4DVL", struct.pack("<II", 1, 2) + struct.pack("<8h", 1, -2, 3, 0, 4, 5, 6, 0)),
        ("3DRL", struct.pack("<II", 1, 1) + struct.pack("<2h", 7, 0))])
    empty = RpnTexts(texts).at[-1]
    for i in range(12):
        f = File("Cobj", i + 1, (0, RpnTexts(texts).at[1], empty))
        f.data = model * (i * 13 + 1)
        m.files.append(f)
    m.files.append(File("Cctr", 1, (empty,) * 3))
    m.files[-1].data = bytes(20)
    block = bytes((2, 0)) + bytes(range(14))
    for i in range(3):
        s = Speech(f"{i}.stream".encode().ljust(16, b"\0"))
        s.sound = bytes(16) + block * (2000 * i + 5) + bytes((0, 1)) + bytes(14)
        m.speeches.append(s)
    s = Speech(b"tune.str".ljust(16, b"\0"))
    s.music = [(block * (MUSIC_SIZE // 16), bytes(MUSIC_SIZE))] * 3
    m.speeches.append(s)
    data = m.build()
    # what the tool that made it left in a FILL
    at, t, c = next(x for x in chunks(data) if x[1] == "FILL" and len(x[2]) > 100)
    data = data[:at + 20] + b"junk" + data[at + 24:]
    with tempfile.TemporaryDirectory() as tmp:
        test(data, structs, tmp)
        m = Mission.load(tmp, structs)
        m.files[3].data += m.files[3].data
        grown = Mission.parse(m.build())
        assert [f.data for f in grown.files] == [f.data for f in m.files]
        assert grown.speech_places() == m.speech_places()
    print("selftest: a made-up mission comes back from its files, and can grow")


def main():
    from cstruct import Structs
    cmd = sys.argv[1:2]
    if cmd == ["extract"] and len(sys.argv) == 4:
        with open(sys.argv[2], "rb") as f:
            stats = Mission.parse(f.read()).extract(sys.argv[3], Structs())
        for (kind, how), n in sorted(stats.items()):
            print(f"{kind} {how}: {n}")
    elif cmd == ["build"] and len(sys.argv) == 4:
        data = Mission.load(sys.argv[2], Structs()).build()
        with open(sys.argv[3], "wb") as f:
            f.write(data)
    elif cmd == ["ls"] and len(sys.argv) == 3:
        with open(sys.argv[2], "rb") as f:
            m = Mission.parse(f.read())
        for f in m.files:
            print(f"{f.kind} {f.id}: {len(f.data)} bytes")
        for s in m.speeches:
            print(s.name.split(b"\0")[0].decode("ascii") + f": {len(s.sound) + sum(len(a) * 2 for a, _ in s.music)} "
                  f"bytes of sound, {len(s.pictures)} runs of pictures")
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
