# Future Cop: L.A.P.D.

A matching decompilation of Electronic Arts' *Future Cop: L.A.P.D.*
(PlayStation, 1998), aimed at a PC port, **MechaJudgeLA**, native and
WebAssembly, with online two-player matches where each player has their
own full screen. You need your own disc images. None of the game's code
or data is in this repository.

This is a fork of TheGh0stShip's
[Future-Cop-L.A.P.D-PS1](https://github.com/TheGh0stShip/Future-Cop-L.A.P.D-PS1)
(see [Credits](#credits)). It inherits that project's US scaffold: the
executable verified and split with splat, the compiler pinned, and 522
functions (51,512 bytes) matched byte for byte, one function per file.
This fork widens the goal to all three releases from one source tree,
every object fully typed, and the port. Nothing new is decompiled yet:
docs/ROADMAP.md has the plan, and the build is reorganized first.

## Discs

Redump's images, as their zips, in this directory:

| version | zip | serial | executable | executable sha1 |
| --- | --- | --- | --- | --- |
| `us` | `Future Cop - L.A.P.D. (USA).zip` | SLUS-00739 | `SLUS_007.39` | `979ccf0ae0027a569a35a08f38e5d58a00d8db9b` |
| `eu` | `Future Cop - L.A.P.D. (Europe) (En,Fr).zip` | SLES-01449 | `SLES_014.49` | `14be79f6592995dbc833f6b97fb4706ecf56fd6e` |
| `de` | `Future Cop - L.A.P.D. (Germany).zip` | SLES-01482 | `SLES_014.82` | `a778ced41f77a3424227164f63dcc804b9fce3cf` |

Each is one Mode 2 data track; `fc.<v>.sha1` has the cue sheet's and the
track's sha1. `make VERSION=<v> disc-check` unpacks a zip into `disc/<v>/`
and checks it (or put the cue sheet and track there yourself). `us` is the
working version.

The three executables are separate builds of the same code: each pair is
about 99.5% the same instructions (immediates masked), and the
differences are scattered small edits rather than whole modules
(docs/RESEARCH.md, "The three releases"). `eu` carries English and French
(`CW`/`PA` and `CWF`/`PAF` missions, `MOVIES` and `MOVIESF`, a language
menu, `CW/ALANG.LSC`); `de` is German only.

## Build

The inherited pipeline is us-only for now (docs/ROADMAP.md, phase 1). You
need Python 3, `xorriso`, `unzip`, `curl` and `git`.

```
make VERSION=us disc-check   # zip unpacked into disc/us/, sha1-checked (also eu, de)
make setup                   # .venv with splat; SLUS_007.39 extracted
make toolchain               # pinned PSX GCCs, maspsx, binutils into .toolchain/
make split                   # executable verified, split by splat into asm/
make verify-matching         # every unit in config/us/matching_units.json against the retail bytes
make report                  # objdiff v2 progress report, build/report.json
make check                   # all of the above, and the unit tests
```

## Layout

| path | what |
| --- | --- |
| `fc.<v>.sha1` | each disc's cue sheet and track sha1 |
| `config/us/` | splat config, symbols, the matching units' manifest, boundary overrides, data ranges |
| `src/game/<address>.c` | upstream's matching C, one function per file (to be regrouped into objects and typed) |
| `include/game/` | shared types |
| `tools/` | disc extraction, executable checks, function inventory, matching verifier, compiler sweeps, report |
| `analysis/` | upstream's static analysis (functions, edges, indirect jumps) |
| `docs/` | ROADMAP, RESEARCH (evidence log), OFFLINE_DECOMP (upstream's candidate-search worker) |

## Credits

- **TheGh0stShip**'s
  [Future-Cop-L.A.P.D-PS1](https://github.com/TheGh0stShip/Future-Cop-L.A.P.D-PS1),
  the repository this one started as a fork of: the disc and executable
  checks, the splat config, the function inventory and boundary audit,
  the pinned toolchain and the compiler findings (including the Cygnus
  GCC 2.7.2-970404 lane), the matching-unit verifier, the report, the
  offline worker, the research log, and the first 522 matching functions.
  Its code is under the MIT license, kept in NOTICES.md.
- The structure, rules and port follow the author's FutureTankSR (Steel
  Reign, PlayStation), DozerEncore (Blast Corps) and Fuse64
  (Bomberman 64).
- splat, maspsx, and decompals' builds of Psy-Q's GCC.
- Prior art listed in docs/RESEARCH.md: the European static
  recompilation (alexbeavs-ps1-ports/future-cop-lapd-recomp) and
  Ghoster738's Future-Cop-MIT engine and asset readers.

Future Cop: L.A.P.D. is a trademark of Electronic Arts. This project
isn't affiliated with or endorsed by Electronic Arts.
