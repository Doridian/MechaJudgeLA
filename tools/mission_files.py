"""The files in a mission (tools/mission.py), kind by kind, as readable
text and back (docs/ASSETS.md, "A mission's files").

extract() gives each file as {extension: YAML value or bytes}, and only if
build() makes the same bytes of it again; a file, or a chunk in one, that
nothing here understands stays its bytes (`.bin`, or `hex:` in the YAML).  A
record's fields come from the game's own headers (tools/cstruct.py), so a
kind whose struct isn't in include/ yet is hex until it is.
"""
import struct

import images
import mdec
import rpn
import vag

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


# --- chunks with tables in them: Cobj, a model; Ctil, a tile of the ground;
# Cnet, the actors' ways; Cdcs; Cptc, the ground's map

def rows(s, name, data):
    size = s.size(name)
    if len(data) % size:
        raise ValueError(f"not whole {name}")
    return [s.read(name, data[i:i + size]) for i in range(0, len(data), size)]


def unrows(s, name, values):
    return b"".join(s.write(name, v) for v in values)


def vectors(data):
    out = [list(struct.unpack_from("<4h", data, i)) for i in range(0, len(data), 8)]
    return [v[:3] if v[3] == 0 else v for v in out]


def unvectors(values):
    return b"".join(struct.pack("<4h", *(v + [0] * (4 - len(v)))) for v in values)


def numbers(code, data):
    return list(struct.unpack(f"<{len(data) // struct.calcsize(code)}{code}", data))


def unnumbers(code, values):
    return struct.pack(f"<{len(values)}{code}", *values)


def lists(values, n):
    return [values[i:i + n] for i in range(0, len(values), n)]


def read_points(s, d):
    n = u32(d, 4)
    if len(d) != 8 + n * 8:
        raise ValueError
    return {"id": u32(d), "points": vectors(d[8:])}


def write_points(s, v):
    return struct.pack("<II", v["id"], len(v["points"])) + unvectors(v["points"])


def read_sizes(s, d):
    return {"id": u32(d), "sizes": numbers("h", d[8:8 + u32(d, 4) * 2]), "end": d[8 + u32(d, 4) * 2:].hex()}


def write_sizes(s, v):
    return struct.pack("<II", v["id"], len(v["sizes"])) + unnumbers("h", v["sizes"]) + bytes.fromhex(v["end"])


def read_list(s, d):
    # (361C.h's UnkStruct_8001306C: the numbers of the chunks, a frame each)
    return {"id": u32(d), "of": tag(u32(d, 4)), "ids": numbers("I", d[12:])}


def write_list(s, v):
    return struct.pack("<III", v["id"], untag(v["of"]), len(v["ids"])) + unnumbers("I", v["ids"])


def table(name, count=False):
    """The chunk's number, how many if `count`, and that many structs."""
    def read(s, d):
        at = 8 if count else 4
        if count and u32(d, 4) * s.size(name) != len(d) - at:
            raise ValueError
        return {"id": u32(d), "rows": rows(s, name, d[at:])}

    def write(s, v):
        head = struct.pack("<I", v["id"]) + (struct.pack("<I", len(v["rows"])) if count else b"")
        return head + unrows(s, name, v["rows"])
    return read, write


def read_balls(s, d):
    # (game/model.h's UnkStruct_80013F08: some boxes for each frame)
    out = rows(s, "UnkStruct_800175F8", d[8:])
    return {"id": u32(d), "boxes": u32(d, 4), "rows": out}


def write_balls(s, v):
    return struct.pack("<II", v["id"], v["boxes"]) + unrows(s, "UnkStruct_800175F8", v["rows"])


def read_frames(s, d):
    n = u32(d)
    return {"points": n, "frames": lists(vectors(d[4:]), n)}


def write_frames(s, v):
    return struct.pack("<I", v["points"]) + b"".join(map(unvectors, v["frames"]))


def whole(name):
    """A struct that starts where the chunk does: its tag and size are the
    first two fields."""
    def read(s, d):
        return s.read(name, struct.pack("<II", 0, 0) + d)

    def write(s, v):
        return s.write(name, v)[8:]
    return read, write


def read_colours(s, d):
    # (game/model.h's UnkStruct_800172A8; 361C's func_800131A0 goes over
    # them: kinds 0 and 1 are a word)
    out, i = [], 4
    while i < len(d):
        n = 16 if d[i] in (2, 3) else 4
        out.append(s._read(prefix(s, "UnkStruct_800172A8", d[i:i + n]), d[i:i + n]))
        i += n
    return {"id": u32(d), "rows": out}


def write_colours(s, v):
    return struct.pack("<I", v["id"]) + b"".join(
        s._write(prefix(s, "UnkStruct_800172A8", bytes(4 * len(x))), x) for x in v["rows"])


def animations(name):
    """Textures that change: how many, their structs, then all their frames'
    texture coordinates."""
    def read(s, d):
        n, size = u32(d), s.size(name)
        return {"rows": rows(s, name, d[4:4 + n * size]), "frames": [list(x) for x in struct.iter_unpack(
            "<2B", d[4 + n * size:])]}

    def write(s, v):
        return struct.pack("<I", len(v["rows"])) + unrows(s, name, v["rows"]) + b"".join(map(bytes, v["frames"]))
    return read, write


def read_tile(s, d):
    # 51FD8's func_800639D4: the struct, unk3CA polygons, then three lists
    # whose lengths unk8's halves say
    name = "UnkStruct_8006429C"
    t = s.layout(name)
    data = bytes(8) + d
    size = s.size_of(t) - 4
    last = t[3][-1]
    if last[1] != size:
        raise ValueError("the tile's struct isn't whole yet")
    head = (t[0], size, t[2], t[3][:-1])
    out = s._read(head, data[:size])
    b, a = struct.unpack_from("<HH", data, 8)
    n, = struct.unpack_from("<h", data, next(f[1] for f in t[3] if f[0] == "unk3CA"))
    i = size + n * 4
    out["unk5D0"] = numbers("I", data[size:i])
    out["coordinates"] = [list(x) for x in struct.iter_unpack("<2B", data[i:i + a * 2])]
    out["unk0_list"] = numbers("H", data[i + a * 2:i + (a + b) * 2])
    out["unk4_list"] = numbers("H", data[i + (a + b) * 2:])
    out["unkC"] = lists(out["unkC"], 17)
    return out


def write_tile(s, v):
    t = s.layout("UnkStruct_8006429C")
    size = s.size_of(t) - 4
    head = (t[0], size, t[2], t[3][:-1])
    v = dict(v)
    tail = unnumbers("I", v.pop("unk5D0")) + b"".join(map(bytes, v.pop("coordinates")))
    tail += unnumbers("H", v.pop("unk0_list")) + unnumbers("H", v.pop("unk4_list"))
    v["unkC"] = sum(v["unkC"], [])
    return bytes(s._write(head, v))[8:] + tail


def read_ways(s, d):
    # 3F8F0's func_800511E4
    size = s.size("UnkStruct_800A2210") - s.size("UnkStruct_80050DAC")
    n, = struct.unpack_from("<h", d, 4 + 2)
    if len(d) != 4 + size + n * s.size("UnkStruct_80050DAC"):
        raise ValueError
    return {"id": u32(d), "unk0": struct.unpack_from("<h", d, 4)[0],
            "nodes": rows(s, "UnkStruct_80050DAC", d[4 + size:])}


def write_ways(s, v):
    return struct.pack("<Ihh", v["id"], v["unk0"], len(v["nodes"])) + unrows(s, "UnkStruct_80050DAC", v["nodes"])


def read_counted(s, d):
    # 39C00's func_80049734
    if len(d) != 4 + u32(d) * s.size("UnkStruct_8004A048"):
        raise ValueError
    return {"rows": rows(s, "UnkStruct_8004A048", d[4:])}


def write_counted(s, v):
    return struct.pack("<I", len(v["rows"])) + unrows(s, "UnkStruct_8004A048", v["rows"])


def read_map(s, d):
    # 51FD8's func_80063DC8
    name = "UnkStruct_8009F80C"
    t = s.layout(name)
    size = s.size_of(t) - 4
    head = (t[0], size, t[2], t[3][:-1])
    out = s._read(head, d[4:4 + size])
    tiles = numbers("I", d[4 + size:])
    n, = struct.unpack_from("<i", d, 4 + 4)
    if len(tiles) % n:
        raise ValueError
    return {"id": u32(d), **out, "tiles": lists(tiles, n)}


def write_map(s, v):
    t = s.layout("UnkStruct_8009F80C")
    head = (t[0], s.size_of(t) - 4, t[2], t[3][:-1])
    v = dict(v)
    id_, tiles = v.pop("id"), v.pop("tiles")
    return struct.pack("<I", id_) + s._write(head, v) + unnumbers("I", sum(tiles, []))


CHUNKS = {
    "4DGI": whole("UnkStruct_8003CDAC"),
    "3DTL": (read_colours, write_colours),
    "3DTA": animations("UnkStruct_80013358"),
    "3DQL": table("UnkStruct_8003A9A0", count=True),
    "3DAL": table("UnkStruct_800135DC"),
    "3DRF": (read_list, write_list),
    "4DVL": (read_points, write_points),
    "4DNL": (read_points, write_points),
    "3DRL": (read_sizes, write_sizes),
    "3DBB": (read_balls, write_balls),
    "3DHY": table("UnkStruct_8003A90C"),
    "3DMI": (lambda s, d: {"id": u32(d), "values": numbers("h", d[4:])},
             lambda s, v: struct.pack("<I", v["id"]) + unnumbers("h", v["values"])),
    "3DHS": (read_frames, write_frames),
    "AnmD": table("UnkStruct_80044B34"),
    "Sect": (read_tile, write_tile),
    "ScTA": animations("UnkStruct_80063568"),
    "SLFX": (lambda s, d: {"effect": u32(d)}, lambda s, v: struct.pack("<I", v["effect"])),
    "ODtN": (read_ways, write_ways),
    "Cdcs": (read_counted, write_counted),
    "GRDB": (read_map, write_map),
}


def extract_chunks(f, ctx):
    """A list of chunks, one that nothing here gives back as hex."""
    out, typed = [], 0
    for t, d in split_chunks(f.data):
        read, write = CHUNKS[t]
        try:
            v = read(ctx.s, d)
            if write(ctx.s, v) != d:
                raise ValueError
            typed += 1
        except (ValueError, KeyError, IndexError, AssertionError, struct.error, ZeroDivisionError):
            v = d.hex()
        out.append({t: v})
    if not typed:
        raise ValueError
    return {".yaml": out}


def build_chunks(f, files, ctx):
    return join_chunks([(t, bytes.fromhex(v) if isinstance(v, str) else CHUNKS[t][1](ctx.s, v))
                        for c in files[".yaml"] for t, v in c.items()])


# --- pictures: Cbmp, a texture page of the ground's and models' (A16C's
# func_8001996C); Cmic, the memory card's (67EB8's func_80082358); Cmdc, a
# menu background's (67EB8's func_8008263C)

def extract_page(f, ctx):
    parts = split_chunks(f.data)
    if [t for t, _ in parts] != ["CCB ", "PDAT", "PLUT"]:
        raise ValueError
    ccb, pixels, plut = (d for _, d in parts)
    if len(pixels) != 0x10000 or len(plut) != 12 + 512:
        raise ValueError
    return {".yaml": {"CCB": ccb.hex(), "PLUT": plut[:12].hex()},
            ".png": images.write_indexed(pixels, 256, 256, 8, images.colours(plut[12:]))}


def build_page(f, files, ctx):
    v = files[".yaml"]
    pixels, w, h, palette = images.read_indexed(files[".png"], 8)
    assert (w, h) == (256, 256), "a texture page is 256 by 256"
    return join_chunks([("CCB ", bytes.fromhex(v["CCB"])), ("PDAT", pixels),
                        ("PLUT", bytes.fromhex(v["PLUT"]) + images.palette_bytes(palette))])


def extract_icons(f, ctx):
    parts = split_chunks(f.data)
    if [t for t, _ in parts] != ["PIX4"] * 3 + ["PL16"]:
        raise ValueError
    return {".png": images.write_indexed(b"".join(d for _, d in parts[:3]), 16, 48, 4, images.colours(parts[3][1]))}


def build_icons(f, files, ctx):
    pixels, w, h, palette = images.read_indexed(files[".png"], 4)
    assert (w, h) == (16, 48), "the three pictures are 16 by 16, one below the other"
    return join_chunks([("PIX4", pixels[i:i + 128]) for i in (0, 128, 256)] +
                       [("PL16", images.palette_bytes(palette))])


def extract_picture(f, ctx):
    w, h = struct.unpack_from("<2H", f.data)
    out = {".yaml": [w, h], ".bs": f.data[4:]}
    if mdec._lib:
        out[".png"] = mdec.to_png(f.data[4:], w, h)
    return out


def build_picture(f, files, ctx):
    w, h = files[".yaml"]
    data = files[".bs"]
    if ".png" in files:
        data = mdec.from_png(files[".png"], data, w, h)
    return struct.pack("<2H", w, h) + data


# --- Cpyr, the explosions' and other effects' pictures (48F14's
# func_8005A414): strips of them, the palettes, and a 4-bit image

def extract_effects(f, ctx):
    (t1, strips), (t2, palettes), (t3, pixels) = split_chunks(f.data)
    s = ctx.s
    if (t1, t2, t3) != ("PYDT", "PYPL", "PIX4") or len(palettes) % 32:
        raise ValueError
    t, size = s.layout("UnkStruct_8005A414"), s.size("UnkStruct_8005A654_2")
    head = (t[0], t[3][-1][1], t[2], t[3][:-1])
    out, at = [], 4
    for _ in range(u32(strips)):
        v = s._read(head, strips[at:at + head[1]])
        at += head[1]
        n = v.pop("unk2")
        out.append({**v, "pictures": rows(s, "UnkStruct_8005A654_2", strips[at:at + n * size])})
        at += n * size
    if at != len(strips):
        raise ValueError
    return {".yaml": {"strips": out, "palettes": [palettes[i:i + 32].hex(" ", 2) for i in range(0, len(palettes), 32)]},
            ".png": images.write_indexed(pixels, 256, len(pixels) // 128, 4)}


def build_effects(f, files, ctx):
    v, s = files[".yaml"], ctx.s
    t = s.layout("UnkStruct_8005A414")
    head = (t[0], t[3][-1][1], t[2], t[3][:-1])
    strips = struct.pack("<I", len(v["strips"]))
    for x in v["strips"]:
        x = dict(x)
        pictures = x.pop("pictures")
        strips += s._write(head, {**x, "unk2": len(pictures)}) + unrows(s, "UnkStruct_8005A654_2", pictures)
    return join_chunks([("PYDT", strips), ("PYPL", b"".join(bytes.fromhex(p) for p in v["palettes"])),
                        ("PIX4", images.read_indexed(files[".png"], 4)[0])])


# --- Cfnt, a font (3803C's func_80048A14)

def extract_font(f, ctx):
    s, d = ctx.s, f.data
    head = s.read("UnkStruct_80048A14", d[:s.size("UnkStruct_80048A14")])
    n, at, image = head["unkA"], head["unk14"], head["unk1C"]
    size, isize = s.size("UnkStruct_800489C8"), s.size("UnkStruct_80048BF8")
    picture = s.read("UnkStruct_80048BF8", d[image:image + isize])
    end = at + n * size
    pixels = d[image + isize:]
    out = {"font": head, "characters": rows(s, "UnkStruct_800489C8", d[at:end]), "gap": d[end:image].hex(),
           "image": picture}
    return {".yaml": out, ".png": images.write_indexed(images.swap(pixels), picture["unk4"], picture["unk6"], 4)}


def build_font(f, files, ctx):
    s, v = ctx.s, files[".yaml"]
    pixels, w, h, _ = images.read_indexed(files[".png"], 4)
    assert (w, h) == (v["image"]["unk4"], v["image"]["unk6"]), "the font's picture has another size"
    out = s.write("UnkStruct_80048A14", v["font"]) + unrows(s, "UnkStruct_800489C8", v["characters"])
    return out + bytes.fromhex(v["gap"]) + s.write("UnkStruct_80048BF8", v["image"]) + images.swap(pixels)


# --- Ctrs, the game's texts (78EC8's func_80089914)

def extract_texts(f, ctx):
    d = f.data
    one, n = struct.unpack_from("<HH", d)
    out, at = {}, n * 4
    for i in range(n):
        number, place = struct.unpack_from("<HH", d, 4 + i * 4)
        if one != 1 or place != at or number in out:
            raise ValueError
        text = d[4 + at:d.index(b"\0", 4 + at)]
        out[number] = text.decode("latin-1")
        at += len(text) + 1
    return {".yaml": {"texts": out, "end": d[4 + at:].hex()}}


def build_texts(f, files, ctx):
    v = files[".yaml"]
    heads, texts = b"", b""
    for number, text in sorted(v["texts"].items()):
        heads += struct.pack("<HH", number, len(v["texts"]) * 4 + len(texts))
        texts += text.encode("latin-1") + b"\0"
    return struct.pack("<HH", 1, len(v["texts"])) + heads + texts + bytes.fromhex(v["end"])


# --- sounds: Cvkh, a bank's instruments (119FC's func_80021CB0), Cvkb, its
# samples; Cshd, what plays them (13B14's func_80023528)

def bank_instruments(s, d):
    """[[instrument, ...] of each group], and where their samples start."""
    n, size = d[4], s.size("UnkStruct_80021AD0")
    at, groups = 16 + n * 4, []
    for i in range(n):
        if u32(d, 16 + i * 4) != at:
            raise ValueError
        groups.append((d[at + 1:at + 4], rows(s, "UnkStruct_80021AD0", d[at + 4:at + 4 + d[at] * size])))
        at += 4 + d[at] * size
    if at != len(d):
        raise ValueError
    return groups, sorted({i["unk10"] for _, g in groups for i in g})


def extract_bank(f, ctx):
    d = f.data
    samples = ctx.file("Cvkb", f.id)
    groups, places = bank_instruments(ctx.s, d)
    if u32(d) != 2 or u32(d, 8) != 0 or u32(d, 12) != len(samples.data):
        raise ValueError
    samples.places = places
    for _, g in groups:
        for i in g:
            i["sample"] = places.index(i.pop("unk10"))
    return {".yaml": {"unk5": d[5:8].hex(), "groups": [{"unk1": p.hex(), "instruments": g} for p, g in groups]}}


def build_bank(f, files, ctx):
    v, s = files[".yaml"], ctx.s
    samples = ctx.file("Cvkb", f.id)
    head, body = b"", b""
    for g in v["groups"]:
        head += struct.pack("<I", 16 + len(v["groups"]) * 4 + len(body))
        body += bytes((len(g["instruments"]),)) + bytes.fromhex(g["unk1"])
        for i in g["instruments"]:
            i = dict(i)
            i["unk10"] = samples.places[i.pop("sample")]
            body += s.write("UnkStruct_80021AD0", i)
    return struct.pack("<IB3sII", 2, len(v["groups"]), bytes.fromhex(v["unk5"]), 0, len(samples.data)) + head + body


def extract_samples(f, ctx):
    groups, places = bank_instruments(ctx.s, ctx.file("Cvkh", f.id).data)
    if places[0] != 0:
        raise ValueError
    out = {}
    for n, (a, b) in enumerate(zip(places, places[1:] + [len(f.data)])):
        pitch = next(i["unkE"] for _, g in groups for i in g if i["unk10"] == a)
        out[f"/{n:02}.wav"] = vag.to_wav([f.data[a:b]], pitch * 44100 // 0x1000)
    return out


def build_samples(f, files, ctx):
    out, f.places = b"", []
    for name in sorted(files, key=lambda n: int(n[1:-4])):
        f.places.append(len(out))
        out += vag.from_wav(files[name])[0]
    return out


def extract_cues(f, ctx):
    d, s = f.data, ctx.s
    four, n = struct.unpack_from("<HH", d)
    esize, size = s.size("UnkStruct_80023528_4"), s.size("UnkStruct_80047344")
    entries = rows(s, "UnkStruct_80023528_4", d[4:4 + n * esize])
    at, out = 4 + n * esize, []
    for e in entries:
        if e["unk4"] != at:
            raise ValueError
        out.append({"id": e["unk0"], "sounds": rows(s, "UnkStruct_80047344", d[at:at + e["unk2"] * size])})
        at += e["unk2"] * size
    if four != 4:
        raise ValueError
    return {".yaml": {"cues": out, "end": d[at:].hex()}}


def build_cues(f, files, ctx):
    v, s = files[".yaml"], ctx.s
    n = len(v["cues"])
    size = 4 + n * s.size("UnkStruct_80023528_4")
    heads, body = b"", b""
    for c in v["cues"]:
        heads += s.write("UnkStruct_80023528_4", {"unk0": c["id"], "unk2": len(c["sounds"]),
                                                  "unk4": size + len(body)})
        body += unrows(s, "UnkStruct_80047344", c["sounds"])
    body += bytes.fromhex(v["end"])
    return struct.pack("<HH", 4, n) + heads + body


# --- Ctin, the menus' pictures in the texture pages (67EB8's
# func_800825AC); Ctdt, the pages (func_800824CC)

MENU_MAGIC = 0x35BFBC73


def extract_menu(f, ctx):
    two, n, magic = struct.unpack_from("<HHI", f.data)
    out = rows(ctx.s, "UnkStruct_80082B0C", f.data[8:])
    if (two, n, magic) != (2, len(out), MENU_MAGIC):
        raise ValueError
    return {".yaml": out}


def build_menu(f, files, ctx):
    v = files[".yaml"]
    return struct.pack("<HHI", 2, len(v), MENU_MAGIC) + unrows(ctx.s, "UnkStruct_80082B0C", v)


def has_hex(v):
    """Whether an actor's record or a chunk wasn't given back."""
    if isinstance(v, dict):
        return "hex" in v.get("actor", ())
    return isinstance(v, list) and any(
        isinstance(x, dict) and ("hex" in x or len(x) == 1 and next(iter(x)) in CHUNKS and
                                 isinstance(next(iter(x.values())), str)) for x in v)


def extract_menu_pages(f, ctx):
    d = f.data
    two, n, magic = struct.unpack_from("<HHI", d)
    if two != 2 or magic != MENU_MAGIC:
        raise ValueError
    rects, at, out = [struct.unpack_from("<4h", d, 8 + i * 8) for i in range(n)], 8 + n * 8, {}
    for i, (x, y, w, h) in enumerate(rects):
        out[f"/{i}_{x}_{y}.png"] = images.write_16(d[at:at + w * h * 2], w, h)
        at += w * h * 2
    if at != len(d):
        raise ValueError
    return out


def build_menu_pages(f, files, ctx):
    rects, data = b"", b""
    for name in sorted(files, key=lambda n: int(n[1:].split("_")[0])):
        x, y = map(int, name[:-4].split("_")[1:])
        pixels, w, h = images.read_16(files[name])
        rects += struct.pack("<4h", x, y, w, h)
        data += pixels
    return struct.pack("<HHI", 2, len(files), MENU_MAGIC) + rects + data


KINDS = {
    "Cact": (extract_actor, build_actor),
    "Csac": (extract_actor, build_actor),
    "Csfx": (extract_records, build_records),
    "Cfun": (extract_functions, build_functions),
    "Ctos": (extract_speeches, build_speeches),
    "Cctr": (extract_control, build_control),
    "Cbmp": (extract_page, build_page),
    "Cmic": (extract_icons, build_icons),
    "Cmdc": (extract_picture, build_picture),
    "Cpyr": (extract_effects, build_effects),
    "Cfnt": (extract_font, build_font),
    "Ctrs": (extract_texts, build_texts),
    "Cvkh": (extract_bank, build_bank),
    "Cvkb": (extract_samples, build_samples),
    "Cshd": (extract_cues, build_cues),
    "Ctin": (extract_menu, build_menu),
    "Ctdt": (extract_menu_pages, build_menu_pages),
}
KINDS.update({k: (extract_chunks, build_chunks) for k in ("Cobj", "Ctil", "Cnet", "Cdcs", "Cptc")})


def extract(f, ctx):
    """({extension, or /name in a directory: value}, "typed", "partly" if a
    chunk or a record in it is hex, or None if it is only the bytes)."""
    if f.kind in KINDS:
        ex, bu = KINDS[f.kind]
        try:
            files = ex(f, ctx)
            if bu(f, files, ctx) == f.data:
                return files, "partly" if has_hex(files.get(".yaml")) else "typed"
        except (ValueError, KeyError, IndexError, AssertionError, struct.error, ZeroDivisionError):
            pass
    return {".bin": f.data}, None


def build(f, files, ctx):
    if ".bin" in files:
        f.places = []
        return files[".bin"]
    return KINDS[f.kind][1](f, files, ctx)
