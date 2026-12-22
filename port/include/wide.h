/* MechaJudgeLA: the wide picture's hooks in the game's C (port/host/wide.c;
   docs/PORT.md, "Widescreen").

   The game builds and draws its 4:3 view as it always does.  For a wide
   picture one player's view is built a second time, before that, by the
   same functions: port_wide_begin() keeps every variable of the game's and
   its heap, gives the primitives buffers of their own, and sets port_wide,
   by which the tests of what shows let the sides through; port_wide_end()
   gives everything back.  So nothing the wide view does or makes can reach
   the game. */
#ifndef WIDE_H
#define WIDE_H

#include "common.h"

/* The columns past each side of the 320 while the wide view is built, else
   0 (so wherever it is added, the game's own view is what it was). */
extern s32 port_wide; /* (common.h's too) */

/* Whether the view about to be drawn is to be built for the wide picture
   too: if so everything is kept, until port_wide_end(). */
s32 port_wide_begin(void);
void port_wide_end(void);
/* The heap's books (port/standins/game_heap.c), PORT_WIDE_KEPT bytes of them
   that are about to be read or written in the wide view: port_wide_end()
   gives them back as they are now. */
#define PORT_WIDE_KEPT 0x1000
void port_wide_keep(void *page);

/* The same in a game of two for --view: whether player `player`'s half,
   about to be drawn, is to be built over the whole screen (port_full 1);
   wide: past its sides too, else 320 columns, black beside them (the map
   and the menu).  Ends with port_wide_end(). */
s32 port_view_begin(s32 player, s32 wide);

/* The primitives from here on are the HUD's (1): in the wide picture those
   in the left half move to its left edge, the others to its right edge; or
   not any more (0). */
void port_wide_hud(s32 on);

/* A874's func_8001B4A8, as it draws a list: the wide view, if there is one,
   drawn first, sorted by the depths `lo` and `shift` it sorted its own by.
   split: the list is a half of the split screen. */
void port_wide_draw(s32 lo, s32 shift, s32 split);

/* the views built so far, on stderr */
void port_wide_report(void);

/* A874's: the first primitives of the frame being built (they are in the
   wide view too). */
void port_prims_first(union UnkStruct_8009F9F0 **p34, union UnkStruct_8009FA90 **p1C);
/* and how many depths its table has */
s32 port_prims_depths(void);

/* The sound for --view (port/host/ear.c).  The game mixes for both players:
   a sound is as loud as the nearer one hears it, from between the two.  Its
   voices stay so (they are its state); what goes to the SPU for a voice is
   what the view's player hears.  356F8 says where each voice's sound is. */
struct UnkStruct_800A1920;
/* voice `voice` plays a sound at x, z, the listeners being the two at `at`
   and the volume there `volume` (0 to 0x7F); at 0, 0: player `whose`'s own
   (-1: nobody's, so both hear it) */
void port_ear(s32 voice, s32 x, s32 z, s32 whose, const struct UnkStruct_800A1920 *at, s32 volume, s32 stereo);
/* ... or is another's now, or heard by both the same */
void port_ear_none(s32 voice);
/* `volume` and `pan` the game has for the voice, as the view's player hears
   it; 0: as they are */
s32 port_heard(s32 voice, s32 *volume, s32 *pan);
/* (119FC sets a voice's volume and side when it is asked for, and writes
   them to the SPU later: what was asked, and that as it is heard) */
void port_ear_asked(s32 voice, s32 volume, s32 pan);
s32 port_heard_asked(s32 voice, s32 *volume, s32 *pan);
/* while a view is built nothing reaches the SPU (port/spu/libspu.c) */
extern int port_spu_deaf;

#endif /* WIDE_H */
