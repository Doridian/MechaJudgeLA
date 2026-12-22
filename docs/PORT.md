# The PC port

MechaJudgeLA is a port of Future Cop: L.A.P.D.: the same `src/*.c` as the
matching PlayStation build, compiled by the host's compiler with
`-DTARGET_PC` and linked with replacements of Psy-Q's libraries (`port/`).
There is no emulated CPU, no 2 MB RAM array and no 32-bit mode. The player
brings the disc; nothing of it is in the repository.

The architecture and most of the platform layer are FutureTankSR's
(`../FutureTankSR/docs/PORT.md` and its `port/*/README.md`, which the
comments here point to for the hardware's details and their sources). This
document has what is different here and what anyone changing `src/` needs.

## Where it is

All three versions play the game's start: the legal screen, the EA
movie, the intro (picture and sound), the title, the menus of the front
end (their 3D background, movies, memory card check, zone map, weapons),
with no report from AddressSanitizer or UBSan in the runs tried (us's
most: scripted walks through the menus; eu and de one straight walk
each). Starting a mission stops it at `func_80063428`, the first function
of 550BC the loader needs, which has no C on main yet (exit code 3, "What
is missing"). Nothing after that has run.

It has not been compared frame by frame with an emulator: there is no
`make port-check` yet.

## Building and running

```
make VERSION=us extract && make VERSION=us      # the port reads the extract and the link
make VERSION=us port                            # build/port-us/mechajudgela
make VERSION=us port-test                       # and the tests (ctest)
build/port-us/mechajudgela "disc/us/<the disc>.cue"
```

`make port PORT_FLAGS="..."` passes CMake options: `PORT_SANITIZE=ON`
(ASan and UBSan), `PORT_MSAN=ON` ("What was never set"), `PORT_SDL=OFF` (headless only), `PORT_GAME=OFF` (the
libraries and their tests, no extract), `CMAKE_C_COMPILER`. It needs
CMake, Ninja, clang (`exe_data.py` reads the C through clang's AST even
when gcc compiles it) and SDL2 for the window. A build is for one version
and checks the disc's.

Options of the program: `--help`. For tests: `--headless`, `--frames N`,
`--hash` (each frame's picture as a hash), `--shots DIR`, `--wav FILE`,
`--input FILE`, `--card1`/`--card2 FILE|none|blank`.

### Input

`--input`'s lines are `FRAME BUTTON...`: from that vertical blank on these
are held, until the next line (`-`: none). `every N BUTTON...` taps,
`2:BUTTON` is the second pad's, `LX=`, `LY=`, `RX=`, `RY=` (0 to 255) a
stick. This gets to the main menu in some 700 frames:

```
0 -
420 START
424 -
560 START
564 -
700 START
704 -
```

### Memory cards

Card images as emulators have them (`port/host/cards.c`). A window's
slot 1 is a file in the user's data directory; headless, a blank card in
memory. The game's EB18 drives the card by events with handlers, so an
operation ends at the next vertical blank, not within the call
(`port/psyq/libcard.c`).

## What is in port/

| Directory | What |
| --- | --- |
| `psyq/` | libapi (heap, events), libetc (VSync, callbacks), libcd, libpad, libcard, libc's `rand` and `sprintf` |
| `gte/`, `gpu/`, `spu/`, `mdec/`, `xa/` | the GTE and libgte, the GPU's front end with the software renderer and libgpu, the SPU and libspu, the MDEC and libpress, the disc's image with CD audio and XA |
| `host/` | `main`, window, sound, input, cards, disc, and the executable's data |
| `standins/` | C for what isn't C in `src/` |
| `tools/` | `exe_data.py`, `missing.py` |
| `tests/` | the tests below |

**The executable's data.** `src/` declares data that is still in the asm.
`port/tools/exe_data.py` finds each such variable's address in the link,
defines it in the host's layout next to the object that declares it
(`gen/tu/<object>.c` includes the object) and writes a table of which
bytes of the player's executable go where, pointers resolved. The program
fills them at the start (`port/host/exefill.c`).

**Time.** There are no interrupts and no second thread for the game. A
vertical blank happens in `VSync()` and in `port_idle()`: it advances the
clock, runs the VSync callback, the cards and the pads. The SPU's samples
are the clock the CD drive reads by. So a run is a function of the disc,
the inputs and the cards: two runs, and clang's and gcc's builds, give the
same picture hashes.

## Writing C that is also the port's

One approach per kind of obstacle:

| What | How |
| --- | --- |
| an address in an integer | `uintptr_t`, `intptr_t` (`u32`, `s32` on the PlayStation); a handler's third argument and result too |
| `(s32) pointer`, a missing prototype, a pointer of another type | an error in the port's build: fix the C or include the header |
| sizes | `sizeof`; `SIZE_CHECK` counts on the PlayStation only |
| the ordering table | `setaddr`, `getaddr`, `addPrim`: a link is a whole pointer there. A depth kept in a primitive's tag goes through `setaddr` too (A874's `DEPTH`) |
| lists of arguments walked by address | `va_list` |
| **a file's words the loader turns into pointers** | "The disc's files", below |
| scratchpad | `SCRATCHPAD` (an array of the port's) |
| hardware registers | through named macros, which `port/standins/prepend/<object>.c` redefines (CA7C, 78EC8) |
| GTE macros | `include/psyq/gte.h`'s, done by `port/gte/gte_macros.c` |
| a loop that waits for an interrupt | "Busy waits", below |
| two variables used as one array | one array on `TARGET_PC` (48F14's D_8009F7C0) |
| reading at NULL, before or after an array | harmless on the PlayStation; a `TARGET_PC` guard that says so |
| `%ld` | the port's `sprintf` drops the `l` (a PlayStation long is 32 bits) |
| the game's heap | `ALLOC` and its like (`include/4214.h`), "The game's memory", below |
| a struct standing in for another kind's | the kind's own struct: with pointers in them, their fields are elsewhere on the port |
| reading what was never set | `port_unset()`, "What was never set", below |

A change for the port only is `#ifdef TARGET_PC`; `make check` must still
say OK.

### The disc's files

A pointer needs 8 bytes and the file has 4, so a loader that stores one
back into the file can't on the port. Data without pointers is used
where it was read, as on the PlayStation. For the rest:

- If one offset per record is all, it stays an offset and its user adds
  the base (39C00's `FUN_TEXT`, 190BC's `CHUNK_BUFFER`).
- Otherwise the loader makes the struct in a block of its own with
  `port_entry_block(entry, size)` (A16C): zeroed, and freed with the
  file's entry, which must then be freed with `FREE_ENTRY`. The file's
  own layout is a struct of 32-bit words beside it: 361C's model
  (`ModelChunk`), 48F14's spawners, 190BC's `ShdrChunk`.
- The lists of models (tag 0x6152534C) are `port_entry_list(entry)`.

### The game's memory

What the game does depends on what its allocator says: a crowd that fills
the actors' pools gets blocks of the heap, then `malloc3`'s, then none.
`port/standins/game_heap.c` keeps the PlayStation's books: its allocator
and its `malloc3`, on the sizes blocks have there and with its addresses.
An allocation gives a block or NULL exactly when it does there; the block
is the host's. So C allocates with the macros of `include/4214.h`
(`ALLOC(type, kind)`, `ALLOC_ARRAY`, `ALLOC_POOL`...), which know both
sizes (`PSX_SIZEOF(type)` is what `SIZE_CHECK` says). All 45471
allocations and frees of us's attract loop in the emulator, replayed
through the books, gave the same addresses, 19 of them NULL.

The actors' pools have a block on the host for each of the PlayStation's:
the game goes on reading an actor that has gone, and finds the next one in
its block, as there. A block that isn't of the pools has 64 zero bytes
after it, for the few loops that read past an end.

### What was never set

A few fields and variables are read before anything has set them. The
PlayStation has what the memory's last user left; the port has a fixed
value, so that every host plays the same game:

| What | On the PlayStation | On the port |
| --- | --- | --- |
| a path's first choice (3F8F0's `func_80050E0C`: `unk3A`, `unk2E`) | the block's last actor's, mostly 0 while the mission loads | 0 while it loads, then its own values, set a few lines later |
| what hit an actor last, before anything has (1ADB4's `func_8002A5F4`: `unk8C`), read when it dies of something without an owner | the same: now and then the number of a player, and it bursts as if he had run it over | 0: nobody |
| a walker's angle as it first turns (1ADB4's `func_8002AF94`: `unk15C`) | the same; 0 for 86 of the 109 in us's demos | 0 |
| a player's odd half frame (48F14's `func_800588D4`: `unkB7`) | the same, any byte | 0 |
| the nearest wall's first distance (550BC's `func_80067914`: `best`) | its caller's `xline`, or that one's caller's `$s1` | `xline`, or 0: the last wall found stays |

The seed of a demo's cameras is another thing the port can't have the
same: the frames drawn in the menus so far, which is how fast the machine
was. All but the walls' go through `port_unset()`, the seed too, and
`--unset FILE` gives them other values.

`PORT_MSAN=ON` (clang, with `PORT_SDL=OFF`) builds with MemorySanitizer,
which finds such reads and goes on (`MSAN_OPTIONS=halt_on_error=0`). In
de's attract loop it reports these and a few that don't matter: the
health and the last hit of a wreck (kind 4, which ignores both messages
they send), parts of effects' pictures, an argument nobody uses.

### Busy waits

A loop that waits for something an interrupt changes never ends on the
port. `port_idle()` in it (an empty macro on the PlayStation) delivers a
sound transfer that is due, or else runs the next vertical blank. When the
port hangs, a debugger's backtrace shows the loop that lacks one. The
main loops call it only when less than a frame has passed, so the
port draws a frame every vertical blank where the PlayStation often took two or
three; the game's own clock (300 a second) takes care of the difference.

## What is missing

- **Handwritten assembly**: `port/standins/handwritten.c` has C for
  text0, A104, A7CC, 2FD30, 34A60, 48ED4, 548D8, 54EBC, 4214's
  `func_80013ECC` and 550BC's `func_800648BC`, bit for bit (tests below), as weak functions: C in
  `src/` would take over. Not there: five functions of text0 that nothing calls, and 670C4's handler for
  the CPU's exceptions (`func_800768C4`): the port's crashes are the
  host's.
- **Functions with only an `INCLUDE_ASM`**: `port/tools/missing.py`
  lists what the link lacks and makes each stop the program with its name
  and exit code 3. `build/port-<v>/gen/missing.txt` is the list: empty
  today.
- **`NON_MATCHING` C** is compiled in place of its asm. It has to behave
  as the original does, not only look like it.

## Tests

`make port-test`; all but the last need no disc (`-DPORT_GAME=OFF`).

- `gpu`, `spu`, `mdec`, `xa`: FutureTankSR's.
- `gte`: results worked out by hand from psx-spx's description, and the
  divider against the documented algorithm.
- `handwritten`: each function of `standins/handwritten.c` against the
  original's instructions, which a small R3000 interpreter
  (`port/tests/r3000.c`) runs from the player's executable, on random and
  edge inputs: results, memory and GTE registers. The interpreter and the
  C share the port's GTE, so this checks the code around it.

### The demos against the emulator

`make VERSION=<v> port-demos` (`port/tools/port_demos.py`) runs the attract
loop in PCSX-ReARMed and in the port, and compares every frame of the
four demos: the clock, the buttons, both random generators, where the
players are, their headings and health. The recordings hold the length of
each frame, so the two play the same frames. The port is given what the
emulator had in the memory never set and the cameras' seeds; with its own
values the demos part from the PlayStation's sooner or later. All
four are the same game to their last frame in all three versions.

`--game-log FILE` writes those lines for any run of the port.

## Not done yet

- eu and de beyond one walk through the menus; eu's French.
- Listening: the sound has only been seen not to be silent.
- `make port-check` against an emulator, digests, committed references.
- The window, controllers and sound through SDL are FutureTankSR's code
  and compile, but only headless runs have been tried.
- The OpenGL renderer, enhancements, saves of the whole state (rollback),
  WebAssembly.
- A build without the disc for CI: `exe_data.py` still has FutureTankSR's
  `--record` and `--snapshot`, but the tool that writes the snapshot isn't
  here.
