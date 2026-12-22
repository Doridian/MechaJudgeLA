/* MechaJudgeLA: the pictures between the game's frames (--interpolate;
   port/host/interp.c; docs/PORT.md, "Pictures between the frames"): what the
   game's C, the stand-ins and the host tell it.  Nothing here gives the game
   anything back, and all of it is nothing while port_interp is 0. */
#ifndef INTERP_H
#define INTERP_H

#include "common.h"

/* whether the game's projections are kept (common.h's too) */
extern s32 port_interp;

/* The handwritten functions': n vertices are about to be projected, from
   `in`.  still: they are the ground's, which doesn't move in the world. */
void port_interp_points(const void *in, s32 n, s32 still);
/* the heap's and the pools': a block is somebody's from now on, whoever had
   it in the last frame */
void port_interp_born(const void *block, s32 size);
/* the picture shown now stays for `blanks` vertical blanks (1 where nobody
   says): the way to the next one, which the game draws at once, is spread over
   them */
void port_interp_span(s32 blanks);
/* wide.c's: the primitives of the view it built, both buffers */
void port_wide_prims(const char *from[2], const char *to[2]);

#endif /* INTERP_H */
