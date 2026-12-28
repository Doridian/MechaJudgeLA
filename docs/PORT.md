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

All three versions play from the legal screen through the menus into
every mission, Crime War's and Precinct Assault's, with one player and
two, and on through winning, losing and the attract loop ("The
missions" and "The demos against the emulator", below).

The menus, 75 seconds of every mission the menus lead to, `lax2` after
`lax1`, games of two, games won and lost, the memory card and the attract
loop's four demos are the original's, frame for frame, in the drawing, the
picture, what the SPU is told and the game's variables: `make port-check`,
`port-ram-check` and the `port-check-*` targets, below.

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
and checks the disc's. The OpenGL renderer needs libepoxy (`PORT_GL=OFF`
leaves it out).

Online matches need libdatachannel. CMake takes the system's if it finds it
(`PORT_FLAGS="-DCMAKE_PREFIX_PATH=..."`), `-DPORT_NETPLAY=FETCH` downloads and
builds it (git, a C++ compiler, OpenSSL's headers), and without either
`--netplay` says there is none; `port-net-check` and `web-test` then leave
the checks over WebRTC out and say so. The page needs nothing.

`--help` lists the program's options. For tests: `--headless`, `--frames
N`, `--hash` (each frame's picture as a hash), `--shots DIR`, `--wav
FILE`, `--input FILE`, `--card1`/`--card2 FILE|none|blank`. A headless run
reads no settings and touches none of the user's files; a run in a window
does, so a script that opens one gives it a `HOME` of its own
(`port/tools/window_check.py`).

No option but `--more-memory` and `--fast-loads` changes the game: the
hashes are the same with any of the others.

### The enhancements

All are on by default: `--enhanced` (`--scale 0 --aspect window --msaa 4
--perspective --no-wobble --bilinear --no-dither --interpolate --more-memory
--fast-loads`). `--original` (or `original` in the settings) turns them all
off, the game as it was. An option after either changes that one alone
(`--original --scale 2`), and the command line comes after the settings: what
those have named stays as it is, the rest is the default. Where OpenGL 3.3 is
missing or the processor draws it (Mesa's llvmpipe and the like), the default
is the software renderer's picture, with a line in the log; so is a chosen
`--renderer gl` in a window without any, and headless that ends the run. If a
graphics card can't keep up with the picture, it is made lighter a step at a
time, as on the page ("Too slow", below; not in a match), unless its
`--scale`, `--aspect` or `--msaa` was chosen (or `--enhanced`, `--original`).

`--more-memory` lifts the PlayStation's memory limits
(`port_more_memory`, port.h, set once before the game starts). A full heap
decides what the game makes, so this is the one that may differ from the
original; it must stay deterministic. What it
lifts is in "Without the PlayStation's limits", below. The attract loop's
demos were recorded with the limits, so without them they may play another game.

A test or a recording (`--headless`, `--hash`, `--input`, `--record-input`,
`--wav`, `--gpulog`; main.c's `is_test` has them all) is the original, and
exact whatever the settings or `--enhanced` say; only `--more-memory` and
`--fast-loads` themselves, on the command line, change that. The log's
`memory:` and `loads:` lines say which it is.

### Fast loads

`--fast-loads` (`port_fast_loads`, port.h) leaves out what the PlayStation's
drive took. Nearly all of a load is that: the data goes at 150 sectors a
second, and one piece of it is unpacked in each vertical blank, while a bar
grows on a screen that says only LOADING IN PROGRESS. (A seek takes no time on
the port in either mode.)

| (us; the frames are the same on any machine) | the drive's pace | `--fast-loads` |
| --- | --- | --- |
| to the menus | 129 frames, 2.2 s | 0 frames; 1 ms, in the page 4 |
| a mission's start, its restart, the next one | 331 to 407 frames, 5.5 to 6.8 s | 0 frames; 4 ms, in the page some 40 |
| before each movie | 41 frames, 0.7 s | none |
| the legal text | 300 frames, 5 s | the same, or until START or the cross |

- **What waits** for the disc calls `port_idle_disc()` in place of
  `port_idle()`: `port_cdrom_now()` (libcd.c) gives it the drive's next sector
  at once, its callbacks as always. What is played keeps its pace: a movie, its
  sound, music and speech, and what a mission reads while it is played.
- **A mission's load** is 14FA8's `load_at_once()`: the same steps in the same
  order without the frames between, and without the loading screen, which
  would be there for a picture or two. What was shown stays until the
  mission's first frame. Sounds still wait for their way to the SPU, which
  gives their memory back.
- **A button held** through a load (the cross that chose the mission) counts
  once it has been let go (EB18's `port_load_held()`): else the mission would
  begin with a shot, or the pause menu.
- **The memory cards** keep their pace, but for the look at a new card's
  directory. The menu asks once a frame of its own whether a save is under
  way, and one that is over before it has seen it begin is one it waits for
  without end.
- It is deterministic: no clock of the host's decides anything. But a load
  is over in other frames than without it, so a recorded input fits one of the
  two, and a match needs both players the same (docs/NETPLAY.md).

`--load-stats` prints each load's frames and milliseconds.

### The disc

The zip, the `.cue` or the `.bin`, as an argument. Without one, the disc
played last; without that, the system's file dialog asks (zenity or
kdialog on Linux), or a window takes the file dropped on it. A zip is
unpacked once, into the cache directory. The `.bin`'s sha1 must be the
original's (`fc.<v>.sha1`); a disc found right isn't read whole again
while its size and time stay. A refusal says why: another version's disc,
another game's, an `.iso`, a damaged or changed one. `--any-disc` plays a
changed one. Headless, only a zip or `--check-disc` is checked.

### Files

| | Linux | Windows | macOS |
| --- | --- | --- | --- |
| `card1.mcd`, `disc.txt`, `disc.<v>.txt` (the disc played last, of any version and of each) | `$XDG_DATA_HOME` or `~/.local/share`, `mechajudgela/` | `%APPDATA%\MechaJudgeLA` | `~/Library/Application Support/MechaJudgeLA` |
| `settings.txt` | `$XDG_CONFIG_HOME` or `~/.config`, `mechajudgela/` | the same | the same |
| a zip's disc unpacked, `disc-checked.txt` | `$XDG_CACHE_HOME` or `~/.cache`, `mechajudgela/` | `%LOCALAPPDATA%\MechaJudgeLA` | `~/Library/Caches/MechaJudgeLA` |

`settings.txt` has the command line's options, one a line without their
dashes (`scale 4`); the command line comes after it. The first run in a
window writes one that is all comments. The three versions share all of it,
the card too, as one memory card did.

### Controls

The keyboard and the mouse are a PC game's, not a controller's buttons:

| | Action (`--key`) | On |
| --- | --- | --- |
| turn, and tilt the view | | the mouse |
| forward, backward | `FORWARD`, `BACKWARD` | W, S; up, down |
| a step left, right | `STRAFE_LEFT`, `STRAFE_RIGHT` | A, D |
| turn, at the game's own rate | `TURN_LEFT`, `TURN_RIGHT` | left, right |
| gun, heavy, special weapon | `GUN`, `HEAVY`, `SPECIAL` | left button or 1; right button or 2; middle button or 3 |
| use what the player is at (a recharge station, a control) | `ACTION` | E |
| jump; the hovercraft's brake | `JUMP` | Space |
| crouch | `CROUCH` | C, left Ctrl (not in the browser: Ctrl+W closes the page) |
| walk slowly | `WALK` | left Shift |
| next target, and hold on to it | `TARGET` | Q, Tab, the wheel |
| walker or hovercraft | `TRANSFORM` | F |
| the next camera; the map | `CAMERA`, `MAP` | V; M |
| the menu | `PAUSE` | Esc, P |

In the menus the mouse points and clicks (a volume's left and right half are
less and more), the arrows, WASD and the wheel move, Enter chooses, Esc goes
back; names and passwords are typed. The mouse is the game's while a mission
is played, and the desktop's in menus; losing the window's focus pauses the
game (not an online match), and a click takes the mouse again.

`--key ACTION=KEY` changes a key, again for the same action adds one (up to
four), `none` takes them away; the key is taken from the action that had it by
default: `--key JUMP=E`, `--key "GUN=Mouse 4"` (`Mouse Left`, `Mouse Right`,
`Mouse Middle`, `Mouse 4`, `Mouse 5`, `Wheel Up`, `Wheel Down`). Keys go by
their place, named as on a US keyboard; `--list-keys` says
what is on what with this keyboard's own names. `--mouse-speed` is in per
cent, `--invert-mouse` turns up and down round. All of it can be in
`settings.txt`, and is in the page's Settings. How the game takes it: "The
keyboard and the mouse", below.

`--controls pad` has the keyboard as a PlayStation controller, as it was
before; so has whoever gave a pad's button a key and didn't ask for
`--controls keys`:

| Button | Key (`--controls pad`) | Controller |
| --- | --- | --- |
| the arrows | the arrows | the d-pad; the sticks are a DualShock's |
| cross, circle, square, triangle | X or Space, C, Z, S | A, B, X, Y |
| L1, R1, L2, R2 | Q, W, A, D | the shoulders, the triggers |
| start, select | Return, right Shift or Backspace | start, back |

`--key BUTTON=KEY` changes them. The keyboard and the mouse are player 1's
(`--keyboard 2`: player 2's), the first controller player 1's too, the second
player 2's. Of a keyboard and a controller of the same player the one used
last counts. The motors shake the controller (`--no-rumble`). F11 or Alt+Enter: fullscreen.

### Pace

The game makes 59.94 frames a second in us, 50 in eu and de, on any
display (`port/host/pace.c`). A display within 1% of that is the clock
itself, so that no picture is shown twice; on any other a timer is, and
pictures the display or the machine is too slow for are left out, never
frames of the game. A frame that took too long (the game loading) is caught
up the same way. The sound follows by at most half a percent
(`port/host/drift.c`), about 40 ms behind. `--pace-stats` says what
happened.

### Pictures between the frames

`--interpolate` shows pictures between the game's frames, as many as the
display does (`--fps N`: at most N a second, the frames counted), after
FutureTankSR's. In play the port's game draws a new picture in every
vertical blank, in all three versions (the PlayStation took two or three
for one), so there is nothing to gain at the game's own rate: us needs a
display above 60 Hz, eu and de one above 50. The attract loop's demos are
the exception: they keep the pace they were recorded at, a picture every two
or three vertical blanks and up to seven, so the pictures between are spread
over all of these, on a display of the game's own rate too
(`port_interp_span()`). It needs `gl` and chooses it.

The game has a frame drawn while the one before is shown (it projects a
third meanwhile). The pictures between are made of the two in the wait for
the next vertical blank, so they need no frame from the future. The game,
its variables, its picture, the sound and an online match know nothing of
them, and its own frames are drawn as without.

- **How one is drawn.** The OpenGL renderer keeps the drawn frame's
  primitives (`gpu_gl.h`'s tape) and draws them again into a picture of its
  own, each corner where it is at that time (`port/host/interp.c`). It
  begins with the picture shown: the game leaves out what is off the screen,
  and at an edge the camera turns from there would be a hole.
- **Which corner is which.** Every vertex the game projects goes through
  `port/standins/handwritten.c`, which tells `port_interp_points()` of each
  call; `port_object(o)` in `src/` (common.h; nothing on the PlayStation)
  says what is drawn. A call is found again in the last frame by that name,
  its vertices' array and its number, and its vertices move in a straight
  line in the camera's space. A block of the heap or a pool that was given
  out again since is another thing (`port_interp_born`).
- **What has no pair stood still** in the world, and moves with the camera
  alone: the ground, what is new, what goes further in one frame than it
  did in the last (a gun's streak on its next target), what turned by more
  than 60 degrees.
- **2D stays where it is**, at its next place: whatever is made after
  `port_flat()`, or belongs to no projected point. New code that draws 2D
  after 3D has to say so, and new code that projects a model has to name it.
- **None across a cut**: another camera, one that jumped or turned by more
  than 20 degrees, a screen drawn over the frame ("Loading"), a picture
  loaded into it, more than half of the models new.

**The pace** (`port/host/pace.c`). A display whose rate is a whole number
of times the game's (120 and 240 Hz for us, 100 for eu and de) is the
clock, with that many pictures a frame. On any other the timer is the
clock, and each refresh gets the picture of its own time, so most are
between two frames and few are frames. When the game falls more than 5%
behind they are left out, and tried again after 2 seconds, then 4, up to a
minute. `--pace-stats` counts them.

**Latency.** The way to the next frame is seen before the frame would be,
so what a button does begins to show no later than without. On displays
that aren't a multiple of the rate, a frame is due its work's time later
(half a refresh at most), and the wait for the pads may end that much
later.

**The checks.** `make VERSION=<v> port-interp-check`
(`port/tools/interp_check.py`) plays every mission with one player and two,
and the attract loop, with and without, the picture's options taking turns:
the game's variables, its picture, the renderer's picture of it and the
sound have to be the same every frame. `--interp-check` draws each frame
again unmoved, which has to give the frame (and, where a demo's picture stays,
that something else is shown in each blank), and looks for what is in the
picture half way and in neither frame within 8 pixels: a streak, a hole.
`--interp-stats` counts primitives that stretch and models that leap.
(What moves fast is in neither frame too, and rightly: a wall the camera
swings past, the demos' debris; the tool's limits leave room for those.)
`--interp-break 1`, `2` and `3` go wrong on purpose (`--break` of the
tool). `--fps N` headless gives the pictures of such a display in `--hash`
(`frame.n hash`) and `--gl-shots`. The test `pace` has the times on made-up
displays. For a machine with a GPU, `--only between` of `window_check.py`
and `web_check.mts` plays a mission with them in real time and asks the
game's pace; OpenGL on the CPU may not keep it without them either, so it
isn't part of `port-window-check` and `web-test`.

### The renderers

The software renderer always draws: the game reads its VRAM back, and
`--hash` and `--shots` are its picture. `--renderer gl` has OpenGL 3.3
(GLSL ES 3.00 too, for WebGL 2) draw the same beside it, for the window.
At the original resolution the two are nearly the same pixel for pixel
(`--gl-check`; the test `gl` on random primitives has them the same): on
Mesa's llvmpipe a few pixels differ in some frames of a mission, 14 of a
frame's at most in the first 3000 of `mission1.us.txt` (344 frames have any),
6 in eu's. The cause isn't known. At the others the
test `gl` has uploads, fills, copies and rectangles be the software
renderer's enlarged, copies keep what is finer than a pixel, and the wide
picture's middle be the 4:3 one. The options (the
defaults: "The enhancements"): `--scale N`, `--no-dither`, and above scale 1 `--msaa N`,
`--perspective`, `--no-wobble` and `--bilinear`. Those three need each
polygon's vertices as the GTE projected them (`port/host/precise.c`).

**Widescreen**: `--aspect 16:9` (or any shape up to 32:9), or `--aspect
window`, which `--enhanced` has; `--original` is 4:3. It needs `gl` and
chooses it. The view of a mission with one player is wide, the HUD at the
edges in its own shapes; so is a match of two's with `--view` (below).
Menus, movies, loading screens, the pause map and the split screen are 4:3,
in the middle.

The game's culling reaches its simulation (the actors in its collision
grid are those on the tiles that show; effects are refused when few
primitives are left; "shown" is an answer some functions use), so nothing
of it is widened. The wide view is one more view, built before the game
builds its own (`port/host/wide.c`, called from 14FA8's `func_800271A4`,
all of it `TARGET_PC`):

- **Kept and given back.** `port_wide_begin` copies every variable of the
  game's (`gen/game_vars.c`), its heap and the actors' pools, the
  scratchpad, the GTE and `rand()`'s seed; `port_wide_end` puts them back,
  and the pages of the heap's books that were reached (`port_wide_keep`).
  Memory a variable only points to isn't kept unless `wide.c` is told of it. In between `port_wide`
  is the columns at each side, else 0, and the tests of what shows (51FD8's
  `func_80063FF8`, A16C's `func_80019D90` and `func_80019E70`, the corners'
  flags in `port/standins/handwritten.c`, the comparisons with 320) add it.
  New code that tests the screen's sides has to as well.
- **The game's own functions** list the tiles, then `port_wide_actors`
  the actors, without the grid, and the same functions draw. What they may
  not do there is anything outside the game's state: read the disc, play a
  sound (the SPU's registers aren't written meanwhile). None does (`--wav`
  is the same).
- **Primitives of its own**, sorted as the frame's are and drawn by
  `port/gpu/gl_wide.c` into a picture of its own, never into VRAM. Those
  made between `port_wide_hud(1)` and `(0)` go to the nearer edge.
- What is random while drawing (shards of debris) may lie a little
  otherwise than in the 4:3 picture.

- **Nothing may be missing.** A variable `static` inside a function isn't in
  the tables: `game_vars.py` stops the build at one that its `LEFT_OUT`
  doesn't name with a reason. `--view-check` compares every variable of the
  program, the libraries' and the host's too, before and after each view.

The 5 by 5 tiles around a player reach the sides at 32:9 in what was
looked at (us's first mission).

**Two players, two screens**: `--view 1` or `--view 2` shows a match of two
as that player's machine will online: that player's view over the whole
picture, at `--aspect`'s shape, with the HUD of a game of one, instead of
the split screen (`--view split`, the default). It needs `gl` and chooses
it. The game doesn't know: it goes on building and drawing its two halves
into VRAM (`--shots` and `--hash` show them), culls and simulates for both,
and its variables are the same whichever is chosen.

- The view is one more, made as the wide one is, just before the half it
  stands for (14FA8's `draw_view`). `port_full` is 1 meanwhile: what tests
  `D_8009FA0C` for the screen's width takes it as 320, `HUD_SIDE` puts the
  second player's HUD where the first's is, and that player's score is
  above.
- The map and the menu are drawn so too, 4:3. Precinct Assault's results
  go over the view.
- **The sound** (`port/host/ear.c`). The game takes and gives up voices by
  the nearer player's volume, and that is its state. So the voices stay, and
  only what is written to the SPU is what this player hears: the distance
  and the side from this player alone, nothing of the other's own sounds.
  Speech without a place and music are both players'.
- **The motors**: this player's pad alone.
- Shared, as at one PlayStation: the volumes in the menu, Crime War's
  stopping for both, the results, all menus.

`make VERSION=<v> port-view-check` (`port/tools/view_check.py`) plays the
attract loop and matches by a script, in which each player stops the game,
with and without `--view` and `--aspect`: the variables, the game's picture
and `--gl-check` have to be the same every frame, the sound too for
`--aspect` alone (and not for `--view`), and `--view-check` to find nothing.
Three of the matches are played with `--more-memory` too. In the page the view
is a setting of WebGL 2's (`web-test`: `view`).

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
operation ends at a vertical blank, not within the call: the kernel serves
the two slots in turn, so each frame of 128 bytes takes two blanks, and a
load or a save some seconds, as on a PlayStation (`port/psyq/libcard.c`;
`port/tests/test_card.c`).

## In the browser

```
. <emsdk>/emsdk_env.sh                 # Emscripten 6.0.12, FutureTankSR's and CI's
npm ci                                 # once, in the repository's root: tsc and the test's Playwright
make VERSION=us web                    # build/web-us/site: index.html and mechajudgela-us.js, .wasm
python3 -m http.server -d build/web-us/site    # and open http://localhost:8000
make VERSION=us web-test               # node's build and the page against the native port
```

`WEB_SITE=<directory outside build/>` gathers the versions, built in turn
(`make clean` and `extract` between them), beside one page, which loads
the module of the disc it is given. The page is static files: any server
does, over HTTPS or from localhost (without either the browser has no
AudioWorklet, and the sound goes through SDL).

**The disc** is the player's: a zip, or the .cue with its .bin, or the .bin
alone, kept in the browser's IndexedDB in pieces of 1 MiB and read from there
a piece at a time: it is never whole in memory (`port/web/disc.ts`; the
test's `memory`). A browser that keeps nothing (a private window, its storage
full) plays from the picked file, and says that it has to be picked again;
only out of a zip it can't.
The page finds the version from the disc's executable, loads that module,
and has it make the image's sha1 once (`port/host/sha1.c`, as natively);
one that isn't the original's is refused, unless the address has
`?args=--any-disc`. `?args=` takes any other option too.

**The rest.** The settings are the program's options. Every enhancement is on
unless somebody chose otherwise, and only what was chosen is in localStorage
(so a choice made when the original was the default stays, and "The original"
of then leaves the fast loads off too); without WebGL 2, or with one that
the processor does, the software renderer is the default. There are
both renderers, the enhancements, more memory, the loads,
the pictures between the frames (which leave themselves out on a machine
that can't keep up), the keys, the sound. The picture's shape (`--aspect`) is 4:3, 16:9, 21:9 or
the window's; the window's is the default. Slot 1's card is `/save/card1.mcd` in IDBFS, synced
to IndexedDB after the game writes it; it can be downloaded and replaced.
The mouse is taken by Pointer Lock (`port/web/mouse.ts`), its movement without
the system's acceleration where the browser has that (`unadjustedMovement`).
Browsers give it at a click or a key only, and take it back at Esc, which the
page never sees: the program is told and opens the game's menu.
Pads: the keyboard, game controllers (motors through the browser's
`vibrationActuator`), a touch screen ("On a phone"). Asyncify unwinds the game's loop
while it waits for a frame or for the disc (`port/host/web.c`); each
frame's samples go to an AudioWorklet (`port/host/web_sound.c`).

**No JavaScript.** The page's script is TypeScript (`port/web/*.ts`,
global scripts in `port/web/tsconfig.json`'s order, which
`inline_script.cmake` puts into `shell.html`). A C file declares the
page's functions without a body, and a TypeScript `--js-library` defines
them (`port/host/web_lib.ts`, `audio_lib.ts`): no `EM_JS` or `EM_ASM`.
Node runs `port/tools/web_check.mts` as it is. `npm run typecheck` checks
all three projects; `tools/no_js_check.py` (`make selftest`, CI) fails on
any JavaScript in the repository. No `any`, no `@ts-ignore`, no
non-null assertion, and what comes from outside (files, storage,
messages) is checked before it has a type.

**wasm32** has 4-byte pointers, as the PlayStation. `exe_data.py`'s probes
go through emcc, so the executable's data is laid out for it. What it adds
to the rules below: a call through a pointer of another type than the
function's own (another number of arguments, another result) works
natively and traps there. The linker reports the direct ones (its
warnings are errors); for a function whose address is cast, give it a
wrapper of the right type (67EB8's `func_8007FACC_menu`). And a block that
has two uses needs the larger of both sizes: with 64-bit pointers a table
of pointers may be the larger, with 32-bit ones not (51FD8's
`D_8009FA08`). NULL can be read there without a crash, so such a mistake
shows late; `-DPORT_SANITIZE=ON` in node's build finds it (AddressSanitizer
works there, the game's heap included).

**The test** (`port/tools/web_check.mts`, a headless browser with a profile
of its own: "Firefox and Safari", below, for which) compares the picture of every frame of
`tools/inputs/menus.<v>.txt`, a walk through every menu, with the native
port's: node's build (and its sound), and the page with the software
renderer, with WebGL 2 and with every enhancement. (The hash is of the
PlayStation's picture memory: it says that the game and the GPU's front end agree,
not what WebGL put on the screen; `--gl-check` compares that.) The same
without the enhancements for a mission played, which is played again with
`--more-memory` (WebAssembly's memory grows to about 490 MB for it) and
16:9, where at least 2,000 of its pictures must be wide; and the attract
loop's first demo 16:9, where the sides beyond 4:3 must be drawn. The
mission's input is the port's own (`port/tests/inputs/mission1.<v>.txt`):
`tools/inputs/mission1.<v>.txt` is timed for a PlayStation's loading, and
us's pauses the port's game for nearly all of it unless the emulator's
timing is followed, as `port-check` does. Also the
disc's kinds and refusals, the pace, the sound's queue, the keyboard, the
mouse, a made-up game controller, the on-screen controls, small screens, the page
hidden and back, WebGL's memory taken away, a machine too slow, the memory at
its highest, a browser without storage, full screen, a game saved, what the settings
are for somebody new, with a phone, without a graphics card, or with choices of
before, and a mission with `--fast-loads`, its loads timed.
It took a quarter to half an hour beside other work, and its pace check
wants free cores: WebGL runs on the CPU there, and falls behind without
(`WEB_CHECK_FLAGS="--only pace"` repeats that part alone).

**What a build carries.** No build has the disc's data in it:
`gen/exe_fill.c` holds places, sizes and a checksum, and the program
copies the bytes out of the player's executable when it starts, natively
and in the page. `port/tools/disc_free_check.py` (in `web-test`) searches
the programs for every file of the disc. What they do carry is the
game's own C, compiled, with the tables and texts `src/` writes out as
part of the decompilation; the check counts those apart.

### Firefox and Safari

`make web-test` runs in Chromium, Firefox and WebKit, Safari's engine
(`WEB_BROWSERS="firefox"` for one). A browser that isn't there is reported
as NOT RUN. On a machine with nix they come out of nixpkgs, Playwright's
builds with the driver that speaks their protocol, into the store and
nowhere else:

```
eval "$(port/tools/web_browsers.sh)"       # sets $FIREFOX, $WEBKIT and the rest
make VERSION=us web-test
```

They have no switch for the sound, so each plays into a PulseAudio of the
test's own whose one device throws it away; without `$PULSEAUDIO` the sound
is NOT RUN. This WebKit is Linux's build: the engine is Safari's, but the
sound, WebGL's driver and the storage's rules are not Apple's. Nor can two of
its pages find each other for a match (browsers give their addresses as
`.local` names, which Safari looks up with Bonjour), so there the other
player is in Chromium.

What Safari does differently, and what the page does about it:

- **A File kept in IndexedDB** goes on reading the player's own file until
  the browser is started again, and is empty once that is moved or deleted.
  The page keeps copied bytes.
- **It clears what a page has kept** when it isn't visited for seven days of
  the browser's use, unless it is on the Home Screen or in the Dock. The
  page asks for lasting storage and, where that is refused, says so.
- **Sound** starts at a touch's end or a key only, and is taken away by a
  call or another app: any touch resumes it.
- **An iPhone has no full screen for a page**: the button isn't there, and
  the page says that it can be put on the Home Screen instead.
- **The mouse** is given to a page in a key's or a click's own event alone,
  not in the game's next frame: a player's first key in a mission shows
  "Click the picture for the mouse", and the next key or click takes it.
  (Playwright's WebKit gives its mouse no movement: the test makes the events.)
- **Every graphics chip is "Apple GPU"**, also WebGL drawn by the CPU, so
  the page can't choose the software renderer for that; a picture too slow is
  still made lighter.

### On a phone

**The controls** (`port/web/touch.ts`) are there once the screen is touched
and go at a key or a controller's button; Settings can have them always or
never. They are the game's actions, not a controller's buttons: the left
thumb's ring walks and turns, eight ways, with jink left and right beside it,
which a thumb slides onto without letting go; the right one's four are GUN,
HEAVY, SPECIAL and JUMP, a thumb between two holding both. ACTION, TARGET,
TRANSFORM (the game's action and target together) and CAMERA and MAP
(START, the pause) are smaller. Each finger counts by itself. A control
presses the button that the game's own controller screen has for the action
(`web_pad_button`), so all four of its choices work, and shows its sign for
the menus, which take the cross and the triangle. Settings has one set, one
that a 1|2 button gives to pad 2, or two side by side.

**The layout.** On its side the picture fills the screen under the controls;
upright it is at the top and the controls below it, all clear of notches and
round corners. While the game is played nothing scrolls or zooms. The page's
buttons are in a menu over the game, which waits meanwhile.

**Away and back** (`port/web/away.ts`). With the page hidden (another app,
the screen locked) the game stops at its next frame and the sound with it;
back, it waits for a tap. An online match can't stop for one of its two: it
goes on in the background as far as the browser lets it (a worker's timers
aren't slowed as a page's are), and ten seconds without a word end it
(docs/NETPLAY.md). WebGL's memory, which a phone takes from a page in the
background, is made again from the PlayStation's picture memory.

**Too slow** (`port/web/slow.ts`). The game's speed never depends on the
pictures: late ones are left out. When many are for some seconds, the
picture is made to cost less, a step at a time and with a word about it: 2x
without smoothed edges, then 4:3, then the PlayStation's size. The settings
stay as they were. In a match only this machine's own work counts, as a late
frame may be the other's.

**Memory.** Taking a disc of 335 MB costs some 30 to 90 MB at its highest in
Firefox and WebKit and 200 MB in Chromium; playing, 64 MB for the program and
up to 24 MB for the disc's pieces.

**What it costs**, the processor's milliseconds for a frame of mission 1 in
Chromium on the machine this was written on, by itself and slowed down 4 and
6 times (16.7 are there; WebGL's own work is the graphics chip's and not in
it):

| | 1x | 4x | 6x |
| --- | --- | --- | --- |
| "The original", software renderer | 1.7 | 8.5 | 12.6 |
| the same, WebGL 2 | 1.9 | 9.5 | 14.5 |
| every enhancement on a touch screen (the default there) | 3.8 | 14.9 | 21.9 |
| every enhancement elsewhere (the default), 844x390 at 3x | 4.5 | 18.9 | 28.4 |

So where the screen is touched the default ("Every enhancement" too) is 2x,
without smoothed edges, pictures between or more memory, and elsewhere all of
them. A device that is too slow even for that steps down by itself ("Too
slow", above).

**Without a disc** the page is built as the packages are, below, and one of
them. `main`'s is on GitHub Pages ("Publishing").

## Packages

`.github/workflows/build.yml` builds them from the repository alone, on every
push to `main`, pull request and tag `v*`, and keeps them as the workflow's
artifacts; a tag's go on its release ("Publishing"). Each is for all three
releases' discs.

| Package | Built on | Libraries |
| --- | --- | --- |
| `MechaJudgeLA-linux-x86_64.AppImage`, `-aarch64` | Ubuntu 22.04 (any newer glibc runs it), clang 18; `port/tools/appimage.py` | SDL2 2.0.20 and libepoxy inside, libGL the system's; libdatachannel, OpenSSL and the C++ library linked in |
| `MechaJudgeLA-windows-x86_64.zip` | MSYS2's CLANG64 | SDL2 (from source), libepoxy, libdatachannel and OpenSSL linked in; no DLL but Windows' |
| `MechaJudgeLA-macos.dmg`, an app for arm64 and x86-64 | Xcode's clang, macOS 11 on | SDL2 and OpenSSL (from source) and libdatachannel linked in, OpenGL the system's; signed ad hoc, not notarized |
| `MechaJudgeLA-web.zip` | Emscripten | the page's files, to unzip and serve |

Each has LICENSE, NOTICES.md and the libraries' licences, and all but the
page `port/res/README.txt`, for the player.

**One package, three programs.** The releases are separate builds of the
C, so a package has `mechajudgela` (us), `mechajudgela-eu` and
`mechajudgela-de` in one directory. The one started looks at the disc and
hands over to the right one with the same arguments (`port/host/beside.c`).
A program alone refuses another release's disc, as before.
`port/tools/handover_check.py` tests it with made-up images.

**Online matches** ([NETPLAY.md](NETPLAY.md)) come with
`-DPORT_NETPLAY=FETCH -DOPENSSL_USE_STATIC_LIBS=TRUE`: libdatachannel (MPL-2.0)
at a fixed commit, its licence and its parts' in the build's `licenses/`,
OpenSSL's put beside them by the job. They make a program about 7 MB larger
(8.5 MB in place of 1.2, stripped, on Linux; most of it is OpenSSL), three
times in a package; the AppImage is 14 MB. The jobs run `--net-selftest`,
which needs a network interface but no network.

**The snapshot.** `exe_data.py` and `missing.py` need the linked
executable's symbols and a few facts of its data. `port/snapshot/<v>` keeps
those (names, addresses, sizes; one checksum; no bytes of the disc), and
`-DPORT_SNAPSHOT=ON` builds from them what the extract gives, the same
generated C. **When `src/` changes what data it declares**, CI's `snapshot`
job fails until they are written again (`make port-snapshot-check` says so
without CI), for each version from its extract
and build:

```
make VERSION=<v> extract && make VERSION=<v> && make VERSION=<v> port-snapshot
make port-snapshot-check               # all three against the C; no disc needed
```

**Nothing of the disc's** is in a package: `disc_free_check.py --package`
allows only files with a package's names and looks for what the disc's
formats begin with. It has no disc to compare with, so it is the weaker
check; the full one ("What a build carries") is `disc_free_check.py
--version <v> FILE...`, run by hand with the extract.

**Trying them here.**

```
podman build -t mechajudgela-ci-linux -f port/tools/ci/linux.Containerfile port/tools/ci
# in it: the appimage job's cmake lines, then
port/tools/appimage.py build/us build/eu build/de --out X.AppImage [--disc DISC]...
cmake -S port -B build/win -G Ninja -DPORT_SNAPSHOT=ON -DCMAKE_TOOLCHAIN_FILE=$PWD/port/tools/cross-win64.cmake ...
```

`cross-win64.cmake` and `cross-macos.cmake` use zig as the compiler; the
libraries are for the builder to give (the files say how). Windows needs
`-mno-ms-bitfields` (CMakeLists.txt adds it): the game's bitfields must lie
as GCC lays them.

**What was run, and what not.** The AppImage job's steps in the containers,
aarch64 under qemu: the tests, the check above, the handover. The Windows
programs were built with zig, not MSYS2, and run in Wine, in a window with
the software renderer only (that Wine had no OpenGL). The x86-64 AppImage
and the Windows programs played Crime War's first mission
(`port/tests/inputs/mission1.<v>.txt`) and the attract loop's first demo of
each version with the native build's pictures.
The macOS program was linked with zig without SDL, for both architectures,
and the SDL files only compiled. The workflow has since built every package
on GitHub's machines (Windows, macOS and arm64 among them) and run the tests
there; its x86-64 AppImage plays the three discs, and its Linux x86-64 and
Windows programs passed the check above against them. With online matches in,
the workflow has built all of them again, each passing its tests and
`--net-selftest` there. Of those, the x86-64 AppImage and the Windows
programs (in 64-bit Wine: headless, and in a window with either renderer,
OpenGL by llvmpipe) played the first 3000 frames of `mission1.<v>.txt` on each
disc with the same pictures; `--gl-check` finds the same few pixels in Wine as
natively ("The renderers"). Nobody has played on Windows itself, a Mac or an arm64 machine.

**Publishing.** A push to `main` deploys the page to GitHub Pages,
<https://doridian.github.io/MechaJudgeLA/> (the `pages` job; the repository's
Pages are set to "GitHub Actions"). A tag `v*` puts every package on the
tag's release (the `release` job), once all of them are built, with the tag's
version in `Info.plist`:

```
git tag -a vX.Y.Z -m "MechaJudgeLA vX.Y.Z" && git push origin vX.Y.Z
```

The page is `main`'s and may be newer than the last release. Then the two
can't play each other online ([NETPLAY.md](NETPLAY.md), "The same build").

## What is in port/

| Directory | What |
| --- | --- |
| `psyq/` | libapi (heap, events), libetc (VSync, callbacks), libcd, libpad, libcard, libc's `rand` and `sprintf` |
| `gte/`, `gpu/`, `spu/`, `mdec/`, `xa/` | the GTE and libgte, the GPU's front end with the software renderer and libgpu, the SPU and libspu, the MDEC and libpress, the disc's image with CD audio and XA |
| `host/` | `main`, window, pace, sound, input, cards, disc, settings, and the executable's data |
| `net/` | online matches ([NETPLAY.md](NETPLAY.md)) |
| `standins/` | C for what isn't C in `src/` |
| `web/` | the page: `shell.html`, its TypeScript, its part of the build |
| `tools/` | `exe_data.py`, `game_vars.py`, `missing.py`, `snapshot.py`; `appimage.py`; the tests' `window_check.py`, `web_check.mts`, `disc_free_check.py`, `handover_check.py`, `controls_check.py`, `port_check.c`, `spu_check.c`, `ram_compare.py`, `view_check.py`; the scripts' makers `mission_input.py`, `play_input.py`, `card_input.py` |
| `snapshot/`, `res/` | what a build without a disc needs; the packages' icon, README and so on |
| `ref/` | the known differences; hashes only, nothing of the game |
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

`MUL_FIXED16`'s asm destroys `lo` without telling GCC, so C that matches can
still say something else than the original does: where GCC has another
product waiting in `lo`, the original reads the wrong one. It is so for the
height of a beam's end, twice (`MUL_FIXED16_LOST`, `include/game/fixed.h`),
and nowhere else in us's code. New C with two products side by side has to
be read in the disassembly for it.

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

### Without the PlayStation's limits

With `--more-memory` the books are those of a PlayStation with 128 MB, 64
of them the game's heap, and what else says no when it is full is larger
too: `LIMIT(n, more)` (`include/common.h`) is `n` in the original and in
exact mode, `more` without the limits. It stays deterministic: the same
code, only the numbers differ.

| What | There | Full, it | Lifted |
| --- | --- | --- | --- |
| the heap (4214) | 0x15A000 bytes at most | gives nothing: no shot, effect or actor | 64 MB |
| the heap in 193 pieces or more (`func_80017B88`) | | effects make half | never |
| the actors' pools | 130, 100, 325 | goes on to the heap | 8 times |
| the other pools: 2FD70's list of actors 256, 39C00's quads on the ground 384, 73BA8's models 250, the stream's (190BC) 640 | | leaves it out, or lets the oldest go | 8 times |
| a frame's primitives (A874) | 2200 and 1024 | the last is written over | 8 times |
| emitters, particles (30BD0), pieces of wrecks (3B290) | 351, 700, 200 | no more are made | 8 times |
| actors near a player (3D084) | 200, 254 or 300 | looks less far; within 10 of it nobody can shoot | 4096 |
| actors that may touch (51FD8) | 255, and 256 for each player | writes over what is after the table (the port leaves them out, and says once a game that it isn't the console's any more) | 4096 |
| actors to stand on (51FD8) | 24 | the next can't be | 1024 |
| sounds with a place (356F8) | 30 | the next isn't heard | 120 (the index is an s8) |
| shields (48F14) | 4 | the next has none | 32 |
| messages that wait (3D084) | 16 | the next is lost | 31 |

Left as they are:

- the game's rules: Precinct Assault's 20 units of each kind (228E4), the
  most particles one emitter may ask for (700);
- the hardware's: 24 voices, 8 sounds with a place heard at once;
- what a mission's file fills, which can't be more than the disc has: 32
  paths, 110 sounds, 16 weapons' records, 256 effects (their number is a
  u8), 6 players' weapons.

`port/tests/test_heap.c` fills the heap in both modes, and
`port/tools/missions.py --more-memory` plays the missions without the
limits (and `--fast-loads` without the drive's time).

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
| the side of a wreck that flies off (1ADB4's `func_80031690`: `unk1C`), read when a player looks for something to aim at | the stack's | 0 |
| two bytes of one kind of shot (48F14's `func_80058C3C`: `unk49`, `unk4A`), the first of which can make it burst into four | the stack's | 0 |
| the nearest wall's first distance (550BC's `func_80067914`: `best`) | its caller's `xline`, or that one's caller's `$s1` | `xline`, or 0: the last wall found stays |

The seed of a demo's cameras is another thing the port can't have the
same: the frames drawn in the menus so far, which is how fast the machine
was. All but the walls' go through `port_unset()`, the seed too, and
`--unset FILE` gives them other values.

`PORT_MSAN=ON` (clang, with `PORT_SDL=OFF`) builds with MemorySanitizer,
which finds such reads and goes on (`MSAN_OPTIONS=halt_on_error=0`).
`port/msan_ignore.txt` has the functions with reads that change nothing,
which would be reported every frame.

### Busy waits

A loop that waits for something an interrupt changes never ends on the
port. `port_idle()` in it (an empty macro on the PlayStation) delivers a
sound transfer that is due, or else runs the next vertical blank
(`port_idle_disc()` where it is the disc: "Fast loads"). When the
port hangs, a debugger's backtrace shows the loop that lacks one. The
main loops call it only when less than a frame has passed, so the
port draws a frame every vertical blank where the PlayStation often took two or
three; the game's own clock (300 a second) takes care of the difference.

A wait that gives up after so many turns calls `port_idle_until()`, with
the turns a PlayStation makes in a vertical blank's time: 0xFFFFF vertical
blanks would be hours.

## Checking the port against the emulator

```
make VERSION=<v> port-check       # every frame: the drawing, VRAM, the picture, the sound
make VERSION=<v> port-ram-check   # the game's variables at the script's checkpoints
```

Both play a script (`PORT_SCRIPT`, `tools/inputs/<script>.<v>.txt`;
`menus` by default) with the original disc in PCSX-ReARMed
(`tools/src/psx_run.c`) and with the port, and compare. They need the
disc, so CI doesn't run them. `menus` goes through the legal screen, the
movies, the title and every menu without starting a mission, in eu in
French, in some 11,400 frames. `PORT_SCRIPT=mission1` plays Crime War's
first mission, `PORT_SCRIPT=<mission>` (`hk`, `un`...) any that the menus
lead to, `PORT_SCRIPT=attract` the attract loop with its four demos
(two of them in split screen; its recordings take some 2.5 GB).

`make VERSION=<v> port-check-missions` does both checks in all thirteen of
those: Crime War's eight zones and Precinct Assault's five cities, 75
seconds of driving and shooting in each, the pause's map too.
`port/tools/mission_input.py` makes their scripts, by the pads alone: a
password, entered letter by letter, opens every zone. In some the player
dies and the mission starts again. That the mission was the one asked for
is read from the emulator's RAM. eu's are in English. The recordings, up to
700 MB a mission, stay in `build/<v>/`. A version takes some 20 minutes,
three at a time (`PORT_JOBS`) on a busy machine.

`make VERSION=eu port-check-french` does the same in the thirteen missions
in French, and in the menus in English (`menus-en`); the language is read
from the RAM too.

`make VERSION=<v> port-check-plays`: games of two, and games won and lost
("Won, lost, and two players"), some 20 minutes as well.

| Compared | With | How |
| --- | --- | --- |
| the drawing commands | `port_check --commands` | the GPU's words as one stream, frame by frame |
| VRAM | `--vram` | all of it at the end of each frame: the emulator's own GPU plugin's against the software renderer's |
| the picture | always | the same, what is displayed |
| the sound | `spu_check` | each write to the SPU's registers and each DMA transfer; not the samples that come out |
| the variables | `ram_compare.py` | every variable the C has, field by field, a pointer only as NULL or not |

`PORT_CHECK_FLAGS="--vram --commands --list 5 --dump DIR"` shows where they
part. Frames 1 to 7 are left out: the emulator's own BIOS draws there.

**The timing is the emulator's.** The port's work takes no time, so on its
own it runs through a script faster than a PlayStation. `psx_run` traces
the original: the library calls whose answers depend on time, the
interrupts' callbacks, the pads' buffers as LIBPAD fills them, and the
reads of the game's two clocks. The port's `--timing` follows that trace
(`port/host/timing.c`): it gives those calls the emulator's answers, in the
emulator's frame, and makes each callback at the same place in the game's
work, counted in functions entered and left. Where the main line and the
vertical blank's callback share a word (119FC's voices to key on and off,
`D_8009FA3C`), `port_step()` before a store to it counts too, as the
emulator's store does; so does each write to an SPU voice's registers, or
a callback could come on the wrong side of it. That needs a build of its
own (`PORT_TIMING=ON`, `build/port-check-<v>`). What the game reads of its
clocks is compared, not replaced, and the last line, `timing: ...`, must
say that no call was passed over, made too much, late or different: the
port exits with 4 otherwise, and the check fails.
Everything else is the port's own, so any other difference is a bug.

This also means that the check says nothing about the port's own timing.

**What was never set** (above) is the emulator's too: `port_unset.py` takes
it from the same trace, for the port's `--unset`.

The pads come from the trace too: buttons changed in the script alone don't
reach the port here.

**A check has to be seen to fail.** Each of these was, on purpose: a word or
a register write changed in a recording, a recording cut short, a press or
a call taken from the trace, a digit changed in a reference, a known
variable not listed, the renderer without dithering. The shell of the
Makefile has `pipefail`: `diff | head && fail || echo ok` says ok when
`diff` finds something.

**At a vertical blank** an upload or a sound transfer can be under way: the
emulator counts it to one frame and the port to the next. The checks carry
such a remainder over to the next frame, where it has to come, and say how
many frames had one. So can a list the GPU is given just after the blank
(eu's `fr-lax1`, frame 4048): when that draws into what is displayed, the
picture is the next frame's too, and that one has to have the rest of the
commands, the same picture and the same VRAM.

**The sound's writes that differ for a reason** are in
`port/ref/<script>.<version>.sound.txt`, by frame and register. There are
two: in eu's attract loop a sound outlives the bank its instrument was in,
and its volume is worked out once from memory that is another block's by
then; and in us's two lost matches the music sends a piece of the kernel's
memory, which the port has as silence (`FRAME SILENCE`: a transfer of the
same length in the same place, all zeros in the port).

**The variables that differ for a reason** are in `port/ref/ram_known.txt`,
each with its reason. `D_800A6E20`'s name is compared up to its tenth
character. The ordering tables' links and unions that hold a pointer are
left out.

### Won, lost, and two players

`port/tools/play_input.py` makes these scripts, by the pads alone as well,
and reads from the emulator's RAM that they were where they say: which
mission, how many players, the results, whose they were.

| Script | |
| --- | --- |
| `play-two-crime-war` | the menus to Crime War with two pads, 13,000 frames of the first mission, both driving and firing |
| `play-two-precinct` | the same in a Precinct Assault match |
| `play-win-mission` | `lax1` won, `lax2` loaded after it and played, won too: its movie, and the map with the zone done |
| `play-win-match` | a match won, its results, the next level's won, and out by SELECT |
| `play-win-last` | the tenth level's match won: what comes after the last |
| `play-lose-match` | a match left to the opponent until it has won it; the results, and the match again |
| `play-two-lose-match` | two players: the second wins; the results, and the match again |

The missions aren't won by playing them through: the game has words of its
own that are typed while it is stopped (the options open, on their second
line; SELECT, SQUARE, CROSS and CIRCLE are digits), and one of them ends
the mission as won (48F14's `func_80060A0C`; `play_input.py` has how it was
found). So these are pads too, and nothing in either's memory is changed;
but what a mission's own last minutes do isn't among it. `play-lose-match`
is lost for real.

They found what 75 seconds a mission hadn't: in a match of two the port
crashed when a player died of something that had gone itself since (48F14's
`func_80058D78`), and us's stream of music can lose the end of another
transfer (13B14's `func_80023CA4`) and then plays what is at address 0
(12C84's `func_80022D84`; `port/ref/play-two-lose-match.us.sound.txt`, and
`play-lose-match`'s).

### The memory card

`make VERSION=<v> port-check-cards` does both checks with the eight scripts
of `port/tools/card_input.py`, in the game's own menus, each with the card
it says. The emulator and the port have a copy each; what they show, draw,
play and hold in memory is compared as always, and then

- the card's events: at each of the emulator's, the port's operation under
  way has to end in the same one (`cards' events` in the `timing:` line);
- the menu's state at the script's checkpoints, from the emulator's RAM:
  that the card was found full, that the game was saved;
- the two cards, byte for byte, and which games are on them.

| Script | The card | |
| --- | --- | --- |
| `card-save` | blank | nothing to load; three games saved, one over another |
| `card-load` | `card-save`'s, each the other's | the emulator's card in the port and the port's in the emulator: loaded, one more saved |
| `card-format` | not formatted | left so; then formatted, and a game saved |
| `card-full` | fifteen files of other games | nothing to load, no room to save |
| `card-foreign` | other games' files with gaps | a game saved between them |
| `card-none` | none | loading and saving |
| `card-pulled` | blank | taken out and put back, with the menu open and while a game is written |
| `card-damaged` | `card-save`'s with a byte changed | neither loaded nor saved to |

A version takes some four minutes, six scripts at a time. One frame of the
card is left out, 0x3F: the game clears a new card's flag by a write there
from address 0, which is the kernel's memory; the port leaves the frame as
it is, and nothing reads it.

PCSX-ReARMed's own BIOS never told the game of a card, so it always said
"Memory Card Not Found!"; `tools/pcsx_card.patch` makes its card functions
do what a real one's do: a slot a vertical blank, the directory's 36 frames,
the software's event before the hardware's, a new card's flag, an unformatted
one. That was written from what the game gets from a real BIOS
(SCPH-1001 and SCPH-1002, `$PSX_BIOS`) in the same emulator, event by event
and frame by frame, and with those the port is the same too: us's with no
card, a blank, a full and an unformatted one, eu's and de's through
`card-save`. `$PSX_RUN_CARD1` is the card (a file or `none`), `$PSX_RUN_CARD_EVENT`
takes it out and puts it in.

### Missions played to their ends

A bot plays them: `port/tools/bot/` (`make VERSION=us port-bot`, a build of
its own with `-DPORT_BOT=ON`; no other build and no package has it). It
reads the game's variables by their types (the actors, the ground's grid,
the mission's words) and gives nothing but the pad. What to do is a plan,
`port/tools/bot/plans/NAME.txt` (the orders are at the top of `bot.c`): where
to go, what to destroy, which of the mission's words to wait for. The way
there (`nav.c`), the shooting and the crates are the bot's.

`make VERSION=us port-bot-play PLAN=m2c` plays a plan in step with the
emulator (the port follows it with `--timing`, the bot says the next frame's
buttons to both) and writes the pads to `tools/inputs/played-m2c.us.txt`. The
bot isn't good, so `VARIANTS=0-39` tries that many small differences, and the
first to get to the plan's end is the one kept. `port/tools/bot_play.py --own`
is much faster, on the port's own timing; its pads fit nothing else.

`make VERSION=us port-check-played` plays those pads in the emulator and in
the port, without a bot, and compares the game's variables at each of the
script's checkpoints (as port-ram-check does, every 1000 frames and at each
of the plan's marks), and the two memory cards afterwards.

| Plan | | Blanks | |
| --- | --- | --- | --- |
| `lost` | the campaign's first mission (`m2c`) lost by dying, and begun again | 5,740 | the same as the emulator |
| `pa-lost` | a Precinct Assault match (`joke`) lost to the computer, its results, the match again | 16,612 | the same |
| `pa-won` | the match won with tanks bought and brought to the opponent's base, its results, the next level's begun | 35,664 | the same |
| `m2c` | the first mission won, its movie, saved on a blank card, the second mission (`m3a`) begun | 49,780 | the same, the card too |
| `m3a` | not finished: the bot dies on the way | | |

The emulator gets to each script's end. The four take 19 minutes at once on
a busy server; `played-lost` alone is done in a minute.
port-view-check needs a real graphics driver: with Mesa's on the CPU
`--gl-check` finds a few pixels of a few thousand frames different, in the
attract loop too.

What playing found:

- The pads' buffers are filled by an interrupt, and the game can read the
  buttons a few instructions before or after it. The port following the
  emulator took them on the wrong side once, after 17,000 frames, and the game went
  another way from there. The load is a step of the main
  line now (`port_step()`, EB18; flag `L` of psx_run's hooks).
- A wreck whose pieces are a multiple of 32 shifted a word by 32 (3B290):
  the PlayStation's shift takes five bits, C says nothing.
- The camera's test for walls (550BC's `func_80067914`) starts from a
  register nothing sets, the caller's; the port had 0 for it, the console 1,
  and with two walls at one place the camera could go another way.
  `port_wall_caller` says it now where the caller's code shows it.
- `--msaa` (and so `--enhanced`) at scale 1 drew light and dark lines between
  the ground's tiles; it is off at that scale.

### The demos against the emulator

`make VERSION=<v> port-demos` (`port/tools/port_demos.py`) runs the attract
loop in PCSX-ReARMed and in the port, and compares every frame of the
four demos: the clock, the buttons, both random generators, where the
players are, their headings and health; and each demo's length with its
recording's. The recordings hold the length of
each frame, so the two play the same frames. The port is given what the
emulator had in the memory never set and the cameras' seeds; with its own
values the demos part from the PlayStation's sooner or later. All
four are the same game to their last frame in all three versions.

**Their speed.** A demo's frame steps the game by the time the recording
has for it, whatever passed. On the console the drawing took about as long;
the port's takes none, so its demos would run 2.4 to 3.8 times too fast. The
port waits instead (`port_frame_least()`, `port_demo_frame()` and
`port_demo_hold()`, port_game.h): a demo takes the time of its recording, a
minute, to two vertical blanks. The frame is made at once and its picture held
back. The emulator, whose drawing costs less than the console's, still plays
them a quarter to a third too fast (us: 2656, 2456, 2714 and 2502 vertical
blanks of about 3600). With `--timing` the port has the emulator's blanks. A
button ends a demo when a frame reads it, as on the console, so a press
shorter than a frame (two to seven blanks) may be missed.

`--game-log FILE` writes those lines for any run of the port.

### What goes by frames

Nearly everything in the game takes its step from the clock (300 a second),
but some things are done once per drawn frame, whatever its length. The
port draws 60 frames a second (us; 50 in eu and de), a console far
fewer, so those ran too fast: the main gun, a shot a frame, fired 60 a second
where a console's fired some 25. They go at the console's rate now, in exact mode too.

**The console's rate** is taken from the disc's demos, which hold the length
of each frame a real console drew, a minute each (us and de have the same
numbers):

| demo | players | us, de: frames, a second | eu: frames, a second |
|---|---|---|---|
| Crime War M2C | 1 | 1519, 25.3 | 1540, 25.7 |
| Precinct CONFT | 1 | 1510, 25.2 | 1658, 27.6 |
| Crime War M3B | 2 | 955, 15.9 | 936, 15.6 |
| Precinct SLIM | 2 | 1178, 19.6 | 1217, 20.3 |

The mean frame is 11.9 of the clock's units (us, de) and 11.3 (eu) with one
player, 16.9 and 16.7 with two. The port takes 12 (25 a second) and 17 (17.6), in all
versions. A console's own rate went up and down with what there was to draw; the
port's is this one figure.

**The mechanism** (`include/common.h`, `port/standins/port_game.c`). Each frame
of a mission says how much of a console's frame it is (`port_frame_begin()`),
the remainder carried over. `PER_FRAME(x)` is this frame's share of what a
console's frame does; `PER_FRAME(1)` is 1 in the frame that ends one, else 0.
`FRAME_LENGTH(dt)`, `FRAME_ELAPSED(dt)` and `FRAME_COUNT` are that frame's length and
number, and `port_frame_ease()` does a frame's share of a damping (3/4 a
frame, say) so that the frames of one come to the same. On the PlayStation they are `x`,
`dt`, `dt` and `D_8009FA50`. It is whole numbers and game state, set anew where a mission
begins, so the two machines of an online match agree. In a demo, with
`--timing`, and when a frame is as long as a console's or longer, each frame counts as one,
as in the original.

| what | where | changes | how |
|---|---|---|---|
| the walker's weapons 1 and 2 held down: a shot a frame for those without a pause between shots | 41EA0 `func_80055E10` | play | a console's frames |
| other actors' weapons | 48F14 `func_80060238` | play | a console's frames |
| contacts: collisions, their damage, triggers | 51FD8 `func_80062FB4` | play | a console's frames |
| the guns' turning to their target, 24 of 4096 a frame | 41EA0 `func_80057E40` | play | finer steps |
| the hovering walker's turning getting faster | 41EA0 `func_80053A74` | play | a console's frame's length |
| a helicopter's climbing, leaning and turning; its fall when shot down | 228E4 `func_800324E0` | play | finer steps |
| missiles' turning to their target, their climb, their height over the ground | 228E4 `func_80035B7C` | play | finer steps; the ground a console's frames |
| vehicles' tilt with the ground | 280BC `func_80037EB4` | looks | finer steps |
| what is pushed along | 280BC `func_8003A160` | play | finer steps |
| a lift's pause | 30BD0 `func_80041880` | play | a console's frames |
| a shield's growing, its hits | 48F14 `func_8005D8F4` | play | a console's frames |
| a shield's flash, four frames | 48F14 `func_8005DFF0` | looks | a console's frames |
| the beam's hits, every sixth frame | 48F14 `func_8005C184` | play | a console's frames |
| the muzzle's streak | 48F14 `func_800588D4` | looks | a console's frames |
| effects' bursts, whose timer only a frame sees run out | 2B10C `func_8003CAE4` | looks | a console's frames |
| arcs struck anew | 5F2F0 `func_80071B40` | looks | a console's frames |
| particles' colours and ground, every 4th and 8th frame | 30BD0 `func_800437E8`, `func_80043CA8` | looks | a console's frames |
| pieces' ground, every 8th frame | 3B290 `func_8004BEE8` | looks | a console's frames |
| trails' ground damage, every 4th frame | 5CCC4 `func_8006D770` | play | a console's frames |
| flames' length and drag | 64904 `func_80075A84` | looks | a console's frames; finer steps |
| lamps' flicker | 73BA8 `func_80084398` | looks | a console's frames |

Left as they are: a grenade's bounce (228E4 `func_800371FC`) loses speed in each
frame that finds it in the ground, and how many do depends on the frames'
length in a way that has no share; the camera's shake (41EA0
`func_800569EC`) and the muzzle flash's shape (48F14 `func_800596C4`) draw a
random number each frame, so they tremble faster, and as wide.

`make VERSION=<v> port-frames-check` (`port/tools/frame_rates.py`) plays with each of
the port's frames taken for a console's (`--test-frames 0`: as the port was),
as the port is, and with frames as long as a console's (`--test-frames 12`
or `17`), reads the game's variables with gdb, and compares the rates. Not every
row of the table comes up in those plays. `--broken` compares
the first of the three, which has to fail.

### The missions

`make VERSION=<v> port-missions` (`port/tools/missions.py`) goes through
the menus to each of Crime War's nine missions and Precinct Assault's
five, with one player and two, and drives and shoots; then again with the
match won, brought to its end (Precinct Assault's results, then the next
level), stopped (the options, the volumes), and with the first player
killed, on through what comes after. gdb changes the mission and ends the
match. It passes if every run gets to its end and a build with
`PORT_SANITIZE=ON` reports nothing. `--french` plays eu in French.

### References

`make VERSION=<v> port-ref-check` runs the script with the port alone, on
its own timing, and compares every 50th frame's picture hash and a digest
of the game's variables with `port/ref/menus.<v>.txt`. It says in seconds
whether a change to the port changed what it does, not whether it is right:
that is `port-check`'s. After a change that is meant to be seen there (a
new field in a struct changes the digest too), `make port-ref` writes them
anew. On the port's own timing the script's buttons come at other places in
the menus than on the emulator's.

### When the two renderers differ

With the same drawing commands but other pixels, one of the renderers is
wrong, and a third says which: `build/tools/gpu_oracle EMU.log`
(`tools/src/gpu_oracle.c`) draws the emulator's recording with Mednafen's
GPU too (fetched by `tools/get_gpu_oracle.sh`, a test tool only). `make
port-exceptions` lists the pixels where the emulator's plugin is the wrong
one; none is so far. It was the port that was: a line of one colour is
dithered like a shaded one (psx-spx, "Dithering").

### Where the emulator is wrong

- **The MDEC's arithmetic.** PCSX's inverse DCT is an approximation with
  its own rounding. psx-spx has the hardware's, which `port/mdec` does.
  With `$PSX_RUN_MDEC=1` (`tools/pcsx_mdec.patch`) the emulator uses
  `port/mdec`'s, so the movies' pictures are compared for everything but
  the decoder's arithmetic: that is only checked by its own test.
- **The memory card**, until `tools/pcsx_card.patch`: "The memory card".

## The keyboard and the mouse

A path of their own through the player's code, beside the pads'. With pads
only, nothing of it runs and the game is the original's to the last variable
(`port-ram-check`).

**From the keys to the game.** `port/host/input.c` samples both once a
vertical blank into a `PortKeys` (`port/include/port_keys.h`): the actions
held, the mouse's motion in 1/16ths of the game's angles (4096 a turn; what is
less than one is kept for the next blank), or where it points in the menus,
and a letter typed. Nothing else of the keyboard or the mouse reaches the
game. It is what `--record-input` writes, `--input` reads (below) and a match
sends. `port/standins/controls.c` gathers the blanks of a frame, and
`src/` asks it (`port_controls.h`, under `TARGET_PC`).

`--input`'s words for it: `KEYS` (these controls, nothing held), `k:ACTION`
(also the menus' own `k:UP`, `DOWN`, `LEFT`, `RIGHT`, `ENTER`, `BACK`,
`CLICK`), `LOOK=X,Y` (the motion in each vertical blank), `POINT=X,Y` (in the
menus, in 320 by 240), `TEXT=C` (`SPACE`, `ERASE`).

**What the game does with a pad, and with these** (`src/41EA0.c` unless said):

| | A pad | The mouse and keys |
| --- | --- | --- |
| turning | the walker by 32 of 4096 a step, only on the ground (`func_800549F0`); the hovercraft by a speed that grows (`func_80053A74`); walls turn it along themselves (`func_80052E28`) | by just what the mouse moved, at once, in the air too; walls don't turn it. 100% is 0.055 degrees for each count |
| the view | follows the heading (`func_800569EC`), its tilt by the camera chosen | turns with the player in the same frame; the mouse's up and down tilt it between fixed limits, and the shots stay level, as the game's are |
| walking, steps | walker: 0x18000 forward, 0x10000 to a side; hovercraft: 0x6666 and 0x2000 | the walker the same; the hovercraft's steps as fast as its diagonals, never faster than forward |
| using things, walking slowly | one button (L1), which with others also crouches and transforms: each of these uses things too (`func_80055E10`) | `ACTION` only uses things; `WALK`, `CROUCH` and `TRANSFORM` don't |
| aiming | the nearest enemy within 0x18000 and 12 degrees is the target, held until 25 (5A31C's `func_8006C34C`, `func_8006C3E0`); the shots go there, else straight ahead | the one nearest to straight ahead within the same range and angle, looked for in each frame; `TARGET` takes the next and holds on to it by the game's rule |
| a view from elsewhere | some moments show the player from another place (`func_80056870`) | it stays behind the player |
| the sight | on a target only (`func_80047888`) | without one too, dimmer, where a shot ahead would hit |

The side cameras look one way whatever the player does; steps are still the
player's own left and right there.

**The game's texts** name keys to a player who has them (`port_controls_text`):
ENTER and ESC for its signs and for START and SELECT.

**The screen "Controller Options"** (67EB8's `func_8007C0F8`) has a pad's
picture for a player with a pad, as the original does. For one with a keyboard
and a mouse it is two pages, which up and down turn: every action and what is
on it, `--key`'s changes too (`keys_screen` there). It goes by what the player
used last, like all of the above.

- The actions are the disc's own words, those of the pad's picture, so they
  are in the game's language; "Crouch", "Walk" and "Transform" are cut from
  its lines like "Crouch = Jump + Action".
- The keys are named by `port/standins/keys_screen.c`: as this keyboard has
  them (in the browser where it tells: `Module.keyName`), in the game's
  language, with a word for a sign: the fonts have the pad's signs in the
  places of `#`, `*` and others. The fonts lack most accented capitals and
  every other script; such a key has its US name.
- Names that are too long for the line come in the menus' small letters, then
  in turns.
- Left and right, which choose among the pad's four sets of buttons, do
  nothing here: they are chosen with the pad in hand.
- What is on the keys is known on their own machine only (`port_key_name`),
  and only the picture has it. In a match the guest, who watches the host's
  menus, sees the pad's picture. What the screen does goes by
  `port_controls_on`, the same on both.

`make port-controls-check` reads the screen's texts from what the GPU is fed,
in each language: the keys, `--key`'s changes, the pad's picture, and that the
game's variables are the same in every frame whatever the keys are.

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

`make port-test`; all but the last need no disc.

- `gpu`, `spu`, `mdec`, `xa`: FutureTankSR's.
- `gte`: results worked out by hand from psx-spx's description, and the
  divider against the documented algorithm.
- `handwritten`: each function of `standins/handwritten.c` against the
  original's instructions, which a small R3000 interpreter
  (`port/tests/r3000.c`) runs from the player's executable, on random and
  edge inputs: results, memory and GTE registers. The interpreter and the
  C share the port's GTE, so this checks the code around it.
- `gl`: the OpenGL renderer against the software one, primitives of every
  kind at random; skipped without OpenGL. Mesa's llvmpipe is let differ in
  a few pixels that edges pass through exactly.
- `pace`: the pace and the sound's drift on made-up displays (30 to 240
  Hz) and devices, how evenly the pictures between the frames come, and when
  the default picture is made lighter.
- `card`: which events the card's operations end in, and when.
- `net`: an online match's session over a bad link, without the game
  ([NETPLAY.md](NETPLAY.md), "The checks", has those with it).
- `host`: SDL's virtual controllers, the keyboard and the mouse, recorded
  input, zips, settings.

`make port-window-check` runs the port in a window on an Xvfb of its own
(`$XVFB`, `$XDOTOOL`), with a `HOME` of its own and the sound to a file:
pace, the same hashes as headless with every picture option, a demo with
the wide picture (while the window changes its shape, and with
`--more-memory`), keys, the mouse in a mission (how far so many counts
turn, a step sideways, the menu, the mouse given back and taken), which
enhancements are on for which settings and options, the disc's
errors. `--record-input FILE` writes a session as `--input` reads
it. `gl_replay` puts a `--gpulog` recording through both renderers.

### CI

`-DPORT_COMPILE_ONLY=ON` builds the whole program without an extract: the
few variables `src/` declares and no C defines are zeros, so it links and
refuses to run. CI does that for us, eu and de with gcc and clang, and
runs the tests above; the `web` job does it with Emscripten, for node (with
the tests) and for the page, and checks the TypeScript. The
builds that can be played are `build.yml`'s ("Packages").

## Not done yet

- Listening: the sound has only been seen not to be silent.
- The page on a real iPhone, iPad, Android phone and Mac: its test has
  Chromium's, Firefox's and WebKit's engines on Linux, with made-up touches
  and WebGL on the CPU. Only a device says how the controls lie under two
  thumbs, whether it keeps its pace and stays cool, how late its sound is,
  and what its browser does with a page in the background.
- Any Crime War mission but the first won by playing ("Missions played to
  their ends").
- How the mouse feels, which no test can say: its speed at 100%, the aim's
  help, the view's tilt.
- What only a person at a screen can say: that the picture is smooth and
  doesn't tear (with `--interpolate` at 100 Hz and more, too, which only
  made-up displays have shown), how the sound and a real controller's sticks and motors
  feel, fullscreen under a window manager, the file dialogs.
- The wide picture in `lax2` and in the missions' later parts: all thirteen
  that a menu or password starts were looked at in 16:9 and 21:9 while a bot
  roamed them for three minutes, and `m2c` to its end.
- Saves of the whole state (rollback).
- The packages on a real Windows, a Mac and an arm64 machine ("Packages").
