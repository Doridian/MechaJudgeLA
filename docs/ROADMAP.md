# Roadmap

The end state is the one FutureTankSR (Steel Reign, `../FutureTankSR`),
DozerEncore (Blast Corps) and Fuse64 (Bomberman 64) aim at:

- **all three discs** (us, eu, de) rebuild byte for byte from one source
  tree, the releases' differences as `#if`s in the same C;
- all of the game's code is C, with no `INCLUDE_ASM` left: EA's code and
  Psy-Q's libraries (or, for the libraries, the port's own replacements);
- **every object has its real type, every field a field**: no byte
  offsets, no `p + 0x40` casts, no `u8 *`/`void *` standing in for an
  object, each struct defined once;
- the disc's assets are editable files that rebuild to the same bytes;
- the same C builds **MechaJudgeLA**, a PC port: native (Linux, Windows,
  macOS) and in the browser (WebAssembly), playing the whole game from the
  player's own disc, with enhancements: higher frame rates, widescreen,
  higher resolution, and the PlayStation's rendering artefacts optional;
- **online two-player matches without split screen**: Crime War
  (cooperative) and Precinct Assault (versus) between two machines, each
  player seeing their own full-screen view.

A matching decompilation is the route there, not the goal: the sha1 checks
are what tell us each C function is right. The port then needs C that
doesn't depend on addresses, data with real types, and a platform layer in
place of Psy-Q's libraries and the PlayStation's hardware (GPU, GTE, SPU,
MDEC, CD-ROM).

Versions: **us** (`SLUS-00739`) is the working version; **eu**
(`SLES-01449`, English and French) and **de** (`SLES-01482`, German)
build from the same C with `#if VERSION_EU`/`VERSION_DE`, with us's names
everywhere (`vermap.<v>.txt` maps them). The three executables are about
99.5% the same instructions pairwise and differ in small scattered edits
(docs/RESEARCH.md, "The three releases"), so de is a target of its own,
not a copy of eu.

## Inherited from upstream

TheGh0stShip's Future-Cop-L.A.P.D-PS1 (README, "Credits") brought, for
us only:

- the disc's data track to an ISO view and its files; `SLUS_007.39`
  verified (`tools/verify_exe.py`);
- splat 0.37.1 over the whole executable (`config/us/splat.yaml`), a
  function inventory and boundary audit (1,855 functions, 555,552 bytes),
  the non-code ranges;
- the toolchain pinned (`tools/bootstrap_toolchain.sh`: GCC 2.7.2 PSX,
  Cygnus 2.7.2-970404, 2.8.0, 2.8.1, maspsx, binutils), and compiler
  sweeps per unit;
- 522 functions (51,512 bytes) of matching C, one function per file
  (`src/game/<address>.c`), each verified against the retail bytes
  (`config/us/matching_units.json`, `make verify-matching`);
- an objdiff progress report and the offline candidate-search worker.

What this fork changes: the build becomes a rebuild of the whole disc
(not unit checks against it), cut into the original's objects, for all
three versions; and the C follows the rules below. Upstream's units stay
verified throughout, and are moved into their objects and typed in
phase 4.

## Phase 0: scaffolding

- [x] Fork, credits, licence (NOTICES.md), CLAUDE.md, this roadmap.
- [x] `fc.<v>.sha1` for each disc; `make VERSION=<v> disc-check` unpacks
      Redump's zips from the top directory and checks them.
- [x] The three executables compared (docs/RESEARCH.md).
- [x] Submodules as in FutureTankSR (asm-differ, m2c, decomp-permuter,
      at its commits), `make setup` with one venv; the toolchain bootstrap
      kept (it pins maspsx and the five GCCs).
- [x] A disc-free CI job (`.github/workflows/ci.yml`): the tools install,
      the toolchain compiles, the Python parses, the disc-free tests pass.

## Phase 1: stage 1, the disc as named pieces, matching

`make VERSION=<v> extract && make VERSION=<v>` builds each disc from its
pieces, the track sha1-checked:

- [x] every file of the data track as a file, the movies' and any XA
      audio's Form 2 sectors as raw sectors, the rest (system area,
      descriptors, directories) raw, with a `layout.yaml`;
- [x] sync, headers, EDC and ECC recomputed for every sector; mastering
      errors kept as they are (none on these discs: no fixups);
- [x] `build/<v>/fc.<v>.cue`: a playable image, for us, eu and de.

FutureTankSR's `tools/disc.py` and `tools/cdsector.py` are the starting
point; upstream's `tools/extract_mode2.py` is replaced. docs/LAYOUT.md,
"The disc".

## Phase 2: stage 2, the executable split and reassembled

- [x] `fc.<v>.yaml` generated from the PS-X EXE (FutureTankSR's
      `tools/layout.py`), not hand-edited; sections from the code itself
      (Future Cop's order differs from Steel Reign's: docs/LAYOUT.md).
- [x] Everything symbolic: no address in the image left absolute
      (`tools/postsplit.py`, `make find-abs` reports 0 for all three).
- [x] The executable rebuilt from the asm, sha1-checked, for every
      version.
- [x] `make SHIFT=1` and **the shift check**: the original and the shifted
      build played headless in an emulator (PCSX-ReARMed, as FutureTankSR)
      with a pad script, every frame's picture and sound and the RAM at
      checkpoints the same: the menus and a Crime War mission, in all
      three versions. Each check ends where the game reads a stale byte
      of a code pointer (docs/LAYOUT.md, "What depends on code
      addresses"), 5277 frames into us's run.
- [x] The game's own demo recordings as a test bed (no TAS exists): the
      attract loop, a Crime War mission and a Precinct Assault match with
      one player and with two, passes in full in us (docs/LAYOUT.md, "Test
      beds").
- [ ] A Precinct Assault script with two pads played by hand, and runs
      past the stale code-pointer reads in eu and de (once those objects
      are typed, phase 4).
- [x] **Object boundaries** (`tools/objects.py`, `objects.<v>.txt`): from
      the evidence (rodata order, jump-table alignment, statics, the call
      graph), eu and de mapped from us by function; the build cut into
      them, all three matching (docs/LAYOUT.md, "Objects").

## Phase 3: the compiler and the libraries

- [x] Candidate compilers (upstream's research: GCC 2.7.2 PSX `-O2` and
      the Cygnus 2.7.2-970404 lane, chosen per unit).
- [x] **One compiler setting for the game**: Sony's GCC 2.7.2-970404
      (`gcc-2.7.2-cdk`) `-O2 -G8`, ASPSX 2.56, matching 371 of upstream's
      435 game units with no per-unit flags (docs/DECOMPILING.md, "The
      compiler"); each object confirms it as it is decompiled.
- [x] **The libraries**: Psy-Q 4.1 with newer libpad, libcd and
      libpress objects, matched with lab313ru's signatures and named
      (`make symbols`: `lib_objects.<v>.txt`, 300 names below a marker in
      `symbol_addrs.<v>.txt`; docs/LIBRARIES.md). Four ranges no
      signature explains.
- [x] `vermap.eu.txt`, `vermap.de.txt`: us's names at eu's and de's
      addresses (docs/LAYOUT.md, "Versions").

## Phase 4: decompilation

Matching C for all of EA's code, leaves first, one object at a time, in
`src/<object>.c` with its own `include/<object>.h`:

- [x] `INCLUDE_ASM` for what isn't C yet; `make progress` counts C
      against asm, per version.
- [x] m2c, `tools/fdiff.py`, the permuter, maspsx in the loop
      (docs/DECOMPILING.md).
- [x] The first object: `34DB0` (10 functions), matching in us, eu and
      de; the object model's base in `include/game/object.h`.
- [x] **Upstream's 522 functions moved into their objects** and typed
      to the rules below, matching in us, eu and de: 435 are the game's
      and all C in `src/<object>.c`, 87 the libraries', which stay asm
      (`tools/progress.py --units` counts them).  Upstream's own lane is
      kept as it is.
- [x] **The data as C**: each object's `.data`, `.rodata`, `.sdata` and
      bss defined by its C, typed (`data_split.txt`), and the game's
      commons declared by the object that owns them, but for four whose
      owner nothing shows (docs/DECOMPILING.md, "Data").
- [x] eu and de from the same C, their differences `#if VERSION_EU` /
      `#if VERSION_DE`: both match.
- [x] NON_MATCHING drafts beside their asm, `make nonmatching-check`.
- [x] The rest of the game's objects: 40 have their C, 36 of them with no
      asm left; 8 are handwritten asm and stay so, as do 9 handwritten
      functions of 4214, 14FA8, 550BC and 670C4 (docs/DECOMPILING.md,
      "What stays asm").
- [x] The last three near misses: 550BC's `func_80066C9C` and 5F2F0's
      `func_8006EB80` and `func_80071FA4`.  No asm of the game is left but
      the handwritten.

Rules for the C, from the start, so it ports cleanly (CLAUDE.md):

- **Everything typed, every field a field.** No `M2C_FIELD`, no
  `*(s32 *)(p + 0x1C)`, no `u8 *` or `void *` standing in for an object,
  no sizes or offsets written out where they aren't the point. Each
  struct defined once (`tools/structs.py --check`). m2c's output is typed
  before it goes in `src/`.
- No hardcoded addresses, not even in casts: `extern`s and linker
  symbols. The hardware's registers (`0x1F80xxxx`) and the scratchpad go
  through named macros the port defines differently.
- Names from evidence only: strings, Psy-Q's documented APIs, the call
  graph, asset formats. Everything else keeps `func_`/`D_` address names
  (us's addresses in every version).
- Port-only changes are `#ifdef TARGET_PC`.

## Phase 5: assets

docs/ASSETS.md has the inventory and the formats. Ghoster738's
Future-Cop-MIT readers (docs/RESEARCH.md) are prior art for the formats.

- [x] **The disc's directories generated**, so files can grow and move;
      `make move-check` shows that the game finds them.
- [x] **Missions** (`.MIS`, chunked IFF: `CTRL`, `SHOC`, `SWVR`, `VAGM`,
      `VAGB`, ...) and their loading screens (`.LSC`): typed records with a
      byte-exact rebuild; what isn't understood stays hex. Models, maps and
      textures in a viewable form (`make views`).
- [x] **Movies** (`.WVE`, `EA_LOGO.FSV`): decoded for checking, kept as
      they are on the disc. eu's French copies, de's German ones.
- [x] **Sound**: VAG banks as ADPCM samples (WAV), eu's `XLATBANK`.
- [x] Demo recordings (`.DEM`) readable, and played on the emulator's pads
      with the attract loop's results (`make demo-check`).
- [x] The executable's texts, per language: they stay typed C and can be
      changed (docs/ASSETS.md, "The executable's texts").
- [x] The rest of the executable's data typed in C (phase 4).

## Phase 6: the PC port, MechaJudgeLA

`port/` is a second build over the same `src/`, selected with
`TARGET_PC`, while the PlayStation build stays matching. The architecture
is FutureTankSR's (its docs/PORT.md), and whatever of its `port/` is
game-agnostic is copied with attribution in NOTICES.md. docs/PORT.md has
how it is built, the rules for `src/`, and how far it runs:

- [x] One CMake build: the game's C compiled by the host's compiler,
      64-bit, under ASan and UBSan; no 2 MB RAM array.
- [x] Psy-Q's libraries replaced by a platform layer with their APIs:
      libgpu/libgs to a software renderer (the exact reference) and an
      OpenGL 3.3 / WebGL 2 renderer; libgte bit-exact; libspu/libsnd;
      MDEC and the movies; libcd from the player's disc image; libpad and
      memory cards; VSync and the root counters on the host clock.
- [x] Every version runs: us, eu (50 Hz, both languages), de (50 Hz).
- [x] Frame for frame the emulator's (`make port-check`: the menus, the missions,
      games of two, won and lost, the memory card), deterministic
      from the start (committed references, digests).
- [x] Widescreen, optional: missions with one player, the HUD to the edges.
- [ ] Enhancements, each optional: higher resolution, higher frame rates
      by interpolation (docs/PORT.md, "Pictures between the frames"), the
      PlayStation's artefacts (wobble, affine textures, dithering) off. All
      written and checked but for one thing: the interpolation's pace on a
      real display above 60 Hz with a GPU.
- [x] **The PlayStation's memory limits lifted** (`--more-memory`), as one of the
      enhancements: the game's heap, its pools and its drawing buffers as
      large as the PC allows, so that nothing is left out or cut short for
      want of memory. This changes the game itself (a full heap decides
      what a crowded match can make), so it is an enhancement that
      needn't match the original. Exact mode keeps the PlayStation's
      limits, and is what port-check and the demo recordings always use;
      in an online match they are lifted if both players have it so.
- [x] **Loads without the drive's time** (`--fast-loads`), the other
      enhancement that changes the game's frames (docs/PORT.md, "Fast
      loads"); in an online match the host's setting is both players'.
- [x] **Every enhancement on by default**, `--original` for the game as it was.
- [x] **The keyboard and the mouse as a PC game has them** (docs/PORT.md,
      "The keyboard and the mouse"), with keys that can be changed; the
      game's "Controller Options" shows them. `--controls pad` has the
      keyboard as the PlayStation's controller.

## Phase 7: WebAssembly and packages

- [x] The port in the browser (Emscripten), the player's disc kept in
      the browser's storage: `make web` (docs/PORT.md, "In the browser").
- [x] The page in Firefox's and Safari's engines, and on small touched
      screens, as far as headless browsers on Linux show it (`make
      web-test`; docs/PORT.md, "Firefox and Safari" and "On a phone").
- [ ] The page tried by a person on a real iPhone, iPad, Android phone and
      Mac.
- [x] The page published on GitHub Pages at every push to `main`
      (docs/PORT.md, "Publishing").
- [x] Packages built by CI: AppImage (x86-64, arm64), Windows `.exe`,
      macOS app, the page's zip; none carries the disc's data. A tag `v*`
      makes a release of them (docs/PORT.md, "Packages"); v0.1.0 was the
      first.
- [ ] The macOS and arm64 packages played on a real machine.

# Online matches

The end goal for two players: Crime War and Precinct Assault between two
machines, natively and in the browser, **without split screen**. Each
player runs the whole game and sees their own view at full screen;
only the controllers' buttons cross the network. The design is Fuse64's
and FutureTankSR's (their docs/NETPLAY.md): inputs exchanged frame by
frame, delay-based lockstep with the peers' digests compared, rollback,
WebRTC over libdatachannel natively and the browser's own on the page,
a matchbox-compatible signaling server.

What is particular to this game:

- [x] **The two views as two full screens** (`--view 1|2`): each machine
      shows its own player's view, at the full screen's size and aspect
      (widescreen too), with that player's HUD, sound and motors. The
      simulation stays the same on both machines: only what is shown and
      heard differs, so the digests still agree (`make port-view-check`).
      The split screen remains (`--view split`, the default).
- [x] The game's simulation deterministic across hosts given the same
      pads (`make port-determinism-check`; docs/NETPLAY.md).
- [x] Lockstep between two programs on one machine, over a link with
      latency, jitter and loss (`make port-net-check`).
- [x] The same over WebRTC, natively and in the page, with a code to join
      by, tested on one machine (`make port-net-check`, `make web-test`).
- [x] Both modes' menus and the match around them: the host chooses, the
      guest watches; pause, quit, playing again, an unplugged controller, a
      player gone (docs/NETPLAY.md, "The rules").
- [ ] Played by two people on two machines over the internet, through
      netplay.doridian.net.

## Out of scope, for now

- The Windows and Mac releases of the game.
- A lobby and spectators.
