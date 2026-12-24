# Future Cop: L.A.P.D.

A matching decompilation of Electronic Arts' *Future Cop: L.A.P.D.*
(PlayStation, 1998), aimed at a PC port, **MechaJudgeLA**, native and
WebAssembly, with online two-player matches where each player has their
own full screen. You need your own disc images. None of the game's code
or data is in this repository.

Play it in the browser: <https://doridian.github.io/MechaJudgeLA/>. The
[releases](https://github.com/Doridian/MechaJudgeLA/releases) have packages
for Linux (x86-64 and arm64), Windows and macOS. Each takes any of the three
releases' discs: American, European or German (docs/PORT.md). It is played
with the keyboard and the mouse as a PC game is (the game's "Controller
Options" shows the keys), or with controllers, and with
every enhancement (the display's resolution, a wide picture, nothing left
out for want of memory, loads without the drive's time); `--original`, or "The
original" in the page's Settings, is the game as it was.

This is a fork of TheGh0stShip's
[Future-Cop-L.A.P.D-PS1](https://github.com/TheGh0stShip/Future-Cop-L.A.P.D-PS1)
(see [Credits](#credits)). It inherits that project's US scaffold: the
executable verified and split with splat, the compiler pinned, and 522
functions (51,512 bytes) matched byte for byte, one function per file.
This fork widens the goal to all three releases from one source tree,
every object fully typed, and the port. All three executables and discs
rebuild byte for byte from their pieces, and the game's code is decompiled,
all but EA's handwritten assembly (docs/DECOMPILING.md); docs/ROADMAP.md has
the plan.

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

All three discs rebuild byte for byte from their pieces (docs/LAYOUT.md).
You need Python 3, `unzip`, `curl`, `git`, a C compiler and
`mips-linux-gnu` binutils.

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
make VERSION=<v> port port-test  # the PC port and its tests (docs/PORT.md); web: the page
make selftest                 # what CI checks without a disc
make verify-matching          # upstream's 522 units against the retail bytes (us)
make units-check              # upstream's whole lane: inventory, units, data ranges, report, tests
```

## Layout

| path | what |
| --- | --- |
| `fc.<v>.sha1` | each disc's cue sheet and track sha1 |
| `config/us/` | splat config, symbols, the matching units' manifest, boundary overrides, data ranges |
| `src/<object>.c`, `include/<object>.h` | the game's C, typed, one file for each of the original's objects; all three versions' and the port's |
| `include/game/` | shared types |
| `port/` | the port: what replaces Psy-Q's libraries and the PlayStation, the page, its tests (docs/PORT.md) |
| `src/game/<address>.c` | upstream's matching C, one function per file, kept verified as its own lane |
| `tools/` | disc extraction, executable checks, function inventory, matching verifier, compiler sweeps, report |
| `analysis/` | upstream's static analysis (functions, edges, indirect jumps) |
| `fc.<v>.yaml`, `symbol_addrs.<v>.txt` | splat's config (generated by `tools/layout.py`) and the symbols (Psy-Q's names below the marker, generated) |
| `objects.<v>.txt`, `lib_objects.<v>.txt` | the executable's objects and the libraries' (generated: `tools/objects.py`, `tools/gen_symbols.py`) |
| `vermap.<v>.txt` | us's names at eu's and de's addresses (generated: `tools/vermap.py`) |
| `tools/inputs/` | the shift check's pad scripts |
| `docs/` | ROADMAP, PORT (building and using the port), NETPLAY (online matches), DECOMPILING, LAYOUT (discs, executables, objects, shift check), ASSETS, LIBRARIES, RESEARCH (evidence log), OFFLINE_DECOMP (upstream's candidate-search worker) |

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
