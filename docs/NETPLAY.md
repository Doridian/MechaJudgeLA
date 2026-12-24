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
- [x] The transport between two machines: WebRTC, natively and in the page
      ("The link").
- [x] The match around it: a code to join by, the rules below, playing again.
- [ ] Tried between two machines, over a real network, by two people.
- [ ] Rollback, if there is a need.

Both players need the same release of the game (us, eu or de), the same build
of the port, and the code.

```
mechajudgela --netplay host DISC              # says the code
mechajudgela --netplay join --net-code CODE DISC
```

In the page it is "Online match" under the disc: Host makes a code and shows
a link for player 2 (`?room=CODE`), which fills in the other's
fields; Join; and Leave the match. A page can play with a native program.

| Option (settings.txt has them too) | |
| --- | --- |
| `--netplay host` / `join` | player 1 / player 2 |
| `--net-server URL` | another signaling server, `ws://HOST:PORT` or `wss://HOST`, the same for both |
| `--net-code CODE` | 4 to 24 letters and digits; the host's is made up if there is none |
| `--net-ice SERVER` | `stun:HOST:PORT` or `turn:USER:PASSWORD@HOST:PORT`, up to 8, in place of the default; `none`: none |
| `--net-relay` | only through a TURN server, so neither player learns the other's address |
| `--net-delay N` | frames from a button to the game (3); the host's counts for both |
| `--net-loopback PORT` | in place of a server: UDP on 127.0.0.1, for two programs on one machine |
| `--view split` | the split screen in place of the player's own view |

## The rules

Decided on 2026-12-22.

| | |
| --- | --- |
| Volume and stereo | each player their own |
| Pause | stops both; the other sees who paused |
| Quit | either can leave; the other gets a message and is back at the menu |
| Playing again | only if both choose it |
| Main menus, the game's options | the host chooses, the guest watches |
| Memory cards | each keeps their own; a match never writes to the guest's |
| A controller unplugged | is a pause |
| Music, speech without a place | both hear them |
| Player 2's HUD | as in a game of one, the own score first |
| Different versions (us, eu, de) or builds | refused, with the reason |

How they came out:

- **What stops, quits or begins again is the game's state**
  (`port/standins/match.c`), decided from both players' pads, so it is the
  same on both machines and an input recording has it. What one player reads
  (`port/host/overlay.c`) or hears (`port/host/ear.c`) is that machine's own.
  `--match-rules` plays a recorded match again with them on one machine.
- **Pause** is the game's: START in Crime War; in Precinct Assault START is
  only the player's map, and the options in it (SELECT) stop both.
- **Quit** in the pause menu takes both to the main menu, still connected:
  the host can choose the next match. Leaving altogether (the window closed,
  the page's Leave) takes the other to their menu alone. There they go on
  playing by themselves, with their own memory card again; for another match
  they start the program again, or reload the page.
- **Playing again**: after a match both are asked, with the game's own words
  (START or SELECT). It begins when both have pressed START; one SELECT
  takes both to the menu. A lost Crime War mission asks so too, where the
  game alone starts it again by itself. A won one goes on to the next.
- **The guest's pad** does nothing in the shared menus, but does where a menu
  is player 2's own (their vehicle and weapons, their controls). In a mission
  for one player and in demos the guest watches.
- **A controller unplugged** is one that was used and is gone. Another
  controller, a key or a touch goes on.
- **The cards**: a match is played with a blank card in memory on both
  machines, and neither player's own is read or written. What the host
  saves during a match is gone after it.
- **`--fast-loads` and the input delay are the host's**: the guest's program
  takes them over at the start. **The memory limits are lifted if both have it
  so** (`--more-memory`, the default but on phones and tablets, which haven't
  the memory for it). A different choice is no reason to refuse.
- **Found but not reached.** Nobody there yet: the wait has no end. Once the
  signaling server has told of the other player, and no connection came about
  in 20 seconds or it failed, both read that the other was found but can't be
  reached directly, and that another network or a TURN server may help
  (`nt_unreached`, `port/net/rtc.c`). They go on waiting: a late connection
  counts, and so does whoever starts again or joins with the code. One known
  cause: browsers give a page's address in its own network as a `.local`
  name, which needs multicast DNS on the other's machine; without that, and
  without a STUN server (`--net-ice none`, or a server of one's own given
  alone), two pages don't find each other.
- A machine that says nothing for 10 seconds is gone. A page whose tab is
  hidden plays on, its waits timed by a worker (`port/web/away.ts`); but a
  phone stops a hidden page altogether after a while, and then it is gone.

## Deterministic

The game reads five things: the disc, the pads (or the keyboard and the
mouse, sampled as the pads are), the memory cards, `--more-memory` and
`--fast-loads`. Everything else has to be the same by itself:

- **Random numbers**: the BIOS's `rand()` (`port/psyq/libc.c`) and the game's
  own two generators (4214), from seeds the game makes itself.
- **Time**: vertical blanks, which the port counts and doesn't measure. In
  a match a frame starts when both players' pads for it are here.
- **The CD**: its clock is the sound's samples, so many a vertical blank. A
  load takes the same number of frames on a fast and on a slow machine;
  a slow disc only makes the frame late. With `--fast-loads` the clock isn't
  asked, and that number is another one, mostly 0 (PORT.md, "Fast loads").
- **Memory never set** has fixed values (PORT.md, "What was never set").
- **Views, renderers, enhancements** don't reach the game, but for
  `--more-memory` and `--fast-loads`.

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
| `fast-...` | and with `--fast-loads` too: another run, held up at random, clang, WebAssembly |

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
It knows an address in the heap by its value alone, and in about one of 1000 runs
some of the game's data looks like one: where only the memory differs,
`port-determinism-check` runs both again, and says so.

## The session

Delay-based lockstep (`port/net/session.c`, FutureTankSR's; `netplay.c`):

- At the end of a vertical blank the local pad goes into the session for the
  frame 3 frames on (`--net-delay`), and a packet to the other player.
- The frame starts when both pads for it are here. Pad 1 is the host's, pad 2
  the guest's, on both machines; each player uses their own first pad's
  controls.
- A player with a keyboard and a mouse (PORT.md, "The keyboard and the mouse")
  sends what they did in that vertical blank in a pad's place and in its nine
  bytes: kind 1 (looking) or 2 (pointing), the actions held, the mouse's
  motion or place, a letter. Either player may have either. So `--net-log` and
  a report show them in the pads' columns, with two bytes more. The mouse
  turns this player as late as a pad would, by the input delay.
- A packet has every pad the other hasn't acknowledged and the last 32
  frames' digests, so a lost one costs a wait at most.
- **The start**: each side sends a hello, again and again, until both have the
  other's. It has the game's version, the build, a digest of the disc's
  executable, and the host's choices.
- **The end**: whoever stops says goodbye. The other plays on as far as it has
  pads, and is then taken to the menu, alone.

### The same build

`port/tools/build_id.py` makes a sha1 of the C in `src/`, `include/` and
`port/` (not of the page's scripts, the tests or the build files): the same
for every compiler and system. Two programs play together only if it is the
same. It counts everything that the game's state can depend on, and more: the
host's files too, as one that changes the pads or the sound would count. Left
out is only what carries the messages (`rtc.c`, `json.c`, `nice_detach.c`,
`net/web/`), which differs between a program and the page anyway.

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

**WebRTC** (`port/net/rtc.c`): one data channel, unordered and never sent
again (the session does that). Natively it is libdatachannel; in the page the
browser's, behind the part of libdatachannel's C API that `rtc.c` uses
(`port/net/web/`). `net/transport.cmake` has `PORT_NETPLAY`: AUTO (the
system's libdatachannel if there is one), ON, FETCH (its sources at a fixed
commit, linked in: the packages) and OFF. `--net-selftest` opens a channel
between two ends in the program.

**The signaling server** only introduces the two: a
[matchbox](https://github.com/johanhelsing/matchbox)-compatible one, a room
per match (`mechajudgela-CODE`). By default it is FoxDen's,
`wss://netplay.doridian.net/mechajudgela`, which the author's other ports use
too, with its STUN server (`stun:netplay.doridian.net:3478`): both see the
players' addresses. With `--net-server` nothing else is asked: no STUN server
but those given, and that is how the checks run. Nothing of a match goes through it, and a
match goes on without it. Without a STUN server only addresses the machines
know themselves are tried, which is enough in one network; between two homes
it takes a STUN server, and in the harder cases TURN. A page served over
https can only use `wss://`. `port/tools/signal_server.py` is one for tests:
it has no encryption and no limits.

A code is all it takes to join, so whoever guesses it can. The host's own has
30 bits.

## The checks

`make VERSION=<v> port-net-check` (`port/tools/net_check.py`) starts a host
and a guest for each of these, on this machine; the ones over WebRTC with a
signaling server of their own on 127.0.0.1.

| | |
| --- | --- |
| `match` | both modes, 8000 frames: every digest compared, the pads and the state the same on both, and the same as on one machine given those pads |
| `link` | the same at 30 to 55 ms, 15% lost, 10% doubled |
| `mixed` | gcc's build against clang's, the guest with every enhancement of the picture, and another delay than the host's; twice: the host's fast loads and both without the memory limits, then the host's drive's pace and only one without them |
| `paced` | at the game's pace, 20 to 25 ms, 1% lost |
| `desync` | the guest's game changed at one frame: both stop at that frame and name the part |
| `leave`, `lost` | the guest stops (in a mission, in a load), or is killed: the host reads so, is in the menu alone and plays on, the own card back and never written |
| `mouse` | a player with a keyboard and a mouse against one with a pad, and two of them |
| `refuse` | another build; another version |
| `pause`, `quit`, `again`, `unplugged` | each by either player, in both modes: the other reads it, both games do the same, and one machine with those pads and `--match-rules` too |
| `volume` | each player's at 0 is silence for them alone |
| `menus` | the guest presses everything: the game is the one in which nobody does |
| `rtc`, `rtc-mixed` | `match`, `link` (Precinct Assault) and `mixed` over WebRTC |
| `room` | no server's address, a wrong one, one that goes; no code; two guests, a third, a second host; a guest who comes after the host has waited for longer than 10 seconds |
| `unreached` | the other found but not reached: both read so, and not before there is one; another who comes can play |

`make VERSION=<v> web-test` (its part `net`) has a native host with a guest in
the page, the other way round, two pages by the host's link (each browser's own
address given openly, so that it doesn't need the machine's multicast DNS),
two that can't reach each other, and the page's
words, Leave and errors.

The checks from `leave` down were seen to fail with what they check broken in
the port or the page, but for the page's "a server that isn't there".

Tried by hand: two programs on one machine, meeting over `wss://` at
netplay.doridian.net. Not tested: two machines, a real network, whether STUN
finds the way between two homes, TURN servers, the link at a real
connection's worst at the game's own pace, big stretches of a match as people
play it, other missions than each mode's first and the demos'.

The test `net` (`make port-test`, CI) does the session and the link without
the game.
