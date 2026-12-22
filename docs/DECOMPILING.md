# Decompiling

How the C is written and checked (docs/ROADMAP.md, phase 4).  The C is in
`src/<object>.c`, one file per object of `objects.us.txt` (the game's
objects, named by us's image offset, the same in every version).  The
method is FutureTankSR's (`../FutureTankSR/docs/DECOMPILING.md`), with
this game's compiler, versions and object model; `34DB0` (one kind of
object and its tracks) is the first object in C and shows each step.

Upstream's 522 matching functions (`src/game/<address>.c`,
`config/us/matching_units.json`) are a separate lane (`make
verify-matching`): they are drafts for the objects they belong to, taken
into `src/<object>.c` and typed when that object is decompiled.  The lane
stays whole (its report and tests count its 522); `src/game/` is not
built into the executable.  All of its functions that are the game's, 435,
are C in the objects now (`tools/progress.py --units`); the other 87 are
the libraries'.

## The pipeline

- **An object is C when `src/<object>.c` exists.**  `tools/layout.py`
  then makes its text a `c` subsegment of `fc.<v>.yaml`; splat writes no
  `asm/<object>.s` but one `asm/nonmatchings/<object>/<function>.s` per
  function the file still has as `INCLUDE_ASM("asm/nonmatchings/<object>",
  <function>);` (include/common.h; the asm goes in through maspsx's
  `__maspsx_include_asm_hack_`).  `tools/c_stub.py <object>` writes the
  file with every function `INCLUDE_ASM`: it builds and matches as it is,
  and is where an object starts.
- **The rule** (Makefile): `cpp -P -undef -nostdinc -I include -I src
  -DVERSION_<V>=1 | cc1 -quiet -G8 -O2 | maspsx --aspsx-version=2.56
  --expand-div -G8 --use-comm-section --macro-inc | as`, with cc1 Sony's
  GCC 2.7.2 (below, "The compiler").  A file that needs other flags gets a
  target-specific line; none does.  `tools/cc.sh` is the same pipeline
  as one command (the permuter's compiler).
- **Data** stays in `asm/data/` until the C defines it, then
  `data_split.txt` places the C's (below, "Data").
- **The link**: `tools/data_split.py <v> --prelink` checks every C object
  against `data_split.txt` and writes the link's list of undefined symbols
  without what the C defines.
- **eu and de** build from the same C: `vermap.<v>.txt` (`tools/vermap.py`)
  names their functions and data with us's names at their addresses (a
  function whose code differs is still mapped, and `--functions` says
  which); a version's own symbols with no us counterpart are
  `<name>_<v>`.  Differences are `#if VERSION_EU` / `VERSION_DE`.

## The loop

One object at a time, leaves first (the objects that call least of the
others; `tools/objects.py --explain` and the call graph).  For object `X`
(us extracted, `make clean && make VERSION=us extract` first):

1. **Claim it.**  `tools/c_stub.py X`, then `tools/layout.py us && make
   VERSION=us extract && make VERSION=us`: still matching, now with
   `asm/nonmatchings/X/*.s`.  Write `include/X.h` with the prototypes of
   X's functions, in address order, as they become known.  Prototypes of
   other objects' functions go in *their* headers (`include/4214.h` for
   the allocator), even while those are asm: one header per object keeps
   parallel work out of each other's files.
2. **Draft a function.**  `tools/m2c.sh <function>` (m2c with every header
   of `include/` as context).  Type it: Psy-Q's calls from `include/psyq/`,
   the game's structs from `include/game/` or the owner's header; no byte
   offsets, no `void *` for an object.
3. **Replace its `INCLUDE_ASM`** with the C, `make VERSION=us`, and
   `tools/fdiff.py <function>` (the original's words against the build's;
   relocated fields masked).  Iterate until it says OK.  `tools/permute.sh
   <function>` sets up the permuter when the difference is register
   allocation or scheduling: `nice -n 10 .venv/bin/python3
   tools/decomp-permuter/permuter.py -j8 permuter/nonmatchings/<function>`;
   read what it finds for the idea, not the code.
4. **Data.**  When X's functions are C, its data is next: define it in
   the C (typed, in the original's order, `tools/data_c.py` for a first
   initializer), `tools/data_split.py us --add X` for the
   `data_split.txt` line, then `tools/layout.py` for each version, extract
   and build.
5. **eu and de.**  `make clean && make VERSION=eu extract && make
   VERSION=eu` (then de); `tools/vermap.py --functions X` lists the
   functions a version changed; fix them with `#if` and `tools/fdiff.py`.
6. **Near misses** that resist stay `INCLUDE_ASM` with their C beside them
   (below), so the build keeps matching.
7. **Check and commit**: every version from `make clean` (extract, `make
   check`, `layout-check`, `nonmatching-check`), `shift-check` after data
   moved, `make selftest`; `make progress`.

## Data

Each C object's `.rodata`, `.data`, `.sdata`, `.sbss` and `.bss` is placed
by a line of `data_split.txt`:

    # object  section  size    us          eu          de

The size is the compiler's (`tools/data_split.py` fails the link when it
isn't; `us=..,eu=..` where the versions' C differs, `-` for none); the
addresses are where the data starts in each version.  `tools/layout.py`
cuts the asm's data there, so the rest stays asm around it.

- Globals in `.data` need an initializer, or GCC makes them commons
  (below).  GCC 2.7.2 emits them in definition order: define them in the
  original's.
- **8 bytes or less go in `.sdata`**, but for an array whose size isn't
  written (`static u8 D_8009AC50[] = { 3, 2, 1, 0 };`): that goes in
  `.data`, if no declaration before it gives the size.
- **`.sbss` and `.bss`** (no initializer) are the object's own only when
  `static`.  GCC emits them in the order they are first declared, a
  header's `extern` included.  One that other objects use too is `BSS` in
  its owner's C and `extern` in its header (`include/common.h`:
  `BSS_GLOBAL(name)` as well for one of `.sbss`; maspsx makes `.bss`'s
  global itself).  Each variable of a `.bss` starts at a multiple of 16
  from the object's start (`tools/maspsx_bss.patch`), and each object's at
  a multiple of 8: what the sizes leave over that is a variable no code
  uses, or a type that is too small.
- **Commons** are the globals without an initializer (`s32 D_8009FAC8;`).
  The original's linker put them after all the objects' `.sbss` and `.bss`
  in an order of its own, which differs between us, eu and de: the C of
  the owner declares each without `extern`, with its type and size, and
  the labels in `asm/data/` (4214_8009F98C, and LIBPAD's `.bss`, where the
  libraries' are between them) only say where the link puts it.  The owner
  of one of 8 bytes or less is an object that reaches it through `$gp`, or
  only by its address or an index; of a larger one, the object that fills
  it or the first that uses it.
- **Two objects that were one file** in the original (docs/LAYOUT.md,
  "Objects") share statics: one defines them, and the others name them
  `COMMON`, so that they reach them through `$gp` too.
- `$gp`: maspsx makes an access `$gp`-relative only for a symbol the file
  defines in `.sdata`/`.sbss` or declares as a common, at `-G8` (8 bytes
  or less); an `extern` gets `lui`/`addiu`.  The C has to say which.

### What stays asm

`tools/progress.py <v> -v` lists the variables the C uses and none of it
defines (after a build).  They are:

- `D_8009F9A4`, `D_8009F9F8`, `D_8009FAD4` (5A31C's and 670C4's) and
  `D_8009FA18` (1AD98's): commons that each of their users reaches by
  `lui`, so a file that defines them would be another one, and nothing
  says which.
- `D_80010000` to `D_8001002C`, 0x30 bytes at the load address, before
  text0's handwritten code and in no C object's part of any section
  (CA7C's C uses them).
- `D_8009EA04` and `D_8009EA08`, libsn's.

The rest of `asm/data/` is the libraries' data, and the words that align
one object's part of a section to 8 after another's.  The code that stays:
the libraries; the handwritten objects text0, A104, A7CC, 2FD30, 34A60,
48ED4, 548D8 and 54EBC; 4214's `func_80013ECC`, 14FA8's six that switch
stacks (`func_80026D1C` to `func_80026E5C`), 550BC's `func_800648BC`; and
670C4's `func_800768C4` with `D_80076A0C`.  No near miss is left.

## Headers

- `include/common.h`: the types (`s32`, `u8`, ...), `INCLUDE_ASM`,
  `SIZE_CHECK`, `ARRAY_COUNT`, the version macros.  Upstream's
  `include/game/types.h` defines the same types under the same guard, so
  the two lanes' headers mix.
- `include/psyq/`: Psy-Q's libraries as we declare them, from the
  documented API, not Sony's headers.
- `include/<object>.h`: what object X exports (prototypes, its globals as
  `extern`, structs only it owns), in address order.
- `include/game/<topic>.h`: structs shared by several objects.
  `game/object.h` is the object model (below).
- A struct whose meaning isn't known is `UnkStruct_<address>` (the
  address of a global of the type, or of the function that shows it best),
  its fields `unkXX` by offset, each with a comment when something is
  known; `SIZE_CHECK(type, size)` after it, marked `(the part known)` when
  the struct goes on.  `tools/structs.py --check` (in `make layout-check`)
  fails on a struct defined twice, one without a `SIZE_CHECK`, or headers
  that don't compile together.

## The objects of the game

Most of the game's code is kinds of objects built on one base, which
`include/game/object.h` has as far as it is known:

- **The record**: each object comes from a record of a mission file's
  `tACT` chunks (the tag 0x74414354), `UnkStruct_8003C2A4`; each kind's
  record goes on past the common part (34DB0's is 0x60 bytes).
- **The base**: `UnkStruct_8003C14C`, 0x64 bytes, which 2B10C's
  `func_8003C14C` fills from the record.  Each kind is a struct of its
  owner's that starts with it (`UnkStruct_80043430` in `include/30BD0.h`,
  0xAC bytes), allocated with 4214's `func_80017EBC(size, kind)`.
- **The handler** at +0x24: `s32 (*)(s32 msg, UnkStruct_8003C14C *obj,
  s32, s32)`.  A kind's handler calls `func_8003C7B8` first, switches on
  the message (an unsigned switch: `switch ((u32) msg)` matches, a signed
  one doesn't), and passes what it doesn't handle to `func_8003C980`, the
  default.  It takes the base and casts it to its kind where it needs the
  kind's fields.

## Near misses

A function that doesn't match yet keeps its C next to its asm:

    #ifdef NON_MATCHING
    /* 4 differing words (us 4, eu 4, de 4): the multiply's register */
    s32 func_80044B34(...) { ... }
    #else
    INCLUDE_ASM("asm/nonmatchings/34DB0", func_80044B34);
    #endif

`tools/nonmatching.py` (`make nonmatching-check`) compiles every such file
with `-DNON_MATCHING` and fails when a function differs in more words than
its comment records for the version.

## Fakes

When a near miss only matches with C nobody would have written (a dead
statement, a variable used once just to move a register, a statement
order that makes no sense), it may go in as a match, with the oddity
marked where it is:

    /* fake: <what it does and why only it matches> */

`make progress` counts the markers per object; they are burned down later.
A fake never changes behaviour on PC: when it would, the port's correct
code goes beside it under `#ifdef TARGET_PC`.

## Pitfalls

- **Struct copies.**  Three words loaded, then three stored, is a struct
  assignment (34DB0's `func_80044610` copies `unk28` whole:
  `UnkStruct_80044610`); field by field interleaves the loads and stores.
- **The arguments a callee takes.**  A missing `move $a1, ...` before a
  call can mean the callee takes fewer arguments: check its asm
  (`func_800427E8` takes one).
- **Parameters as variables.**  A parameter reused as the loop variable,
  or as the temporary of a later computation, keeps the original's
  registers where a new local takes another (`func_800445B0`,
  `func_80044B34`'s `arg3`).
- **Statement order is register order**, and a chain (`a = b = x`) or a
  read back of what was just stored (`track->unk4 = ...; entry =
  track->unk4;`) decides what is reloaded.
- **Shared subexpressions**: `a->b != NULL && a->b->c != NULL` written
  out in full, not with locals, matched `func_80044610`; locals moved its
  registers.
- **A different callee is invisible to the tools.**  `tools/vermap.py
  --functions` and `tools/fdiff.py` mask the targets of `jal`, so a
  version that calls another function looks identical: 30BD0's
  `func_80042AF4` calls `func_80019668` in us and `func_800196C4` in eu
  and de, at twelve sites, and only the sha1 showed it.  Build every
  version.
- **`$gp` with an offset** (a field of a small struct or array reached
  `$gp`-relative) needs a symbol the file defines in `.sdata`/`.sbss`, or a
  `static`: a common doesn't do it (48F14).
- **Statements around a call** can be scheduled across it: an assignment
  written after the call can come out before it, and the other way round.
- **Swapped `$v0`/`$v1`**: an intermediate product written into its own
  variable (`reach = r + twice; reach = (reach * r) >> 12;`) fixed
  48F14's `func_8005D8F4`.
- **A cast at a function's start** (the handler's parameter into a local of
  its kind) can change the order the registers are saved in; then the
  parameter really had the kind's type (`func_8005908C`).
- **An error exit** as `do { ...; if (bad) break; ... } while (0); return
  valid;` looks like an idiom of the original. Its signs: prologue saves not
  mixed with the first loop's setup, a flag in a later saved register than
  expected, delay slots filled from the fall-through (67EB8's
  `func_8007EA78`).
- **The same statement at the end of every `case`** stops cross-jumping.
- **Row, then field**: `chosen = arr[row].unk4; choice = &arr[row];` gives
  the original's order of loads (67EB8).
- **Global or local register.**  A variable set in one block and dead there
  is allocated by local-alloc, which can give a result the register of an
  operand that dies in it.  One set several times, or used in several blocks,
  is allocated later, globally, and never shares that way.  So a variable
  reused for something else, or one split in two, moves registers: a raw
  value in a local of each block and the shifted one in a variable the blocks
  share (64904's `func_80074104`), a macro's own `s32 a, b` in its braces
  (280BC's `func_80038A00`).
- **`do { ... } while (0)`** (a macro, usually) counts as a loop: what is used
  inside gets a higher allocation priority (51FD8's `func_800619C0`), and cse
  stops sharing addresses across it, so the loop pass sees each one
  (`func_80062614`'s `cell[width - 1]`, `cell[width + 1]` become one stepped
  pointer; writing that pointer in C gives one too many).
- **Sums into locals before the stores** (`x = a + b; z = c + d; p->x = x;
  p->z = z;`) change the order of the loads (41EA0's `func_800518A8`, 51FD8's
  `func_800619C0`); a struct is best filled whole, in field order (74FE0's
  `func_80085228`).
- **Halving a product**: `(u32) (x * k) / 2` in one expression gives
  `mflo tmp; srl`, `v = x * k; v >>= 1;` keeps one register.
- **Two instructions combine would have made one** (`slt` and `beqz` for
  `blez`, `move` and `negu`): the first's result was used again, or was in
  another block, when combine ran.  3803C's `func_80048A14` only matches
  with a fake that says so.  For a `move` see "read again" below.
- **Clamps and tests whose result is never used** were kept alive by a use
  that combine removed later (3D084's `func_8004F09C`).
- **A `$gp`-relative global in us can be another object's array in eu and de**
  (48F14's `D_8009F7C0`): declare it per version.
- **A scalar's load moves above a struct's store**, but not above a store
  through a plain pointer: the scheduler takes a global scalar and a field
  at a varying address for different memory.  So whether a global is `s32`
  or `s32[1]`, and whether a primitive is filled through its fields or
  through `u32 *` (Psy-Q's macros), shows in the order (5F2F0's
  `func_80071FA4`).
- **A store made twice** (`obj->unk76 = 0x14;` again further down) leaves no
  instruction, as cse drops the second, but its value stays live up to
  there and gets another register (5F2F0's `func_8006EB80`: `$a2`, past the
  call's `$a0` and `$a1`).
- **Memory read again after a store** leaves a `move`: cse has forgotten the
  value, but the pass after reload finds it still in a register.  So `move
  $s1, $v0; sra $s1, $s1, 17` or `move $v1, $a1; negu $v1, $v1`, where the C
  gives one instruction, is a field read again, not a local of it (550BC's
  `func_80066C9C`, 280BC's `func_80037EB4`).
- **The same statement in both branches** is one in the code (cross-jumping,
  after the registers are given), but counts twice before.  It was behind
  most of the fakes that only moved a register or stopped cse: write the
  statement in the `if` and in the `else`, or a test's two halves as `if (a)
  { x; } else if (b) { x; }` (3803C's `func_800487CC`, 41EA0's
  `func_800549F0`, 73BA8's `func_800841C4`, 670C4's `main`), and the same
  for an early exit's stores (3F8F0's `func_80051580`).  It also ends cse's
  path, so a copy of a variable stays a copy (74FE0's `func_800879DC`).
  The priority in the global allocation is log2(uses) * uses / length:
  `cc1 -dl -dg` shows both and who comes first.
- **Vectors are `s32 *`** in many functions: `v[0]` through a pointer is a
  plain word to the scheduler, `v[1]` and `v[2]` are a struct's.  When only
  the first word moves, use `AXIS`, `ADD_VECTORS` and `COPY_MATRIX`
  (include/4214.h), not the fields (2B10C, 5F2F0, 30BD0).
- **A clamp as one expression**, `d = d < -k ? -k : d > k ? k : d;`, into
  the variable it reads, needs no second variable (41EA0's
  `func_80051EB8`).
- **`x * 2` of an `s16` loads it signed, `x << 1` or `x + x` as `lhu`** when
  the result is a halfword (64904's `func_800752E0`); `y++; y++;` isn't
  `y += 2` to the allocator (67EB8's `func_8007D7CC`).
- **When hand variants stall**, search: a template of the function with
  alternatives and permutable statements, enumerated or climbed at about a
  thousand variants a second, found most of the last near misses
  (`scratch/a26/ev.py` and `cl.py` of the main checkout).  Check that a
  result still means the same: a short distance is often a wrong program.
  `scratch/a38/clm.py` found the last one: it inserts, moves and deletes
  statements, evaluates them to throw out the wrong programs, and compares
  the compiler's asm with the original's without assembling it.  Then
  delete what the match doesn't need.
- **`--use-comm-section` and `.comm`**: an uninitialised global is a
  common, not the object's data (above, "Data").

## Names

`symbol_addrs.<v>.txt` has every name, with its evidence on the line above
it; Psy-Q's library names are generated by `tools/gen_symbols.py`
(docs/LIBRARIES.md).  Everything else keeps its address name
(`func_80044610`, `D_8009AA38`), us's address in every version.

## The compiler

Future Cop's game code was built with **Sony's GCC 2.7.2 (`gcc-2.7.2-cdk`,
the PlayStation SDK's build, version string 2.7.2-970404) at `-O2 -G8`**,
assembled by Psy-Q's ASPSX, which maspsx reproduces as
**`--aspsx-version=2.56 --expand-div -G8`**.  The Makefile has it as
`CC1`, `CFLAGS`, `MASPSX_FLAGS`.  This is not FutureTankSR's
compiler (Psy-Q's `gcc-2.7.2-psx`, `-G8`).

### The evidence

Upstream's 435 matching game units (the libraries left out), compiled
from their C as it is, through the plain pipeline (no asm patching, no
per-unit flags), with every compiler at `-G0`, `-G4` and `-G8` and every
ASPSX version maspsx knows; a unit matches when every word is the
original's, relocated fields masked.  The tool is
`scratch/compiler/sweep.py` of the main checkout, its result
`scratch/compiler/result.tsv`.

| toolchain (ASPSX 2.56) | match |
| --- | ---: |
| gcc-2.7.2-cdk -O2 -G4 | 371/435 |
| **gcc-2.7.2-cdk -O2 -G8** (the build: below) | **369** |
| gcc-2.7.2-psx -O2 -G4 | 269 |
| gcc-2.7.2-cdk -O2 -G0 | 255 |
| gcc-2.6.3-psx -O2 -G4 | 247 |
| gcc-2.8.0-psx, 2.8.1-psx -O2 -G4 | 119 |
| ASPSX 2.08, 2.21, 2.34 (any compiler) | 70 at most |

- **ASPSX**: 2.56, 2.67, 2.77 and 2.86 give the same bytes for every
  unit; 2.56 stays until a function separates them.
- **-G8, not -G4**: on upstream's units -G4 matched two more
  (`func_80021998`, `func_80021DAC`), but that was their C's declarations:
  both are 119FC's, which matches whole at `-G8`.  The objects' data
  decides it: 3803C's strings of 5 to 8 bytes (`"%03ld"`, `"L%02d"`),
  EB18's `"Empty"` and 13B14's 8-byte `D_8009F640` are in the original's
  `.sdata`, where GCC puts them only at `-G8`, and every object in C
  matches at `-G8` in all three versions (none needs `-G4`).  The code is
  the same at either except where a global of 5 to 8 bytes is reached.
- **The rest**: 22 units match with `gcc-2.6.3-psx` or `gcc-2.7.2-psx`
  but not the CDK compiler, and 25 with none.  They are scattered thinly
  among CDK matches, every object has CDK matches, and the misses' C was
  tuned against upstream's compilers; so the whole game has one setting
  and those units are rewritten for it when their objects are decompiled.
  34DB0's `func_80044AE8`, one of the 22, matches with the CDK compiler
  in `src/34DB0.c`, and the object as a whole matches worse with either
  `-psx` compiler.

maspsx is patched twice, by `make toolchain`.  `tools/maspsx_bss.patch`
is about where a `.bss`'s variables start ("Data", above).
`tools/maspsx_mflo_load.patch`: between an `mflo` and a multiply with one
load between them, ASPSX always adds a nop, and maspsx did only when the
multiply uses the loaded register (3F8F0's `func_80050B54`).

The libraries are Psy-Q's (docs/LIBRARIES.md), matched as bytes; they
stay assembled, so their compiler isn't needed.
