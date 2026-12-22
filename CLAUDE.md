# Future Cop: L.A.P.D. decompilation

A matching decompilation of Future Cop: L.A.P.D. (Electronic Arts,
PlayStation, 1998), aimed at a PC port, **MechaJudgeLA** (native and
WebAssembly). The port's own names (executable, window, web page,
docs/PORT.md once it exists) say MechaJudgeLA, introduced as a port of
Future Cop: L.A.P.D.; the game, its discs and the decompilation keep
Future Cop's name (and `fc.*` in the build).

This repository is a fork of TheGh0stShip's Future-Cop-L.A.P.D-PS1
(GitHub, `TheGh0stShip/Future-Cop-L.A.P.D-PS1`, git remote `upstream`).
Keep its credit in README.md and its MIT notice in NOTICES.md; anything
taken from upstream later gets the same.

The model is FutureTankSR (Steel Reign, `../FutureTankSR`), our other
PlayStation decompilation and port, and behind it DozerEncore (Blast
Corps, `../DozerEncore`) and Fuse64 (Bomberman 64, `../Fuse64`): same
goals, same rules, and their tools are the first place to look before
writing a new one. FutureTankSR's are PlayStation tools already (Psy-Q's
GCC, maspsx, splat for PSX, PCSX-ReARMed headless); the N64 ones need
adapting, not copying blind.

docs/ROADMAP.md has the phases and the end goals: all three releases
matching from one tree, every object typed, the port, and online
two-player matches with each player at full screen (no split screen).
Phase 4, decompilation, is done but for three near misses (their C is
beside their asm); the work now is the port and online matches (phases 6
and 7). docs/DECOMPILING.md is the method and has the compiler (Sony's GCC
2.7.2-970404, `-O2 -G8`, one setting for the whole game). Upstream's 522
matching functions (`src/game/<address>.c`, `config/us/matching_units.json`)
stay verified as their own lane; the game's 435 of them are in
`src/<object>.c` too, typed, and that is the C to work on.

## Versions

`VERSION` is `us` (SLUS-00739, the working version), `eu` (SLES-01449,
English and French) or `de` (SLES-01482, German). The three executables
are separate builds, each pair about 99.5% the same (docs/RESEARCH.md,
"The three releases"): de is a target of its own. Once there is a
whole-disc build, all three build from one tree; eu's and de's
differences are `#if`s in the same C (`VERSION_US`/`VERSION_EU`/
`VERSION_DE`), with us's names everywhere, as in FutureTankSR.

## Build

```
make VERSION=<v> disc-check   # the zip unpacked into disc/<v>/, sha1-checked against fc.<v>.sha1
make setup toolchain          # .venv (splat), the pinned PSX GCCs, maspsx, binutils
make VERSION=<v> extract      # the disc cut into assets/, the executable split into asm/
make VERSION=<v>              # executable and disc rebuilt, both sha1-checked
make VERSION=<v> check        # that, find-abs (0), the configs current
make VERSION=<v> assets       # the disc's files to read and change, built into the disc (docs/ASSETS.md)
make VERSION=<v> views        # models and the ground as .obj, pictures as .png
make assets-check movies-check  # every file of all three discs there and back; every movie decodes
make VERSION=<v> move-check   # a disc with moved and grown files, played (docs/LAYOUT.md)
make VERSION=<v> shift-check  # the shifted build played against the original (docs/LAYOUT.md)
make symbols                  # Psy-Q's names and objects, then objects, vermaps, configs (docs/LIBRARIES.md)
make selftest                 # what CI checks without a disc
make verify-matching          # upstream's 522 units against the retail bytes (us)
make units-check              # upstream's whole lane: inventory, units, data ranges, report, tests
```

The tree holds one version at a time (`.version`): `make extract` for
another version first, or `make clean`. Upstream's lane is us-only and
separate (`config/us/`, `build/upstream/`). The zips are in the top directory (ignored by git).

Drafts worth keeping (partial C, permuter bases, helper scripts) go in
`scratch/<topic>/` of the main checkout, by absolute path even from a
worktree: it is ignored by git and survives reboots. `/tmp` is a tmpfs
here, and worktrees are deleted once merged, so nothing that should
outlive the session belongs in either. Run emulator and build commands
under `nice -n 10`, headless.

## Rules

- **The sha1 is the arbiter.** `fc.<v>.sha1` is the original disc. Every
  change keeps the checks passing (for all three versions once they
  build).
- **Everything typed, every field a field.** Objects get their real
  struct types: no byte offsets (`M2C_FIELD`, `p + 0x40` casts), no
  `u8 *`/`void *` placeholders for objects, and no sizes or offsets
  written out where they aren't the point. Each struct is defined once.
  m2c's output is typed before it goes in `src/`. Upstream's C doesn't
  meet this yet: it is brought up to it when its objects are decompiled,
  and new C meets it from the start.
- **Nothing absolute.** No hardcoded addresses in C, not even in casts:
  `extern`s and linker symbols. Once the executable is split (phase 2),
  `make find-abs` must report 0 and the shift check must pass. Only the
  kernel's RAM below 0x80010000 and the hardware's registers are fixed,
  and those through named macros.
- **Don't guess names.** Only what the evidence shows gets a real name:
  Psy-Q's library functions from matching, strings, asset formats, the
  call graph. The evidence goes with each name. Everything else keeps its
  `func_`/`D_` address name (us's addresses in every version).
- **Configs are generated** once FutureTankSR's generators are ported
  (phase 2): change the generator, not its output.
- **Sony's and EA's code and data stay out.** No game data, no `.LIB`/
  `.OBJ`, no signature files in the repository.
- **Port-only changes are `#ifdef TARGET_PC`.** The port must stay
  deterministic (online matches depend on it), and the PlayStation build
  matching.
- **JavaScript is TypeScript only**, strict, as in FutureTankSR: the
  page's scripts, the node tools (`.mts`) and what the C calls in the page
  (a TypeScript `--js-library`). None inside the C (`EM_JS`,
  `EM_ASYNC_JS`, `EM_ASM`, `emscripten_run_script`) or in the `.html`, no
  `any` or `@ts-ignore`, and no `.js`/`.mjs`/`.cjs` committed: the build
  makes them.
- **For now, work goes directly on `main`** (GitHub,
  `Doridian/MechaJudgeLA`), as in FutureTankSR while the project is
  young. Agents work in worktree branches, merged into `main` once their
  checks pass.
- **Decompiling: one object per agent**, in `src/<object>.c` and its own
  `include/<object>.h`; shared structs in `include/game/`, each defined
  once. FutureTankSR's docs/DECOMPILING.md, "The loop", is the method.

## Pointers

- docs/ROADMAP.md: the phases, the goals, online matches.
- docs/RESEARCH.md: upstream's evidence log (prior art, the compiler
  lanes, the matching passes), and the three releases compared.
- docs/OFFLINE_DECOMP.md: upstream's offline candidate-search worker.
- docs/LAYOUT.md: the discs, the executables' layout, postsplit, the
  objects, the versions, the shift check and what depends on code
  addresses.
- docs/ASSETS.md: the disc's files, their formats, and the tools that
  make them readable and back.
- docs/LIBRARIES.md: Psy-Q's objects, how they are found, the release.
- docs/PORT.md: the PC port: building it, the rules for C that is also the
  port's, what is missing.
- docs/NETPLAY.md: online matches: the rules, what keeps two machines the
  same, the checks.
- `../FutureTankSR`: CLAUDE.md, docs/LAYOUT.md (disc and executable
  rebuild, objects, the shift check), docs/LIBRARIES.md,
  docs/DECOMPILING.md, docs/PORT.md, docs/NETPLAY.md, and their tools.
