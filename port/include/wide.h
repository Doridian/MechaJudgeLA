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

/* The primitives from here on are the HUD's (1): in the wide picture those
   in the left half move to its left edge, the others to its right edge; or
   not any more (0). */
void port_wide_hud(s32 on);

/* A874's func_8001B4A8, as it draws a list: the wide view, if there is one,
   drawn first, sorted by the depths `lo` and `shift` it sorted its own by. */
void port_wide_draw(s32 lo, s32 shift);

/* A874's: the first primitives of the frame being built (they are in the
   wide view too). */
void port_prims_first(union UnkStruct_8009F9F0 **p34, union UnkStruct_8009FA90 **p1C);

#endif /* WIDE_H */
