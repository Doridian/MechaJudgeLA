/* 550BC: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_550BC_H
#define OBJ_550BC_H

#include "common.h"
#include "51FD8.h"
#include "5491C.h"
#include "5CCC4.h"
#include "game/object.h"
#include "game/player.h"

/* An actor's mark on a player's map, from and to the corners it shows
   (3D084's func_8004ED18, for each actor with a model). */
void func_80065834(UnkStruct_8002AD58 *actor, UnkStruct_800A3190 *from, UnkStruct_800A3190 *to, s32 player);
/* A place on the screen, a half each. */
typedef union UnkStruct_80065CA8 {
    struct {
        s16 unk0; /* x */
        s16 unk2; /* y */
    } unk0;
    s32 unk1;
} UnkStruct_80065CA8;
SIZE_CHECK(UnkStruct_80065CA8, 4);

/* A cell of a tile on that map, its corner at (z, x) of the screen's. */
void func_80065CA8(UnkStruct_8006429C *tile, s32 cell, s32 z, s32 x);
/* A player's map, with pos in the middle. */
void func_8006680C(UnkStruct_80047088 *actor, UnkStruct_80044610 *pos);
/* The height of the ground under a place (0: none): its normal, what it is
   (the tile's unk370) and the actor that is there, each unless NULL. */
s32 func_80066F78(UnkStruct_80044610 *pos, UnkStruct_80044610 *up, s32 *kind, UnkStruct_8002AD58 **on);

/* A place over the ground's map: z, x, the height. */
typedef struct UnkStruct_800A2600 {
    s32 unk0; /* z */
    s32 unk4; /* x */
    s32 unk8; /* the height */
} UnkStruct_800A2600;
SIZE_CHECK(UnkStruct_800A2600, 0xC);

/* Whether the ground is between two places in one cell (floors: its
   triangles too): 0, or what it is (the tile's unk370) << 8 and which side
   of the cell (1 to 4) or 5, a triangle; where into out and height. */
s32 func_80067914(UnkStruct_800A2600 *from, UnkStruct_800A2600 *to, UnkStruct_80044610 *out, s32 *height, s32 floors);
/* The same between two places anywhere, the cells of the line one after the
   other. */
s32 func_800684AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out, s32 *height, s32 floors);

/* Where player arg0 looks, into *out (2FD70's func_8003FF7C). */
void func_80069580(u32 player, UnkStruct_80044610 *out);
/* The ground's height at a place: 0, 1 or 2: from the lowest up; -1: the
   highest; -2: the lowest; -3: 0, as where there is none. */
s32 func_80067684(UnkStruct_80044610 *pos, s32 which);
/* Which way round three places on the screen are: 1, not towards us (the
   GTE's NCLIP, handwritten). */
s32 func_800648BC(s32 a, s32 b, s32 c);
void func_800648E8(UnkStruct_8009FA08 *verts, u32 poly, UnkStruct_800648E8 *coords, u32 cell);
void func_80065134(UnkStruct_8006429C *tile, UnkStruct_8009FA08 *verts, s32 z, s32 x, u32 first);
void func_800654F8(u32 effect);
void func_8006531C(s32 z, s32 x, UnkStruct_80064460 *tiles);
s32 func_80065744(s32 speed);
s32 func_800665E8(UnkStruct_80044610 *pos, s32 margin);
void func_80066684(UnkStruct_800426A8 *obj, UnkStruct_800A3190 *from, s32 sizez, s32 sizex);
void func_80066C9C(s32 player, UnkStruct_80047088 *actor);
void func_80066E98(s32 player, UnkStruct_80047088 *actor);
s32 func_80067480(s8 *points, u32 kind, s32 z, s32 x, s32 *out);
s32 func_8006943C(UnkStruct_80044610 *pos);
void func_800694C8(s32 *outz, s32 *outx, s32 z, s32 x);
void func_800695A8(void);
/* The height of the ground at pos, or of what is there (228E4's
   func_800324E0). */
s32 func_80069A38(UnkStruct_80044610 *pos);

/* (14FA8's, for each player as it is drawn.) */
void func_8006680C(UnkStruct_80047088 *actor, UnkStruct_80044610 *pos);
void func_80066C9C(s32 player, UnkStruct_80047088 *actor);
void func_80066E98(s32 player, UnkStruct_80047088 *actor);

#endif /* OBJ_550BC_H */
