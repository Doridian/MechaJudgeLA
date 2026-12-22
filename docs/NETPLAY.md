# Online matches

Two players, each at a machine of their own, play the game's two-player
matches: Crime War together, Precinct Assault against each other. Each
machine runs the whole game and shows its own player's view (`--view`,
[PORT.md](PORT.md), "Two players, two screens"); only the controllers'
buttons and sticks cross the network. The design is FutureTankSR's (its
docs/NETPLAY.md), and Fuse64's before it.

## Where it is

- [x] The game the same on every machine given the same pads, and a check
      that proves it ("Deterministic").
- [x] Lockstep between two programs on one machine, over a link made as bad
      as wished ("The session", "The link").
- [ ] The transport between two machines: WebRTC, natively and in the page.
- [ ] The match around it: a code to join by, the rules below, playing again.
- [ ] Rollback, if there is a need.

```
mechajudgela --netplay host --net-loopback 41234 DISC
mechajudgela --netplay join --net-loopback 41234 DISC    # beside it
```

| Option | |
| --- | --- |
| `--netplay host` / `join` | player 1 / player 2 |
| `--net-loopback PORT` | the only link so far: UDP on 127.0.0.1 |
| `--net-delay N` | frames from a button to the game (3); the host's counts for both |
| `--view split` | the split screen in place of the player's own view |

## The rules

Decided on 2026-12-22. Those marked * wait for the match's part above.

| | |
| --- | --- |
| Volume and stereo* | each player their own |
| Pause* | stops both; the other sees who paused |
| Quit* | either can leave; the other gets a message and is back at the menu |
| Playing again* | only if both choose it |
| Main menus, the game's options* | the host chooses, the guest watches |
| Memory cards | each keeps their own; a match never writes to the guest's |
| A controller unplugged* | is a pause |
| Music, speech without a place | both hear them |
| Player 2's HUD | as in a game of one, the own score first |
| Different versions (us, eu, de) or builds | refused, with the reason |

Settled along the way, as nothing above said it:

- **`--more-memory` and the input delay are the host's**: the guest's program
  takes them over at the start. A different choice is no reason to refuse.
- **The cards**: for now a match is played with a blank card in memory on
  both machines, and neither player's own is read or written.
- **Until the match's part is there**, whatever ends a match ends the
  program, with a message.
- A machine that says nothing for 10 seconds is gone.

## Deterministic

The game reads four things: the disc, the pads, the memory cards and
`--more-memory`. Everything else has to be the same by itself:

- **Random numbers**: the BIOS's `rand()` (`port/psyq/libc.c`) and the game's
  own two generators (4214), from seeds the game makes itself.
- **Time**: vertical blanks, which the port counts and doesn't measure. In
  a match a frame starts when both players' pads for it are here.
- **The CD**: its clock is the sound's samples, so many a vertical blank. A
  load takes the same number of frames on a fast and on a slow machine;
  a slow disc only makes the frame late.
- **Memory never set** has fixed values (PORT.md, "What was never set").
- **Views, renderers, enhancements** don't reach the game, but for
  `--more-memory`.

`make VERSION=<v> port-determinism-check` proves it
(`port/tools/determinism_check.py`; gcc, clang, node, and emscripten in the
PATH). It plays the attract loop (its four demos: both modes, one player and
two) and a scripted match of each mode, and compares every frame of these with
gcc's build:

| | |
| --- | --- |
| `again` | another run, with other addresses and `malloc`'s memory filled |
| `stalled` | the program held up at random, up to 30 ms at a time |
| `paced` | at the game's own pace (its first 1500 frames) |
| `clang` | the other compiler |
| `wasm32` | WebAssembly under node: 32-bit pointers, another C library |
| `enhanced` | `--enhanced`, wide, one player's view |
| `more-...` | the same without the PlayStation's memory limits |

It also looks at what the game's objects and the libraries take from the
host by name: anything that isn't on its list (the clock, the environment,
`qsort`...) fails it.

It is seen to fail in each run: `--test-nudge` changes the seed of `rand()` or
moves player 1 by the smallest step at one frame, and the check has to find
the difference in exactly that frame.

### The state's digest

What a match compares, frame by frame (`port/net/state.c`): each of the
game's variables as the PlayStation lays it out (`--digest-log`'s), the seed
of `rand()`, the GTE's registers, a running digest of every block the heap
has given out and taken back, and both players' place, heading and health.

A digest finds a difference; what it leaves out it can't find. **Outside it**
is:

| Memory | Why it isn't in | What covers it |
| --- | --- | --- |
| the blocks of the heap and the pools: all actors but the two players, effects, the level's data | the port knows a block only by its bytes, and pointers and their size are the host's | `--memory-log` below; what they do reaches the random numbers, the heap or a player |
| where a pointer in a variable points (only whether it is NULL is in), unions with a pointer in them, the ordering tables | the same | `--memory-log` |
| the port's own variables in `src/`, `--more-memory`'s larger tables among them | they have no place on the PlayStation | `--memory-log` |
| the scratchpad, VRAM (which the game reads back) | pointers; size | `--memory-log`; the picture |
| the libraries' variables: the drive, the SPU, the cards, the MDEC | a different layout on each host | the sound's samples, and what the calls answer the game |

None of that is a way for two machines to go apart: it is memory that the same
code fills from the same four inputs. The digest is there for the case that
this is wrong after all, and then the memory outside it is what it would miss
or find late. So the check above compares more than a match can:
`--memory-log` digests every byte of the game's variables, the heap, the
pools, the scratchpad and VRAM (a pointer as its place in the heap, or
only as a pointer if it goes elsewhere) between the 64-bit builds, and all
runs, wasm32's too, are compared by picture and, but for the views, sound.
For wasm32 the actors' own bytes are thus compared only by what they show and
do.

## The session

Delay-based lockstep (`port/net/session.c`, FutureTankSR's; `netplay.c`):

- At the end of a vertical blank the local pad goes into the session for the
  frame 3 frames on (`--net-delay`), and a packet to the other player.
- The frame starts when both pads for it are here. Pad 1 is the host's, pad 2
  the guest's, on both machines; each player uses their own first pad's
  controls.
- A packet has every pad the other hasn't acknowledged and the last 32
  frames' digests, so a lost one costs a wait at most.
- **The start**: each side sends a hello, again and again, until both have the
  other's. It has the game's version, the build, a digest of the disc's
  executable, and the host's choices.
- **The end**: whoever stops says goodbye. The other plays on as far as it has
  pads, then stops with a message.

### The same build

`port/tools/build_id.py` makes a sha1 of the C in `src/`, `include/` and
`port/` (not of the page's scripts, the tests or the build files): the same
for every compiler and system. Two programs play together only if it is the
same.

### When the games differ

At the first frame whose digests differ both machines stop, with exit status
4. They send each other that frame's digests part by part, and each writes a
report: to `desync.txt` in the user's data directory (or `--net-report FILE`),
and to the console. It has the frame, the names of the parts that differ
(variables, "rand()'s seed", "player 1"...), the last pads, the build and the
options. No memory of the game's is in it, only digests.

## The link

`port/net/link.c` carries messages that may be lost, late, doubled or out of
order. `--net-sim LATENCY,JITTER,LOSS[,TWICE[,SEED]]` (ms, ms, per cent, per
cent) makes it so for the messages that arrive at that program.

## The checks

`make VERSION=<v> port-net-check` (`port/tools/net_check.py`) starts a host
and a guest for each of these. None needs a network.

| | |
| --- | --- |
| `match` | both modes, 8000 frames: every digest compared, the pads and the state the same on both, and the same as on one machine given those pads |
| `link` | the same at 30 to 55 ms, 15% lost, 10% doubled |
| `mixed` | gcc's build against clang's, the guest with every enhancement, the host with `--more-memory` and another delay |
| `paced` | at the game's pace, 20 to 25 ms, 1% lost |
| `desync` | the guest's game changed at one frame: both stop at that frame and name the part |
| `leave`, `lost` | the guest stops, or is killed |
| `refuse` | another build |

Not tested: two machines, a real network, the link at a real
connection's worst at the game's own pace, big stretches of a match as people
play it, other missions than each mode's first and the demos'.

The test `net` (`make port-test`, CI) does the session and the link without
the game.
