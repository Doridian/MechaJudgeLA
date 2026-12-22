# Layout

What is on the discs, what is in the executables, and how the build cuts
and rejoins them. The tools named here generate or check everything in
this file. Where a tool and this file disagree, the tool is right and this
file is out of date.

## The releases

| | us | eu | de |
| --- | --- | --- | --- |
| Redump name | Future Cop - L.A.P.D. (USA) | (Europe) (En,Fr) | (Germany) |
| Serial | SLUS-00739 | SLES-01449 | SLES-01482 |
| Executable | `SLUS_007.39` (589,824 bytes) | `SLES_014.49` (593,920) | `SLES_014.82` (591,872) |
| Tracks | 1 data (Mode 2/2352) | the same | the same |

`fc.<v>.sha1` holds the sha1 of the cue sheet and of the track.
docs/RESEARCH.md, "The three releases", compares the executables and the
files: each pair is about 99.5% the same, and de is a build of its own.

## The disc

`tools/disc.py` (`make extract`, `make`) cuts the data track into named
pieces and builds it back byte for byte, with sha1 checks. It is
FutureTankSR's tool, with the three versions' names:

- Every file of the ISO 9660 tree goes to `assets/disc/files/<path>`. A
  file whose sectors are all plain Form 1 is stored as its user data. The
  movies and anything else interleaved or in Form 2 are stored as raw
  Mode 2 sectors of 2336 bytes.
- The system area (sectors 0-15, Sony's licence text and logo) goes to
  `assets/disc/meta/system.bin`, raw.
- `assets/disc/layout.yaml` records the volume descriptor's fields, and the
  files and directories in the order they are on the disc with their dates.
  Paths come without the `;1` every file has.

Everything else is made from `layout.yaml` and the files' sizes: the volume
descriptors, the four path tables, the directories' records (with CD-ROM
XA's attributes) and the 150 empty sectors at the end. The sectors' sync,
headers, EDC and ECC are recomputed (`tools/cdsector.py`, with the C
version in `tools/src/cdsector.c`). All three discs rebuild with no fixups:
every sector is what the tool makes. `make` then writes
`build/<v>/fc.<v>.cue` and checks the whole track against `fc.<v>.sha1`.

### Files that move

A file can be of any size, and the ones after it move: `disc.py build`
places the files one after the other in `layout.yaml`'s order and writes
the directories to match. A file can also be added or taken out there. (The
executable's code holds no position on the disc: it looks every file up by
name, with `CdSearchFile`.)

`make VERSION=<v> move-check` (`tools/move_check.py`) shows that the game
follows. It builds the disc with every file but the executable,
`SYSTEM.CNF` and the demo recordings grown, the missions by a whole buffer
of `FILL`, the others by a sector, so all but the first three files are somewhere
else, by up to 227 sectors in us and 456 in eu. Both discs then run the
attract loop (movies, the four demos, the credits) for 30,000 frames in the shift check's emulator. The drive
takes longer to get to a file further away, so loading screens stay up a
frame more or less; what is compared is that every picture the original
shows turns up within 120 frames of then:

| | pictures | frames whose picture isn't found |
| --- | ---: | ---: |
| us | 6,420 | 1 of 30,000 |
| eu | 7,597 | 0 |
| de | 7,378 | 0 |

`make selftest` builds, reads back and grows a made-up disc with more
directories than a sector of records holds, without any of the game's data.

## The executable

`tools/layout.py <v>` writes splat's config, `fc.<v>.yaml`, from the PS-X
EXE alone. `--info <v>` prints what it found. The memory map:

| | us | eu | de |
| --- | --- | --- | --- |
| load address (`head`) | 0x80010000 | 0x80010000 | 0x80010000 |
| GTE leaf routines (`text0`) | 0x80010030 | 0x80010030 | 0x80010030 |
| `.rdata` | 0x800109F8 | 0x800109F8 | 0x800109F8 |
| `.text` | 0x80012E1C | 0x80013160 | 0x80012E74 |
| entry, crt0 | 0x80096520 | 0x80097208 | 0x80096864 |
| `.text` end, `.data` | 0x8009A228 | 0x8009AF10 | 0x8009A56C |
| `$gp`, `.sdata` | 0x8009F214 | 0x8009FFF0 | 0x8009F560 |
| bss start (`.sbss`, `.bss`) | 0x8009F528 | 0x800A0330 | 0x8009F870 |
| bss end | 0x800AB6D8 | 0x800AC4F8 | 0x800ABA18 |
| image end (header's size) | 0x8009F800 | 0x800A0800 | 0x800A0000 |

Future Cop's link order is not Steel Reign's, and it is the same in all
three versions:

- **`head`**: 0x30 bytes of data at the load address.
- **`text0`**: a run of GTE leaf routines. It ends at the first in-image
  pointer after a `jr ra; nop`, which is where `.rdata`'s jump tables
  begin.
- **`.rdata`**: jump tables and strings, up to the lowest `jal` target
  past it.
- **`.text`**: the rest of the code, with crt0 (`__SN_ENTRY_POINT`) near
  its end and not at its start.
- **`.data`, `.sdata`, `.sbss`, `.bss`**, in that order.

splat would otherwise group `head` and `text0` with the other data and
code, so the config gives them `linker_section_order: .rodata` to keep
them ahead of `.rdata`.

The libraries are Psy-Q 4.1's. All three versions carry the same revision
strings (`bios.c` 1.86, `intr.c` 1.76, `sys.c` 1.135). Three 8-byte
stamps sit inside `.text`: `50 73` ("Ps") and a version byte of 0x41, at
us 0x8008FF00, 0x80091B40 and 0x80095870. They are data, and the config
makes them `textbin`. `layout.py` finds them by scanning all of the code
(`text0` and `.text`), not only from crt0 on.

The image runs on past the bss start, as zeros to its sector-rounded end.
`tools/psxexe.py` writes that tail (`exe: tail:` in the yaml).

### Stage 2: the disassembly

`make extract` runs splat on the executable (into `asm/`), then
`tools/postsplit.py`, which leaves nothing in the image as an absolute
address:

- It drops from splat's `undefined_syms_auto`/`undefined_funcs_auto`
  every symbol that `asm/` defines as a label, since a linker-script
  assignment would win over the label.
- It makes the bss end the linker's `main_BSS_END`.
- A data word holding an in-image address that spimdisasm left as a
  number becomes `.word <label> + off`. So do four aligned `.byte` lines
  that together make such an address (spimdisasm emits bytes where a
  pointer sits next to what it took for a string).
- A variable that spimdisasm's string guesser swallowed into a string's
  zero padding gets no label, whatever `symbol_addrs` says. postsplit
  finds each one and rewrites its references (`%gp_rel` included) as the
  string's label + offset: us's `D_8009F496`, eu's `D_800A028B` and
  `D_800A029E`, de's `D_8009F7E2`.

What stays absolute is the kernel's RAM below the executable
(0x80000000-0x8000FFFF). `tools/find_abs.py <v>` (`make find-abs`) checks
the link for any word or `lui` that makes an in-image address without a
relocation. It finds 0 in all three versions.

`make` assembles `asm/`, links `build/<v>/fc.<v>.elf`, makes the PS-X EXE
(`tools/psxexe.py`), sha1-checks it, and builds the disc with it.

The upstream lane (`make verify-matching`, `config/us/`) is separate. It
still checks upstream's 522 matching functions, against an executable
that `layout.py --exe us` extracts.

### Objects

`tools/objects.py` cuts the executable into its translation units from
the evidence in the code. It writes `objects.<v>.txt` (generated and
committed; `make layout-check` runs `--check`), and `tools/layout.py`
turns that into splat's subsegments, one per object and section. With
the cut, all three executables still rebuild byte for byte, `find-abs`
reports 0, and the shift check passes.

us has 168 objects: 45 for the game's code (7 of them short runs of
handwritten code), and the libraries' 119 from `lib_objects.us.txt`
(docs/LIBRARIES.md) with the 4 holes in it. The game's cuts come from:

- **`.rdata`**: each object's strings come before its jump tables, and
  GCC aligns an object's jump tables to 8 while the linker aligns objects
  to 4. So a string after a jump table, or two jump tables apart by 4
  mod 8, is a boundary.
- **The call and reference graph**: functions that share data or call
  each other belong together. The cut with the best modularity is kept,
  but only where both sides are clear.
- **`$gp`**: the assembler reaches a datum of 8 bytes or less
  `$gp`-relative in the file that defines it, and by `lui` in one that has
  it `extern`. So where one function loads or stores a datum by `lui` and
  another the same one `$gp`-relative, there is a boundary between them.
  The address taken, or an index added, is a `lui` in the datum's own file
  too, so those don't count. The place of the definition in the file
  doesn't either: at `-G8` GCC writes all of a file's data before its
  functions.
- **Handwritten code** (no GCC frame, `add`/`sub` where GCC writes
  `addu`/`subu`): an object of its own.

Steel Reign's method needed three changes for Future Cop, all in
objects.py:

- crt0 is a library object, so the game's first object is function 0;
- `.sbss` and `.bss` are not laid out in object order here (taken as
  evidence, they would forbid 1,300 of the 1,342 cuts), so they aren't
  used;
- where a run that looks handwritten sits inside what `.rdata` ties
  together (us 0x80026D1C), `.rdata` wins.

`$gp` cut 78EC8 (the disc's reader, the game's texts and the pictures'
codes) from 74FE0 (the movies): `D_8009F508` is by `lui` in
`func_80085C4C` and `$gp`-relative in `func_80088A1C`. The graph puts the
cut at `func_800886C8`, whose callers are all in 78EC8, and `.sbss` agrees:
every object's part of it starts aligned to 8, and the hole at 0x8009F96C
is between the two objects' statics. 74FE0's parts (the pictures, the
sound from `func_800867B0`, the player from `func_800879DC`) and 78EC8's
(the texts from `func_800898C8`, the codes from `func_80089A40`) may have
been files of their own too, but nothing proves it, so they aren't cut.

`$gp` cut C948 (a rectangle of one colour: `func_8001C148` and
`func_8001C214`) from A874: `D_8009FA90` and `D_8009F9C0` are by `lui` in
`func_8001C148`, `$gp`-relative in A874's `func_8001B4A8` and
`func_8001B2C8`, and `func_8001C148` matches with them `extern`. That
shows its start only. Nothing joins it to CA7C after it either (no call,
no datum: CA7C reads the disc), so it is an object of its own, with no
data. Two functions are too few for the graph to say so, so this end is
in `CUTS` in objects.py, with its reason.

119FC was three objects: 119FC (the banks and the voices), 12C84 (the
stream, `D_800A0968`) and 13B14 (the game's sound over the two). `$gp`
cuts 13B14 off: `D_8009F27C`, its own, is by `lui` in 12C84's
`func_80022BEC`. The cut at `func_80022484` is by hand (`CUTS` in
objects.py): `func_80021740` and `func_80022B84` are the same function,
one copy each side, and `.sbss` starts again, aligned to 8, at 0x8009F630.

`$gp` also shows objects that are cut too finely, which objects.py doesn't act
on yet. An initialized datum in `.sdata` or a static in `.sbss` is
`$gp`-relative in its own object only, so functions that share one so, and
those whose data lies between theirs, are one object:

- 2B10C, 2FD30, 2FD70 and 30BD0: `D_8009F30C`, `D_8009F310`, `D_8009F314`
  and `D_8009F31C` are 2B10C's and 2FD70's, 30BD0's `D_8009F318` between
  them.
- 51FD8, 548D8, 5491C, 54EBC and 550BC: `D_8009F808`, `D_8009F80C`.

670C4 (main and the crash screen) and 67EB8 (the menus) are cut at
`func_800776B8` by the same evidence, and 73BA8 starts at `func_80083428`:
`func_800833A8` before it reaches 67EB8's `D_8009F3D8` and `D_8009F3E0`
(`GP_CUTS` and `NAMES` in objects.py).

(41EA0 and 48F14 share `D_8009F7C4` so in us only, and `.rdata` has a
boundary between them.)

The cut is evidence, not proof: a boundary can still move when an
object's C is written and matched. `--explain` prints the reason for
each cut.

eu's and de's objects are us's, mapped through the aligned functions
("Versions", below). They have the same names (us's image offsets) in
every version.

### Versions

The C is written once, with us's names, and builds all three versions.
`tools/vermap.py` writes `vermap.eu.txt` and `vermap.de.txt`, splat
symbol files that name each of eu's and de's functions and data after
us's. The function lists are aligned on their bodies, with what the
linker fills in masked:

| | identical to us | changed in place | its own |
| --- | ---: | ---: | ---: |
| eu | about 1,700 | 68 | 3 |
| de | about 1,700 | 62 | 1 |

The data comes from what aligned instructions refer to. An answer that
lands in another section is a changed instruction, not a move, and is
ignored. What us doesn't have keeps its own address name with `_eu` or
`_de` after it.

### The shifted build

`make SHIFT=1` (`make shift-build`) links the same objects into
`build/<v>-shift/` with padding, so every address in the image moves
(`tools/ld_shift.py`). `SHIFT_PAD` is `0x100,0x100,0`: 0x100 bytes of
zeros at the start of `.rdata` and 0x100 at the start of `.text`. So
`.text` moves by 0x100, and `.data`, `.sdata`, `$gp` and the bss move by
0x200. The executable keeps its size because the pads come out of the
image's tail of zeros (0x2D8 bytes in us), so the disc's files don't move.
`find_abs.py` finds nothing in the shifted build either.

`make shift-check` runs the shifted build against the original in an
emulator and compares what the game does (`tools/shift_check.py`). The
method is FutureTankSR's (its docs/LAYOUT.md, "The shifted build"):

- **The emulator.** PCSX-ReARMed, interpreter only, with the HLE BIOS
  (`tools/get_psx_core.sh`, sha256-pinned). It is driven headless by
  `tools/src/psx_run.c`. Two runs of the same disc are the same to the
  byte.
- **The input.** `tools/inputs/mission1.<v>.txt` boots the game, skips the
  intro, and takes Crime War single player into the first zone (Griffith
  Park): driving, turning, every weapon, the view, the shoulder buttons.
  eu's script picks French at its language menu, so that run covers the
  French missions and movies. The scripts' comments say what is on the
  screen when.
- **What is compared.** The original runs twice and the shifted build
  once. Every frame's picture and sound has to be the same. At each
  checkpoint, VRAM and SPU RAM have to be the same byte for byte, and
  main RAM word by word:
  - the kernel's RAM and the stack, at the same addresses in both builds;
  - every label's data, at its own address in each build, with in-image
    addresses translated.

  The code (`text0` and `.text`) isn't compared, because its relocated
  instructions differ by design.

  Future Cop adds two things to what FutureTankSR accepts:
  - **The heap.** The BIOS keeps InitHeap's arguments with the heap start
    at the bss's end + 4, as Steel Reign does, and Future Cop also keeps
    its own copy at + 0. The BIOS's first block header (12 bytes at the
    heap start) is compared at its own address in each build, with its
    size field (in 8-byte units) smaller by the shift.
  - **Partly overwritten pointers.** A moved address whose low or high
    half has been overwritten, and a difference equal to the shift
    divided by 2 to 16, count as values made from addresses. They are
    listed, not failed.

All three versions pass:

| | frames | checkpoints | the shifted build plays differently from |
| --- | ---: | ---: | ---: |
| us (NTSC) | 1-5250 | 18 | 5277 |
| eu (PAL, French) | 1-4400 | 15 | 4546 |
| de (PAL) | 1-5000 | 17 | 5065 |

Every frame is the same, VRAM and SPU RAM are the same at every
checkpoint, and main RAM is the same at every checkpoint (about 2,600
words of it, in de, addresses that moved and were translated). The check can't
run further, because the game itself reads its own code addresses.

#### What depends on code addresses

Two things the game does read stale bytes of code pointers. Both make
its behaviour depend on where its code sits, so neither the shifted build
nor a port can play exactly as the original does past them:

1. **An uninitialized stack field.** `func_8002A5F4` (us) copies byte
   +0x1C of a struct on its caller's stack (at 0x801FFDE8 in the run).
   The caller never sets that byte, so it holds the low byte of a stale
   return address. With pads of 0x10, the run diverged early. With
   multiples of 0x100, low bytes stay the same and so does the run, which
   is why `SHIFT_PAD` is what it is.
2. **Reused pool objects.** An object pool's entries are reused without
   being cleared. Fields at +0x28 and +0x29, which held a code pointer in
   the entry's previous life, are then read as bytes, and the second byte
   of the old pointer decides a branch. The reader is `func_80075A84`
   (us), `func_80076168_eu`, `func_80075DA4_de`. This is the divergence
   that ends each script's check (5277 in us).

For the port and for online matches, these are bugs to keep: each
player's machine has to read the same stale values. The port either
lays out its code pointers so those bytes come out as the PlayStation's,
or, better, keeps the original's values in the objects' fields
(phase 6 and "Online matches" in docs/ROADMAP.md). The objects these
fields belong to get their struct types in phase 4. When they do, the
stale fields get named members, typed as what the reuse makes them.

#### Test beds

No TAS of Future Cop exists to use as input. TASVideos doesn't list the
game; its one forum thread (2011) found that PCSX-rr and PSXjin couldn't
run it. What the game does carry is its own recordings of play, which
make better test beds than any hand-written script. Each disc has four
(us's and de's are the same bytes, eu's differ):

| file | what |
| --- | --- |
| `CW/M2C_A1.DEM` | a Crime War mission |
| `PA/CONFT_A1.DEM` | a Precinct Assault match, one player |
| `CW/M3B_B1.DEM` | a Crime War mission, two players, split screen |
| `PA/SLIM_B1.DEM` | a Precinct Assault match, two players, split screen |

docs/ASSETS.md, "Demos", has their format, and `make demo-check`, which
plays them on the pads. The executable names them with `%s_%c%d.dem`, A for
one player and B for two. Left at the main menu, the game plays its attract
loop: the intro movie again, then the four demos in the order above
(67EB8.c's `D_8009B734`) with the menu in between, then the credits.
`tools/inputs/attract.<v>.txt` only gets to the main menu (eu's picks
French first) and lets that loop run, so the shift check covers more
levels, both modes with one and two players, and the credits.

| | attract loop | checked |
| --- | --- | --- |
| us | demos from about 9000, 14500, 19500, 25000; credits by 30000 | all of it, 1-30000 |
| eu | demos from about 8100, 12600, 17500, 22000; credits by 26500 | 1-9000 |
| de | demos from about 7200, 12000, 16500, 21900; credits by 24000 | 1-9000 |

In eu and de the first demo reaches the stale pool-object byte above
(eu at frame 9068, in `func_80076168_eu`), so their checks end at 9000.
us's demos never read it. The original's own two runs are the same to the
end in all three, so the demos replay deterministically. The us run also
shows the heap allocator's `free()` (`func_8008CB40`) copying a free
block's size, which is smaller in the shifted build by the shift in 8-byte
units. shift_check counts that as a value made from an address.

`make shift-check` plays both scripts (`SHIFT_INPUTS`, default
`mission1 attract`).

**A match also depends on how much memory is free.** With 4 bytes of zeros
at the end of us's `M3B_B1.DEM` (no sector more, the match starting at the
same frame), the random generators part at the match's frame 516 and the
players' health at 543. The recording is a block at the bottom of the game's
heap (func_80017EBC, kind 2), and objects come down from the top, so the
free range between them gets 4 bytes smaller. By frame 505 it is all but
used up: 0xA0 bytes in the original, 0x9C with the longer file. In frame 506
a block of 0x9C bytes and its header fit exactly in the original. With the
longer file they don't, the block comes from `malloc3`, and from there other
objects find room or none. That the match starts later isn't it: held up for
4 vertical blanks in its frame 50, 100, 200 or 300, the match stays the same.
So `move-check` doesn't grow the recordings, and any file or struct that is
kept in this heap and gets larger can change a crowded match.

For the port, the demos are the natural first regression test. The
game's own code replays them with no input from outside, so a port that
plays them to the same frames is right, and the PlayStation's runs (frame
hashes from `psx_run`) are the oracle. For online matches, the
two B demos are two-player input streams with known results.

#### The emulator's debugging switches

`build/tools/psx_run` takes, beyond the checkpoints and input:

| variable | what it writes |
| --- | --- |
| `PSX_RUN_CYCLES=<file>` | per frame: `frame instructions cycle` |
| `PSX_RUN_CYCLES_FRAME=<n>` | with the above, `J pc cycle` for each jump in frame n |
| `PSX_RUN_WATCH=<addr>` | `W frame pc old new` for each write to a word |
| `PSX_RUN_REGS_AT=<pc>` | `R frame pc` and the 32 GPRs each time pc runs |
| `PSX_RUN_TRACE`, `PSX_RUN_HOOKS` | an instruction trace, and named hooks |
| `PSX_RUN_MDEC=1` | the MDEC's arithmetic by `port/mdec` (docs/PORT.md, "Where the emulator is wrong") |
| `PSX_RUN_GPULOG`, `PSX_RUN_SPULOG` | GPU commands and SPU writes, with the core's patches |
| `PSX_RUN_PLAY=<file>`, `PSX_RUN_PLAY_LOG=<file>` | demo recordings on the pads, frame for frame of the game's; words logged and RAM dumped at the game's frames (`tools/demo_play.py`) |
| `PSX_RUN_RAM_AT`, `PSX_RUN_POKE`, `PSX_BIOS` | RAM dumps at given frames, writes into RAM, a real BIOS |
| `PSX_RUN_CARD1`, `PSX_RUN_CARD_EVENT="<frame>,out <frame>,in"` | a memory card image or `none`, and the card taken out and put in |

To find where two builds part, compare the two runs' `PSX_RUN_CYCLES`
files for the first frame that differs. Then compare that frame's jumps
(`PSX_RUN_CYCLES_FRAME`), translating the shifted build's addresses with
its map, and watch what the branch read (`PSX_RUN_WATCH`).
