# The libraries

Psy-Q's libraries, linked statically at the end of `.text`: from
0x80089DE0 in us (0x10448 bytes, to `.text`'s end). The same 119 objects
in the same order are in all three versions.

## How they are found

`tools/libmatch.py <v>` matches lab313ru's
[psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures)
against the executable. The signatures are every object of every Psy-Q
release from 2.6 to 4.7, as `.text` bytes with the relocated bytes
masked. `tools/get_psyq_sigs.sh` fetches them, pinned to one commit, into
`tools/psyq_sigs/`. They are derived from Sony's libraries, so they stay
out of git. The method is FutureTankSR's (its docs/LIBRARIES.md):

- The region starts at the first object of 0x100 bytes or more whose
  signature matches once in all of `.text`.
- Longest first, a match is taken if it overlaps nothing already taken.
- Objects with the same bytes are one match with several candidates. A
  name is proven only where every candidate defines it at the same offset.

`make symbols` runs it for every version. `tools/gen_symbols.py` writes:

- the names, below the marker in `symbol_addrs.<v>.txt`, each with its
  evidence (300 in each version);
- `lib_objects.<v>.txt`: each object's range.

It then regenerates the object lists, the vermaps and the splat configs.

## What is there

| library | objects | bytes (us) |
| --- | ---: | ---: |
| LIBGPU | 3 | 14,544 |
| LIBSPU | 24 | 13,296 |
| LIBCD | 5 | 13,184 |
| LIBPAD | 6 | 6,848 |
| LIBETC | 5 | 3,264 |
| LIBC | 18 | 2,576 |
| LIBSN | 3 | 2,088 |
| LIBAPI | 31 | 2,080 |
| LIBPRESS | 1 | 1,680 |
| LIBGTE | 9 | 1,568 |
| LIBCARD | 13 | 1,008 |
| LIBSND | 1 | 32 |
| no signature (`?`) | 4 | 4,464 |

crt0 is LIBSN's `SNMAIN.OBJ`, in the middle of the libraries (us
0x80096520) and not at the start of `.text` as in Steel Reign. The heap
is libapi's third allocator (`I_HEAP3`, `MALLOC3`, `FREE3`: `InitHeap3`,
`malloc3`, `free3`).

**The release.** Most objects match Psy-Q 4.1 (the primary release), and
the revision strings agree with it (`bios.c` 1.86, `intr.c` 1.76, `sys.c`
1.135 of 1997-09-02). Some objects come from later releases:

| object | matching releases |
| --- | --- |
| LIBPAD's `PADENTRY`, `PADCMD`, `PADPORTD` | 4.2, 4.3 |
| LIBPAD's `PADSEQD` | 4.2 |
| LIBPAD's `WAITRC2` | 4.3-4.5 |
| LIBPAD's `PDMAIINI` | 4.6, 4.7 |
| LIBAPI's `PAD` | 4.2-4.5 |
| LIBCD's `EVENT` | 4.3-4.7 |
| LIBCD's `CDREAD` | 4.4, 4.5 |
| LIBPRESS | 4.2-4.4 |

So the developers linked 4.1 with newer libpad, libcd and libpress, as
Steel Reign did with its libapi and libcard. Three of the four ranges
no signature explains are inside libpad (us 0x8008A290, 0x8008A6CC,
0x8008B7D0), so they are probably libpad objects of a build the
signatures don't have. The fourth is at 0x80098E28, among libspu.

Three objects begin with a stamp ("Ps" and the version byte 0x41) that
is data, not code (docs/LAYOUT.md, "The executable").

`PadStartCom` and `PadStopCom` are each defined twice: in `PADENTRY`
(4.2, 4.3; us 0x80089E00, 0x80089E20) and in `PDMAIINI` (4.6, 4.7; us
0x8008A5BC, 0x8008A688). A newer `PDMAIINI` next to an older `PADENTRY`
suggests the libpad here is a build between those releases, with its own
copies. gen_symbols names neither until the call graph shows which one is
global.
