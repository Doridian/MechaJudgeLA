#!/usr/bin/env python3
"""The game's models, ground and menus as files other programs show
(docs/ASSETS.md, "Views").  One way only: nothing is built from them.

    views.py <version>       build/<v>-views/, from assets/game/ (make views)
    views.py <version> <disc path> ...    of these missions only

For each mission, build/<v>-views/<CW/M1A1.MIS>/ has

- pages/<n>.png: its texture pages;
- models/<n>.obj: each model (Cobj <n>) in its first frame, in the units of
  its points (a cell of the ground is 512), its triangles and quads;
- ground.obj: the whole ground as the map (Cptc) lays its tiles (Ctil) out;
- speech/<name>.png: the pictures shown with a speech, 8 a row;
- menu/<n>.png: the front end's pictures (Ctin), cut from its texture pages.

What draws them is 4214.c's func_80015F38 (a model's faces) and 550BC's
func_800648E8 (the ground's polygons), whose table of corners, D_8009AFE8,
is read from the executable.  Colours the game multiplies a texture with
aren't there: a model's or a tile's light.
"""
import os
import shutil
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import assets  # noqa: E402
import disc  # noqa: E402
import images  # noqa: E402
import mdec  # noqa: E402
import mission_files as mf  # noqa: E402

CELL = 512    # a cell's side in a model's units (0x2000 16ths)
HEIGHT = 8    # a height's (func_80067480: << 7, 16ths)


def materials(out, pages):
    for n, (pixels, palette) in pages.items():
        rgba = [images.seen(v) for v in palette]
        data = b"".join(bytes(rgba[p]) for p in pixels)
        assets.write(os.path.join(out, "pages", f"{n}.png"), images.write_rgba(data, 256, 256))
    lines = ["newmtl colour\nKd 0.5 0.5 0.5\n"]
    for up, where in (("../", "models/models.mtl"), ("", "ground.mtl")):
        text = lines[0] + "".join(f"newmtl page{n}\nKd 1 1 1\nmap_Kd {up}pages/{n}.png\nmap_d {up}pages/{n}.png\n"
                                  for n in pages)
        assets.write(os.path.join(out, where), text.encode())


class Obj:
    def __init__(self, mtl):
        self.head, self.points, self.coords, self.faces = f"mtllib {mtl}\n", [], [], {}
        self.places = {}

    def point(self, p):
        if p not in self.places:
            self.places[p] = len(self.points) + 1
            self.points.append(p)
        return self.places[p]

    def face(self, material, points, coords=None):
        ids = [self.point(tuple(p)) for p in points]
        if coords is None:
            text = " ".join(map(str, ids))
        else:
            at = len(self.coords) + 1
            self.coords += [((u + 0.5) / 256, 1 - (v + 0.5) / 256) for u, v in coords]
            text = " ".join(f"{p}/{at + i}" for i, p in enumerate(ids))
        self.faces.setdefault(material, []).append(f"f {text}\n")

    def write(self, path):
        out = [self.head]
        out += ["v {} {} {}\n".format(*p) for p in self.points]
        out += ["vt {:.5f} {:.5f}\n".format(*c) for c in self.coords]
        for m, faces in sorted(self.faces.items()):
            out += [f"usemtl {m}\n"] + faces
        assets.write(path, "".join(out).encode())


def model(data, out):
    parts = {}
    for t, d in mf.split_chunks(data):
        parts.setdefault(t, []).append(d)
    lists = {mf.u32(d): mf.numbers("I", d[12:]) for d in parts["3DRF"]}
    frames = {mf.u32(d): mf.vectors(d[8:]) for d in parts["4DVL"]}
    # 4DGI's unk1C: the list of its frames' points (361C's func_800131A0)
    points = frames[lists[mf.u32(parts["4DGI"][0], 0x1C - 8)][0]]
    colours, faces = parts["3DTL"][0][4:], parts["3DQL"][0][8:]
    obj = Obj("models.mtl")
    for i in range(0, len(faces), 12):
        code, kind, tex = struct.unpack_from("<BBH", faces, i)
        n = kind & 15
        if n not in (3, 4):  # squares, lines and discs round its points (func_80015B68)
            continue
        corners = [points[p][:3] for p in faces[i + 4:i + 4 + n]]
        if (code >> 4 & 7) == 6 or code & 0x80:  # as func_800131A0 sorts them
            if colours[tex] in (2, 3):
                page = mf.u32(colours, tex + 12) + 1
                obj.face(f"page{page}", corners, [tuple(colours[tex + 4 + k * 2:tex + 6 + k * 2]) for k in range(n)])
                continue
        obj.face("colour", corners)
    obj.write(out)


def symbol(v, name, size):
    """A symbol's bytes in the built executable."""
    import shift_check
    elf = os.path.join(disc.ROOT, "build", v, f"fc.{v}.elf")
    at = shift_check.symbols(elf) if os.path.exists(elf) else {}
    if name not in at:
        return None
    exe = assets.read(os.path.join(disc.ROOT, "build", v, next(
        e["file"] for e in disc.load_layout()["entries"] if e.get("file", "").startswith(("SLUS", "SLES")))))
    o = at[name] - mf.u32(exe, 0x18) + 0x800
    return exe[o:o + size]


def ground(m, s, corners, out):
    """The map's tiles, each from its first point; z along a row."""
    grid = next(d for t, d in mf.split_chunks(next(f for f in m.files if f.kind == "Cptc").data) if t == "GRDB")
    grid = mf.read_map(s, grid)
    tiles = {}
    for f in m.files:
        if f.kind == "Ctil":
            tiles[f.id] = mf.read_tile(s, next(d for t, d in mf.split_chunks(f.data) if t == "Sect"))
    obj = Obj("ground.mtl")
    for x, row in enumerate(grid["tiles"]):
        for z, number in enumerate(row):
            tile = tiles.get(number >> 2 & 0x3FFF)
            if tile is None:
                continue
            heights = sum(tile["unkC"], [])
            for cell, where in enumerate(tile["unk3CC"]):
                i = where >> 6  # (unk5D0's index: a byte offset in the upper 12 bits)
                while True:
                    p = tile["unk5D0"][i]
                    i += 1
                    look = tile["unk4_list"][p >> 22]
                    n = 4 if look >> 13 & 1 else 3
                    at = []
                    for c in corners[(p >> 15 & 0x7F) * 4:][:n]:
                        point = cell + (cell >> 4) + c // 3
                        at.append(((x * 16 + point // 17) * CELL, heights[point][c % 3] * HEIGHT,
                                   (z * 16 + point % 17) * CELL))
                    first = p >> 1 & 0x3FF
                    obj.face(f"page{(look >> 8 & 7) + 1}", at, tile["coordinates"][first:first + n])
                    if p & 1:
                        break
    obj.write(out)


def menu(m, out):
    """Ctin's pictures out of the video memory as Ctdt fills it."""
    pages = next((f.data for f in m.files if f.kind == "Ctdt"), None)
    table = next((f.data for f in m.files if f.kind == "Ctin"), None)
    if pages is None or table is None:
        return
    vram, n = bytearray(1024 * 512 * 2), struct.unpack_from("<H", pages, 2)[0]
    at = 8 + n * 8
    for i in range(n):
        x, y, w, h = struct.unpack_from("<4h", pages, 8 + i * 8)
        for row in range(h):
            o = ((y + row) * 1024 + x) * 2
            vram[o:o + w * 2] = pages[at:at + w * 2]
            at += w * 2

    def word(x, y):
        return vram[(y * 1024 + x) * 2] | vram[(y * 1024 + x) * 2 + 1] << 8

    for i, (page, u, v, w, h, clut) in enumerate(struct.iter_unpack("<6H", table[8:])):
        px, py, depth = (page & 15) * 64, (page >> 4 & 1) * 256, page >> 7 & 3
        cx, cy = (clut & 63) * 16, clut >> 6
        per, bits = (4, 4) if depth == 0 else (2, 8)
        rows = bytearray()
        for y in range(h):
            for x in range(w):
                t = u + x
                index = word(px + t // per & 1023, py + v + y & 511) >> t % per * bits & (1 << bits) - 1
                rows += bytes(images.seen(word(cx + index & 1023, cy & 511)))
        assets.write(os.path.join(out, "menu", f"{i}.png"), images.write_rgba(bytes(rows), w, h))


def faces(m, out):
    """190BC's CANM chunks: small pictures, all as long as each other."""
    for s in m.speeches:
        shown = []
        for p in s.pictures:
            each, = struct.unpack_from("<H", p, 18)
            for i in range(mf.CANM_HEADER, mf.CANM_HEADER + mf.canm_size(p), each):
                w, h = struct.unpack_from("<2H", p, i)  # (64 by 48, all of them)
                shown.append(mdec.picture(p[i + 4:i + each], w, h))
        if shown:
            shown += [bytes(w * h * 3)] * (-len(shown) % 8)
            rows = b"".join(p[y * w * 3:(y + 1) * w * 3] for i in range(0, len(shown), 8)
                            for y in range(h) for p in shown[i:i + 8])
            name = s.name.split(b"\0")[0].decode("ascii")
            assets.write(os.path.join(out, "speech", name + ".png"),
                         images.write_rgb(rows, w * 8, h * (len(shown) // 8)))


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in disc.VERSIONS:
        sys.exit(__doc__)
    v = sys.argv[1]
    outdir = os.path.join(disc.ROOT, "build", f"{v}-views")
    s = assets.structs()
    corners = symbol(v, "D_8009AFE8", 0x6F * 4)  # (up to D_8009B1A4)
    paths = sys.argv[2:] or [p for p in assets.disc_files() if p.endswith(".MIS")]
    for path in paths:
        out = os.path.join(outdir, path)
        shutil.rmtree(out, ignore_errors=True)
        m = assets.make(path, os.path.join(assets.GAME, path), assets.load_mission)
        pages = {}
        for f in m.files:
            if f.kind == "Cbmp":
                _, pixels, plut = (d for _, d in mf.split_chunks(f.data))
                pages[f.id] = pixels, images.colours(plut[12:])
        materials(out, pages)
        models = [f for f in m.files if f.kind == "Cobj"]
        for f in models:
            model(f.data, os.path.join(out, "models", f"{f.id}.obj"))
        done = f"{len(pages)} texture pages, {len(models)} models"
        if any(f.kind == "Cptc" for f in m.files):
            if corners is None:
                done += "; no ground (the game isn't built)"
            else:
                try:
                    ground(m, s, corners, os.path.join(out, "ground.obj"))
                    done += ", the ground"
                except ValueError as e:
                    done += f"; no ground ({e})"
        menu(m, out)
        faces(m, out)
        print(f"{outdir}/{path}: {done}")


if __name__ == "__main__":
    main()
