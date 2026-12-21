"""The files in a mission (tools/mission.py), kind by kind, as readable
text and back (docs/ASSETS.md, "A mission's files").

extract() gives each file as {extension: YAML value or bytes}, and only if
build() makes the same bytes of it again; a file, or a chunk in one, that
nothing here understands stays its bytes (`.bin`, or `hex:` in the YAML).  A
record's fields come from the game's own headers (tools/cstruct.py), so a
kind whose struct isn't in include/ yet is hex until it is.
"""
import struct

import rpn

EXTENSIONS = (".yaml", ".bin")
GROUPED = {"Cact", "Csac", "Cctr"}  # small ones: one YAML file for all of a kind
FIRST = {"Cvkb"}                    # built before the kinds that look at them
CANM_HEADER = 0x20


class Context:
    def __init__(self, structs, mission):
        self.s, self.mission = structs, mission

    def file(self, kind, id_):
        return next((f for f in self.mission.files if f.kind == kind and f.id == id_), None)


def u32(b, o=0):
    return struct.unpack_from("<I", b, o)[0]


def tag(n):
    return n.to_bytes(4, "big").decode("ascii")


def untag(t):
    return int.from_bytes(t.encode("ascii"), "big")


def canm_header(data):
    return data[:CANM_HEADER].hex()


def canm_size(head):
    """How long the pictures after a CANM chunk's header (190BC.h's canm) are."""
    return head[14] * struct.unpack_from("<H", head, 18)[0]


# --- chunks: a tag, the size with this, then the file's number (`id`) or not

def split_chunks(data):
    out, i = [], 0
    while i < len(data):
        t, n = struct.unpack_from("<II", data, i)
        if n < 8 or i + n > len(data):
            raise ValueError("not chunks")
        out.append((tag(t), data[i + 8:i + n]))
        i += n
    return out


def join_chunks(chunks):
    return b"".join(struct.pack("<II", untag(t), 8 + len(d)) + d for t, d in chunks)


def prefix(s, name, data, at=0):
    """A struct's fields as far as the data goes (a kind that shares its
    struct with others may have a shorter record)."""
    t = s.layout(name)
    n = len(data) - at
    if s.size_of(t) == n:
        return t
    fields = [f for f in t[3] if f[1] + s.size_of(f[2]) <= n]
    return (t[0], n, t[2], fields)


# --- actors: tACT records, by their kind (their fifth byte): the struct what
# makes them reads (3D084's func_8004D6D4, 1ADB4's func_8002AE54, 2B10C's
# func_8003BFD0).  The record starts at the chunk's third word.

RECORDS = {
    0x01: "UnkStruct_80057914", 0x05: "UnkStruct_800378BC", 0x06: "UnkStruct_8002C584",
    0x08: "UnkStruct_8002C584", 0x09: "UnkStruct_80032180", 0x0A: "UnkStruct_80041488",
    0x0B: "UnkStruct_8002DC94", 0x0C: "UnkStruct_80041CC8", 0x0D: "UnkStruct_8002DAA4",
    0x0E: "UnkStruct_80030DE0", 0x10: "UnkStruct_8002FA20", 0x14: "UnkStruct_80039504",
    0x19: "UnkStruct_8002EED8", 0x1A: "UnkStruct_8002AF94", 0x1B: "UnkStruct_8002DFC4",
    0x1C: "UnkStruct_800397AC", 0x1D: "UnkStruct_80030AD4", 0x1E: "UnkStruct_8002C584",
    0x1F: "UnkStruct_80039E8C", 0x20: "UnkStruct_800302E8", 0x21: "UnkStruct_8002C584",
    0x22: "UnkStruct_80041E0C", 0x23: "UnkStruct_80042504", 0x24: "UnkStruct_8002C584",
    0x25: "UnkStruct_800331CC", 0x26: "UnkStruct_80030DE0", 0x50: "UnkStruct_80039CA4",
    0x56: "UnkStruct_8003BFD0", 0x57: "UnkStruct_800767E4", 0x58: "UnkStruct_80073F88",
    0x59: "UnkStruct_800703A8", 0x5A: "UnkStruct_8004C920", 0x5B: "UnkStruct_8003BC7C",
    0x5C: "UnkStruct_8003C590", 0x5D: "UnkStruct_80040DCC", 0x5E: "UnkStruct_80044770",
    0x5F: "UnkStruct_800319D4_2", 0x60: "UnkStruct_80083A10", 0x61: "UnkStruct_80049C38",
    0x62: "UnkStruct_80060838", 0x63: "UnkStruct_8006A918",
}
# these two start 0x14 bytes on, after the start every record has
LATER = {0x62: 0x14, 0x63: 0x14}


def read_record(s, data):
    kind = data[4]
    name = RECORDS.get(kind)
    if name is None or name not in s.types:
        return {"kind": kind, "hex": data.hex()}
    at = LATER.get(kind, 0)
    out = {"kind": kind, "struct": name}
    if at:
        out["start"] = s._read(prefix(s, "UnkStruct_8002A5F4", data[:at]), data[:at])
    out["record"] = s._read(prefix(s, name, data, at), data[at:])
    out["size"] = len(data)
    if write_record(s, out) != data:
        return {"kind": kind, "hex": data.hex()}
    return out


def write_record(s, v):
    if "hex" in v:
        return bytes.fromhex(v["hex"])
    at = LATER.get(v["kind"], 0)
    out = b""
    if at:
        out = bytes(s._write(prefix(s, "UnkStruct_8002A5F4", bytes(at)), v["start"]))
    return out + bytes(s._write(prefix(s, v["struct"], bytes(v["size"]), at), v["record"]))


def extract_actor(f, ctx):
    """tACT, aRSL (the files it uses: kind and number) and, for a Csac (what
    makes actors again and again), tSAC."""
    out = {}
    for t, d in split_chunks(f.data):
        if t == "tACT":
            out["actor"] = read_record(ctx.s, d)
        elif u32(d) != f.id:
            raise ValueError("another file's chunk")
        elif t == "aRSL":
            out["uses"] = [[tag(u32(d, i)), u32(d, i + 4)] for i in range(4, len(d), 8)]
        elif t == "tSAC":
            v = ctx.s.read("UnkStruct_80060E74", struct.pack("<II", untag(t), 8 + len(d)) + d)
            v.pop("unk0")
            out["makes"] = v
        else:
            raise ValueError(t)
    return {".yaml": out}


def build_actor(f, files, ctx):
    v = files[".yaml"]
    id_ = struct.pack("<I", f.id)
    out = [("tACT", write_record(ctx.s, v["actor"]))]
    out.append(("aRSL", id_ + b"".join(struct.pack("<II", untag(k), n) for k, n in v["uses"])))
    if "makes" in v:
        head = {"unk0": untag("tSAC"), "unk4": ctx.s.size("UnkStruct_80060E74"), "unk8": f.id}
        out.append(("tSAC", ctx.s.write("UnkStruct_80060E74", {"unk0": head, **v["makes"]})[8:]))
    return join_chunks(out)


def extract_records(f, ctx):
    """Csfx: the objects' records on their own (2B10C's func_8003BFD0)."""
    return {".yaml": [read_record(ctx.s, d) if t == "tACT" else 1 / 0 for t, d in split_chunks(f.data)]}


def build_records(f, files, ctx):
    return join_chunks([("tACT", write_record(ctx.s, v)) for v in files[".yaml"]])


# --- Cfun: what runs as the mission goes on (39C00's func_80049420, func_80049564)

def extract_functions(f, ctx):
    (t1, fun), (t2, text) = split_chunks(f.data)
    size = ctx.s.size("UnkStruct_80049420")
    if (t1, t2) != ("tFUN", "tEXT") or u32(fun) != f.id or u32(text) != f.id or (len(fun) - 4) % size:
        raise ValueError
    out = []
    end = 4
    for i in range(4, len(fun), size):
        v = ctx.s.read("UnkStruct_80049420", fun[i:i + size])
        for k in ("unkC", "unk10"):
            at = 4 + v[k]
            n = rpn.length(text, at)
            v[k] = rpn.disassemble(text[at:at + n])
            end = at + n
        out.append(v)
    out = {"functions": out}
    if text[end:].strip(b"\0"):
        out["pad"] = text[end:].hex()
    return {".yaml": out}


def build_functions(f, files, ctx):
    v = files[".yaml"]
    id_ = struct.pack("<I", f.id)
    fun, text = b"", b""
    for x in v["functions"]:
        x = dict(x)
        for k in ("unkC", "unk10"):
            t = rpn.assemble(x[k])
            x[k] = len(text)
            text += t
        fun += ctx.s.write("UnkStruct_80049420", x)
    pad = bytes.fromhex(v.get("pad", ""))
    text += pad if len(pad) == -len(text) % 4 else bytes(-len(text) % 4)
    return join_chunks([("tFUN", id_ + fun), ("tEXT", id_ + text)])


# --- Ctos: where each speech is, by its number (190BC's func_80029E20)

def speech_name(s):
    return s.name.split(b"\0")[0].decode("ascii")


def extract_speeches(f, ctx):
    (t, d), = split_chunks(f.data)
    if t != "tTOS" or u32(d) != f.id or (len(d) - 8) != u32(d, 4) * 12:
        raise ValueError
    at = dict(zip(ctx.mission.speech_places(), ctx.mission.speeches))
    out = []
    for i in range(8, len(d), 12):
        place, a, b = struct.unpack_from("<3I", d, i)
        out.append(speech_name(at[place]) if (a, b) == (0, 0) and place in at else [place, a, b])
    return {".yaml": out}


def build_speeches(f, files, ctx):
    at = {}
    for p, s in zip(ctx.mission.speech_places(), ctx.mission.speeches):
        at.setdefault(speech_name(s), p)
    rows = [struct.pack("<3I", *(x if isinstance(x, list) else (at[x], 0, 0))) for x in files[".yaml"]]
    return join_chunks([("tTOS", struct.pack("<II", f.id, len(rows)) + b"".join(rows))])


# --- Cctr: how far the mission has come (14FA8's func_80024EC8): its number
# is what counts

def extract_control(f, ctx):
    return {".yaml": list(struct.unpack("<5I", f.data))}


def build_control(f, files, ctx):
    return struct.pack("<5I", *files[".yaml"])


KINDS = {
    "Cact": (extract_actor, build_actor),
    "Csac": (extract_actor, build_actor),
    "Csfx": (extract_records, build_records),
    "Cfun": (extract_functions, build_functions),
    "Ctos": (extract_speeches, build_speeches),
    "Cctr": (extract_control, build_control),
}


def extract(f, ctx):
    """({extension: value}, whether it is more than the bytes)."""
    if f.kind in KINDS:
        ex, bu = KINDS[f.kind]
        try:
            files = ex(f, ctx)
            if bu(f, files, ctx) == f.data:
                return files, True
        except (ValueError, KeyError, IndexError, AssertionError, struct.error, ZeroDivisionError):
            pass
    return {".bin": f.data}, False


def build(f, files, ctx):
    if ".bin" in files and ".yaml" not in files:
        return files[".bin"]
    return KINDS[f.kind][1](f, files, ctx)
