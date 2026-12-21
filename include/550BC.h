/* 550BC: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_550BC_H
#define OBJ_550BC_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"

/* (3D084's func_8004ED18, for each actor with a model.) */
void func_80065834(UnkStruct_8002AD58 *actor, s32 arg1, s32 arg2, s32 arg3);
/* (2B10C's func_8003C2A4 adds it to a place's unk4.) */
s32 func_80066F78(UnkStruct_80044610 *arg0, UnkStruct_80044610 *normal, s32 *kind, UnkStruct_8002AD58 **on);
/* Where a place (z, x) is on the map 48F14's func_8005AB8C draws, into *x
   and *y. */
void func_800694C8(s32 *x, s32 *y, s32 posZ, s32 posX);
/* (41EA0's func_80055EE8: between two places, 0, or a value with flags.) */
s32 func_800684AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out, s32 arg3, s32 arg4);
/* Where player arg0 is, into *out (2FD70's func_8003FF7C). */
void func_80069580(s32 arg0, UnkStruct_80044610 *out);
/* (3D084's func_8004D6D4, before the mission's first actor.) */
void func_800695A8(void);
/* Given a position (three words, 39C00's func_80049C38). */
s32 func_80067684(UnkStruct_80044610 *pos, s32 arg1);
/* The height of the ground at pos, or of what is there (228E4's
   func_800324E0). */
s32 func_80069A38(UnkStruct_80044610 *pos);

/* (14FA8's, for each player as it is drawn.) */
void func_8006680C(UnkStruct_80047088 *actor, UnkStruct_80044610 *pos);
void func_80066C9C(s32 player, UnkStruct_80047088 *actor);
void func_80066E98(s32 player, UnkStruct_80047088 *actor);

#endif /* OBJ_550BC_H */
