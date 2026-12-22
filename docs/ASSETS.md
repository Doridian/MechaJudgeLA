# The assets

What is on the three discs, which code reads it, and the tools that make
it readable and back. The disc itself (its directories, sectors, and how
files move) is in docs/LAYOUT.md, "The disc".

```
make VERSION=<v> assets    # assets/disc/files/ into assets/game/, to read and change
make VERSION=<v>           # the disc, from then on with what assets/game/ makes
make VERSION=<v> CHECK=0   # the same without the sha1s, for a changed disc or executable
make VERSION=<v> views     # the models and the ground as .obj, pictures as .png
make assets-check          # every file there and back, byte for byte, all three discs
make movies-check          # every movie of the three discs decodes
make VERSION=<v> demo-check # the demo recordings played on the emulator's pads
```

`make selftest` has the converters' tests that need no disc. Everything
these write is the game's data and stays out of git (`assets/`, `build/`).

`make clean`, `make extract` and `make assets` delete `assets/game/`. If
anything there was changed, added or taken out since it was extracted
(`assets/game/.extracted` has every file's SHA-1), they stop, name the files
and delete nothing: copy them to another place, then `FORCE=1` deletes them
(`make clean FORCE=1`). `tools/edited.py` does this.

## The files

us and de have 69 files, eu 137 (French copies in directories of their
own). The game's own names are in 67EB8.c's and 670C4.c's tables.

| files | us, de | eu | what | read by |
| --- | ---: | ---: | --- | --- |
| `SYSTEM.CNF` | 1 | 1 | which executable to start | the BIOS |
| `SLUS_007.39`, `SLES_014.49`, `SLES_014.82` | 1 | 1 | the executable | the BIOS |
| `DUMMY.DAT` | 1 | 1 | 27,648,000 bytes | nothing names it |
| `EA_LOGO.FSV` | 1 | 1 | a movie, 320 by 224 | 670C4.c (`Ea_logo.fsv`), 74FE0.c |
| `MOVIES/*.WVE` | 25 | 25 + 25 | movies | 670C4.c and 67EB8.c by name, 74FE0.c, 78EC8.c |
| `CW/*.MIS`, `PA/*.MIS` | 10 + 5 | 20 + 10 | missions (Crime War, Precinct Assault); `CW/FE.MIS` the front end's menus | 190BC.c, then 14FA8.c's func_80024EC8 |
| `CW/*.LSC`, `PA/*.LSC` | 11 + 10 | 22 + 20 | loading screens; `ALEGAL`, eu's `ALANG` | 14FA8.c's func_80025370, by 67EB8.c's table |
| `CW/*.DEM`, `PA/*.DEM` | 2 + 2 | 4 + 4 | demos' recordings | 48F14.c's func_80059BFC |
| `CW/XLATBANK.{VKH,VKB,SPX}` | | 3 | the language menu's sounds | 670C4.c (eu) |

A movie `BRF<x>` is mission `<x>`'s briefing, `PO<x>` the one after it
(67EB8.c's table gives both). `<x>LD.LSC` loads mission `<x>`; `<x>PO.LSC`
is there for the five of `PA`. A demo is `<mission>_<A or B: one player or
two><number>.DEM`. The table's row `e3` names two movies (`brfe3.wve`,
`poe3.wve`) that are on none of the discs.

eu takes `CWF`, `PAF` and `MOVIESF` instead when French is chosen
(670C4.c's `D_800A0188_eu == 3`).

### Between the versions

Compared file by file, and the missions by what is in them:

- **us and eu (English)**: every file is the same but `M3B.MIS` (four actors
  more in eu, `Cact` 476 to 479, and its texts), `ALEGAL.LSC`, the demos,
  `SYSTEM.CNF` and the executable. Even `FE.MIS` is the same: it has all
  three languages' texts on every disc but de's, which has German's alone.
- **de**: `DUMMY.DAT`, the logo, the demos and `PA`'s five movies are us's.
  Every mission has its own speeches; some have other textures (`Cbmp`),
  texts, functions, fonts and sounds. The same four actors as eu, and three
  whose records differ (`LAX2` 14, `M4A1` 370 and 652). Its own loading
  screens and the other 20 movies.
- **eu's French**: its own speeches, fonts, texts and loading screens, 20
  movies of the 25; the models, the ground and the actors are the English
  ones.

What each kind of file is made of is the same in all three.

## assets/game/

Each file with a converter becomes a directory of its name:
`assets/game/CW/M1A1.MIS/`, `assets/game/CW/M1A1LD.LSC/`
(`tools/assets.py`). `make` makes the changed ones again, into
`build/<v>-assets/`, and builds the disc with them; the disc's directories
follow (docs/LAYOUT.md, "Files that move").

- **A record's fields are the game's structs.** `tools/cstruct.py` reads
  include/'s headers and lays a struct over the bytes, so each is defined
  once, in the C. The YAML has the C's field names. When a field is named or
  typed in the C, extract again: files extracted with the old names don't
  build (the message says so).
- **What isn't understood is hex**, and so is a chunk whose struct isn't in
  include/ yet, or one that doesn't come back the same: each is made again
  and compared as it is extracted. `make assets` says how many are left.
- Pointers are 0 or offsets, as the file has them.

An edited disc was played in the emulator (us): the menus' "Crime War"
made longer in `FE.MIS`, the textures' palettes changed in every `CW`
mission, a pattern painted on the loading screens. All show.

## Missions

`tools/mission.py` (the container) and `tools/mission_files.py` (what is in
it). 190BC.c streams a mission in buffers of 0x6000 bytes. Each buffer has
whole chunks: a tag (four letters, byte-swapped), the size with this header,
the data. In order:

- `CTRL`: the sizes of the music, the speeches and the mission's own part.
- The mission's own files, each a `SHOC` chunk with `SHDR` and then `SHOC`
  chunks with `SDAT`, 0x1000 bytes at most. The header has the file's kind
  (four letters), number, size, three texts by their place in the `RPNS`
  file, and two more of its own.
- The speeches, each from a new buffer: `SWVR` (`FILE` and the name), then
  the sound, one or two `VAGB` chunks, and for some a `CANM` chunk of small
  pictures before each.
- The music, the same with a `VAGM` chunk a buffer: 0x2FC0 bytes of the one
  side, then of the other.
- `FILL` wherever the next chunk doesn't fit. A chunk that fits is never put
  off, so all of this can be made again.

What a `FILL` holds is whatever the tool that made the discs had in memory,
up to 1.5 MB a mission. It is kept (`fills.bin`) and put back where there is
still the same room, or the disc wouldn't come back; zeros do as well for the
game.

`mission.yaml` lists the files in their order, with the texts they use
(`refs`: numbers in the `RPNS` file's list; `own`: two of their own), then
the speeches and the music. A file is `<kind>/<number>.yaml` (`.png`,
`.wav`), or for the small ones an entry of `<kind>.yaml`. `SHDR`'s `unk14`
is always the same for a kind, and is only written where it isn't.

### A mission's files

By kind; the counts are over the 60 missions of the three discs. 14FA8.c's
func_80024EC8 gives each to its reader.

| kind | files | what | reader | as |
| --- | ---: | --- | --- | --- |
| `RPNS` | 60 | texts, code for a small stack machine | 3D084.c func_8004D924, run by 5A31C.c func_80069D68 | words (below) |
| `Cact` | 24,076 | an actor: `tACT` its record, `aRSL` the files it uses | 3D084.c func_8004D6D4 | the record's struct by its kind |
| `Csac` | 4,172 | an actor made again and again: also `tSAC` | 48F14.c func_80060E74 | the same |
| `Csfx` | 112 | records (`tACT`) alone | 2B10C.c func_8003C110 | the same |
| `Cobj` | 4,652 | a model | 361C.c func_80013550, func_800131A0 | below |
| `Ctil` | 2,864 | a tile of the ground: `Sect`, `ScTA`, `SLFX` | 51FD8.c func_800639D4 | below |
| `Cptc` | 56 | the ground's map: `GRDB`, a tile's number each | 51FD8.c func_80063DC8 | rows of numbers |
| `Cbmp` | 560 | a texture page: `CCB `, `PDAT`, `PLUT` | 51FD8.c func_80063C5C, A16C.c func_8001996C | 256-colour PNG |
| `Cnet` | 688 | ways for the actors: `ODtN` | 3F8F0.c func_800511E4 | its nodes |
| `Cfun` | 56 | what runs as the mission goes on: `tFUN`, `tEXT` | 39C00.c func_80049420 | condition and action, as words |
| `Cdcs` | 52 | `Cdcs` | 39C00.c func_80049734 | its entries |
| `Cpyr` | 56 | effects' pictures: `PYDT`, `PYPL`, `PIX4` | 48F14.c func_8005A414 | strips, palettes, 16-grey PNG |
| `Cfnt` | 68 | a font | 3803C.c func_80048A14 | characters, 16-grey PNG |
| `Cvkh` | 956 | a bank of sounds: its instruments | 13B14.c func_80023930, 119FC.c | groups of instruments |
| `Cvkb` | 956 | its samples | the same | WAV files |
| `Cshd` | 116 | which sounds a number plays | 13B14.c func_80023528, 356F8.c func_80047344 | lists |
| `Ctos` | 56 | where each speech is: `tTOS` | 190BC.c func_80029E20 | the speeches' names |
| `Cctr` | 120 | how far the loading is (0, 1: it starts) | 14FA8.c | five numbers |
| `Ctrs` | 8 | the game's texts, by number | 78EC8.c func_800899A4 | number: text |
| `Cmdc` | 60 | a menu background | 67EB8.c func_8008263C | PNG and packed picture |
| `Ctin` | 4 | the menus' pictures in the texture pages | 67EB8.c func_800825AC | page, u, v, w, h, colours |
| `Ctdt` | 4 | those pages | 67EB8.c func_800824CC | PNG, 16 bits a pixel |
| `Cmic` | 4 | the memory card's three icons | 67EB8.c func_80082358 | 16-colour PNG |

The last five are only in `FE.MIS`. A kind and number are a file's name:
only `Csfx` and `Cshd` have the same one twice (`Cshd 1-2.yaml`), before and
after the first `Cctr`.

**The actors' records** start with the actor's number and its kind; which
struct a kind's is comes from the function that makes that actor
(`RECORDS` in mission_files.py). Every kind on the discs has one. Some kinds'
records are shorter than the struct they share: `size` says how long.

**Texts** are lists of words, as `5 G@ 3 >= 0 60 T!`: global 5's value, at
least 3, and 60 into timer 0. `tools/rpn.py` has all the words, from
func_80069D68.

**Models** are chunks, a list in the YAML: `4DGI` the model
(UnkStruct_8003CDAC), `4DVL` and `4DNL` the points and normals, a chunk a
frame, `3DRL` sizes a frame, `3DRF` which of these each frame has, `3DQL`
the faces, `3DTL` the faces' colours and textures, `3DBB` boxes, `3DHY` and
`3DMI` groups of faces that move and their values, `AnmD` animations, `3DHS`
points that are asked for by number, `3DTA` textures that change, `3DAL`
colours that change. A face's second byte says what it is: 3 and 4 are a
triangle and a quad; 5 to 8 a square, a rectangle, a line and a disc
(4214.c's func_80015B68).

**Tiles** are 16 by 16 cells of 17 by 17 points with three heights each.
A cell's polygons are in `unk5D0`, from the place `unk3CC` says: bits 1 to
10 the first texture coordinate, 15 to 21 which corners (550BC's
`D_8009AFE8`), 22 to 31 the look, the last with bit 0 set.

**Banks**: an instrument's `sample` is the number of its WAV. Samples can
have any length; the instruments follow. A WAV's rate is its first
instrument's pitch, for listening: the game goes by the instrument's.

## Sound

`tools/vag.py`. The PlayStation's ADPCM: 16 bytes for 28 samples. A WAV
made here has an extra chunk (`vagh`) with each block's first two bytes. With
it, samples that weren't changed encode to the original's bytes; blocks that
were changed, and WAVs without it, are encoded anew. The speeches are 11025
Hz mono, the music 14260 Hz stereo (13B14.c).

A WAV with another length than it had loses its loops: the flags are then
none but the last block's.

## Pictures

`tools/images.py`. A PNG with a palette has the file's pixels and palette as
they are: keep it an indexed one. The alpha of a colour is 0 where the game
draws nothing, 128 where the GPU mixes it, else 255.

`tools/mdec.py` does the ones packed for the MDEC: the loading screens
(`.LSC`: two halves of 160 by 256), the menus' backgrounds. The packed
picture is kept beside the PNG (`.bs`) and used as long as the PNG is what it
unpacks to. A changed PNG is packed anew, as fine as fits in the bytes there
were. The codes are MPEG-1's (table B.14), as Sony's libpress has them.
Packing what was unpacked gives the original's bytes for all 168 halves of
loading screens. The pictures that go with a speech (`speech/<name>.canm`)
are kept packed.

## Demos

`demo.yaml`: UnkStruct_80059BFC (the players, the weapons), each player's
runs of frames with the same buttons held (`[20, UP SQUARE]`, `-` for none),
and how long each frame took (runs too), in the clock's units
(`D_8009FA60`). The names are the pad's buttons: the game has them as bits of
its own in `D_8009F7C0`'s upper half (41EA0.c). Hex is for bits that are no
button's. While a demo plays, both come from here and not from the pads and
the clock (48F14.c's func_80059DB8).

`make demo-check` (`tools/demo_play.py`) plays the recordings on the
emulator's pads instead, the game told that no demo is on while it reads
them. Every frame's length, clock and buttons, both random generators and
the players' places, headings and health are compared with the attract
loop's. All four recordings of all three discs give the same game to their
last frame.

The buttons alone aren't enough, so a recording can't be a script in
`tools/inputs/`:

- **The frames' lengths.** The game moves everything by how long the last
  frame took, which on a pad's game is what the machine needed. With only the
  buttons (`--mode pads`) the games part from the 2nd frame.
  `$PSX_RUN_PLAY` (`tools/src/psx_run.c`) follows the game's frames, not
  the vertical blanks, and puts the recorded length on the game's clock.
- **The camera.** In a demo the view is one picked at random (41EA0.c's
  func_80056994), and what is drawn takes from the random generators. With
  the player's own view (`--mode own`) the players of us's one-player demos
  still go the same way, but the generators, and in M2C_A1 the health, don't
  stay the same.

A recording that is longer changes the game too: docs/LAYOUT.md, "Test beds".

## Movies

`tools/movie.py`: a decoder to check with; movies stay as they are on the
disc. Chunks with big-endian tags and sizes: `VLC0`, what the codes mean in
this movie (the same 224 codes, in another order); `au00` and at the end
`au01`, sound, stereo ADPCM without its flags' bytes, 22050 Hz; `MDEC`,
pictures, 15 a second, 256 by 144 or 320 by 192. `make movies-check` decodes
all 103: every picture's codes end where the picture does, the pictures' and
the sounds' numbers go on without a gap, and both are as long.

## Views

`make views` writes `build/<v>-views/` from `assets/game/` (one way,
`tools/views.py`): for each mission every model as `.obj` in its first frame,
the whole ground as `ground.obj`, the texture pages they use, the pictures
that go with the speeches, and the front end's 83 pictures. The lights on
models and ground aren't in them. The ground needs the game built (its table
of corners is the executable's).

## The executable's texts

They stay C, each language's under its `#if`, and nothing is extracted: a
second copy would only have to be kept the same. To translate one, change it
in `src/` and build with `CHECK=0`. It can be longer: the sections after it
move, and the disc's files if the executable needs more sectors (tried in us:
the pause menu's "Continue" made longer shows in the game). Only data that
`asm/` refers into can't change its size, and the build says so.

| file | texts |
| --- | --- |
| `src/14FA8.c` | the results, the pause menu, the prompts (eu: English and French) |
| `src/3803C.c` | the cameras' names |
| `src/67EB8.c` | the letters for entering a name, the saves' names; the tables of missions and files |
| `src/670C4.c`, `src/48F14.c` | paths and names of files |

The other menus' texts are the disc's, in `FE.MIS` (`Ctrs`).

## What is left

- In records, many fields have no names yet: those are the C's to find.
