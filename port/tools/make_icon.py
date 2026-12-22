#!/usr/bin/env python3
"""The port's icon, port/res/mechajudgela.png (256x256 RGBA): a walking
machine's silhouette on a rounded square, drawn here (nothing of the
game's), for the packages (docs/PORT.md, "Packages").  Plain Python, no
libraries.  From FutureTankSR's (the same author: NOTICES.md):

  port/tools/make_icon.py [OUT]
"""
import os
import struct
import sys
import zlib

N = 256
BG = (24, 28, 40)
RIM = (58, 78, 112)
BODY = (170, 180, 200)
DARK = (92, 104, 130)
GLOW = (255, 150, 40)


def inside_round_rect(x, y, x0, y0, x1, y1, r):
    if x < x0 or x > x1 or y < y0 or y > y1:
        return False
    cx = min(max(x, x0 + r), x1 - r)
    cy = min(max(y, y0 + r), y1 - r)
    return (x - cx) ** 2 + (y - cy) ** 2 <= r * r


def shade(x, y):
    """the colour at the pixel's centre, or None (transparent)"""
    px, py = x + 0.5, y + 0.5
    if not inside_round_rect(px, py, 8, 8, N - 8, N - 8, 44):
        return None
    c = BG
    if not inside_round_rect(px, py, 16, 16, N - 16, N - 16, 38):
        c = RIM
    # the feet and the legs, bent outwards
    for side in (-1, 1):
        lx = (px - 128) * side
        if inside_round_rect(lx, py, 22, 196, 76, 214, 7):
            c = DARK
        if 160 <= py <= 198 and abs(lx - (58 - (py - 160) * 0.3)) <= 10:
            c = DARK
        if 136 <= py <= 164 and abs(lx - (30 + (py - 136) * 1.0)) <= 12:
            c = DARK
        # the arms: guns, and their muzzles' glow
        if inside_round_rect(lx, py, 62, 84, 88, 134, 9):
            c = BODY
        if 70 <= lx <= 80 and 134 <= py <= 156:
            c = DARK
        if (lx - 75) ** 2 + (py - 158) ** 2 <= 7 ** 2:
            c = GLOW
    # the hips, the body, the head and its visor
    if inside_round_rect(px, py, 98, 126, 158, 148, 8):
        c = DARK
    if 76 <= py <= 130 and abs(px - 128) <= 56 - (py - 76) * 0.35:
        c = BODY
    if inside_round_rect(px, py, 104, 48, 152, 80, 10):
        c = BODY
    if inside_round_rect(px, py, 110, 58, 146, 68, 4):
        c = GLOW
    return c


def png(rows):
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)
    raw = b"".join(b"\0" + r for r in rows)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", N, N, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                             "..", "res", "mechajudgela.png")
    rows = []
    for y in range(N):
        r = bytearray()
        for x in range(N):
            # 4x4 samples a pixel: smooth edges
            acc = [0, 0, 0, 0]
            for sy in range(4):
                for sx in range(4):
                    c = shade(x + (sx - 1.5) / 4, y + (sy - 1.5) / 4)
                    if c:
                        acc[0] += c[0]
                        acc[1] += c[1]
                        acc[2] += c[2]
                        acc[3] += 1
            if acc[3]:
                r += bytes((acc[0] // acc[3], acc[1] // acc[3], acc[2] // acc[3], acc[3] * 255 // 16))
            else:
                r += b"\0\0\0\0"
        rows.append(bytes(r))
    with open(out, "wb") as f:
        f.write(png(rows))


if __name__ == "__main__":
    main()
