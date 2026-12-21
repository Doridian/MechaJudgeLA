"""The game's compressed pictures (a loading screen's, a menu background's,
the ones that go with a speech) as PNG files, and back.

A picture is packed for the PlayStation's MDEC chip (tools/src/mdec.c, which
make selftest or make assets builds as build/tools/libmdec.so): it loses
detail, so a PNG can't give the original's bytes again.  Both are kept, the
packed one (`.bs`) and what it looks like (`.png`); building takes the packed
one as long as the PNG is still what it unpacks to, and packs the PNG,
at the finest quantiser's scale that takes no more room, once it was changed.
"""
import ctypes
import os
import struct

import images

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIB_PATH = os.path.join(ROOT, "build", "tools", "libmdec.so")

_lib = None
if os.path.exists(LIB_PATH):
    _lib = ctypes.CDLL(LIB_PATH)
    _lib.mdec_unpack.restype = _lib.mdec_pack.restype = ctypes.c_size_t
    _lib.mdec_unpack.argtypes = [ctypes.c_char_p, ctypes.c_size_t, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_void_p,
                                 ctypes.c_char_p]
    _lib.mdec_pack.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_char_p, ctypes.c_size_t, ctypes.c_void_p]
    _lib.mdec_picture.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_char_p]
    _lib.mdec_analyse.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_void_p]


def _need():
    if _lib is None:
        raise RuntimeError("build/tools/libmdec.so isn't built (make build/tools/libmdec.so)")


def _blocks(w, h):
    return (w + 15) // 16 * ((h + 15) // 16) * 6


def unpack(data, w, h, meanings=None):
    """(coefficients, bytes used, how many codes) of a picture; meanings: a
    movie's own (its VLC0 chunk's data)."""
    _need()
    if struct.unpack_from("<H", data, 2)[0] != 0x3800 or struct.unpack_from("<H", data, 6)[0] != 2:
        raise ValueError("not a version 2 picture")
    n, codes = _blocks(w, h), ctypes.c_uint32()
    out = (ctypes.c_int16 * (n * 64))()
    bits = _lib.mdec_unpack(bytes(data), len(data), n, out, ctypes.byref(codes), meanings)
    if bits == 0:
        raise ValueError("not a picture's codes")
    return out, -(-bits // 16) * 2, codes.value


def pack(coefficients, scale):
    n, codes = len(coefficients) // 64, ctypes.c_uint32()
    size = 8 + n * 64 * 3
    out = ctypes.create_string_buffer(size)
    bits = _lib.mdec_pack(coefficients, n, out, size, ctypes.byref(codes))
    data = bytearray(out.raw[:-(-bits // 16) * 2])
    struct.pack_into("<4H", data, 0, unpacked_size(codes.value), 0x3800, scale, 2)
    return bytes(data)


def unpacked_size(codes):
    """The header's first field: the codes' words, rounded up to 32s."""
    return (-(-codes // 2) + 31) // 32 * 32


def picture(data, w, h, meanings=None):
    """Its pixels, RGB."""
    return pixels(unpack(data, w, h, meanings)[0], struct.unpack_from("<H", data, 4)[0], w, h)


def pixels(coefficients, scale, w, h):
    pw, ph = (w + 15) // 16 * 16, (h + 15) // 16 * 16
    out = ctypes.create_string_buffer(pw * ph * 3 + 1)
    _lib.mdec_picture(coefficients, scale, pw, ph, out)
    rgb = out.raw[:-1]
    if (pw, ph) != (w, h):
        rgb = b"".join(rgb[y * pw * 3:(y * pw + w) * 3] for y in range(h))
    return rgb


def to_png(data, w, h):
    return images.write_rgb(picture(data, w, h), w, h)


def from_rgb(rgb, w, h, most):
    """Packed in no more than `most` bytes, as fine as that goes."""
    _need()
    pw, ph = (w + 15) // 16 * 16, (h + 15) // 16 * 16
    rows = [rgb[y * w * 3:(y + 1) * w * 3] for y in range(h)]
    rows = [r + r[-3:] * (pw - w) for r in rows]
    rgb = b"".join(rows + rows[-1:] * (ph - h))
    out = (ctypes.c_int16 * (_blocks(w, h) * 64))()
    for scale in range(1, 64):
        _lib.mdec_analyse(rgb, pw, ph, scale, out)
        data = pack(out, scale)
        if len(data) <= most:
            return data
    raise ValueError(f"the picture doesn't fit in {most} bytes")


def from_png(png, original, w, h, most=None):
    """The original if the PNG still is what it looks like, else the PNG
    packed."""
    if _lib is None:
        return original  # (nothing to tell with)
    rgb, pw, ph = images.read_rgb(png)
    assert (pw, ph) == (w, h), f"the picture is {pw} by {ph}, not {w} by {h}"
    if rgb == picture(original, w, h):
        return original
    return from_rgb(rgb, w, h, most or len(original)).ljust(most or len(original), b"\0")


def selftest():
    if _lib is None:
        return
    w, h = 64, 48
    rgb = bytes(c for y in range(h) for x in range(w) for c in (x * 4, y * 5, 255 - x * 2 if x > y else 40))
    data = from_rgb(rgb, w, h, 6000)
    coefficients, used, codes = unpack(data, w, h)
    assert used == len(data) and pack(coefficients, struct.unpack_from("<H", data, 4)[0]) == data
    got = picture(data, w, h)
    assert sum(abs(a - b) for a, b in zip(rgb, got)) / len(rgb) < 6, "a packed picture isn't what it was"
    assert from_png(images.write_rgb(got, w, h), data, w, h) == data
    print("selftest: pictures packed for the MDEC unpack to what they were")


if __name__ == "__main__":
    selftest()
