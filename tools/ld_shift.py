#!/usr/bin/env python3
"""The shifted build's linker script (docs/LAYOUT.md, "The shifted build").

    ld_shift.py <in.ld> <out.ld> <pad>[,<pad>,<pad>]

Puts <pad> bytes of zeros at the start of the image's `.rdata`, `.text` and
`.data` (one pad for all three, or one each), so `.sdata`, `$gp`, `.sbss`
and `.bss` move too.  Everything moves but the load address; a build that
still runs the same proves nothing depends on where things are.  The
objects are the matching build's.

Future Cop's default (the Makefile's SHIFT_PAD) is 0x100,0x100,0: every
address moves by a multiple of 0x100, so a value made from an address's
low byte stays the same.  The game reads one such byte: a stale return
address on the stack, through a field func_8002A5F4 (us) copies from a
struct its caller never sets (docs/LAYOUT.md, "The shifted build").  The
pads have to fit in the image's tail of zeros (0x2D8 bytes in us), since
the disc's files can't move yet.
"""
import re
import sys

src, dst, pad = sys.argv[1], sys.argv[2], sys.argv[3]
pads = pad.split(",")
if len(pads) == 1:
    pads = pads * 3
assert len(pads) == 3, "one pad, or one each for .rdata, .text and .data"
s = open(src).read()
for sym, p in zip(("main_RODATA_START", "main_TEXT_START", "main_DATA_START"), pads):
    s, k = re.subn(rf"(\n(\s*){sym} = \.;\n)", rf"\1\2. += {p};\n", s)
    assert k == 1, f"expected one place for {sym}'s pad, found {k}"
open(dst, "w").write(s)
