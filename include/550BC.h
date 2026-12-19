/* 550BC: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_550BC_H
#define OBJ_550BC_H

#include "common.h"
#include "game/object.h"

/* (3D084's func_8004ED18, for each actor with a model.) */
void func_80065834(UnkStruct_8003BA50 *actor, s32 arg1, s32 arg2, s32 arg3);
/* (2B10C's func_8003C2A4 adds it to a place's unk4.) */
s32 func_80066F78(UnkStruct_80044610 *arg0, s32 arg1, s32 arg2, s32 arg3);
/* Given a position (three words, 39C00's func_80049C38). */
s32 func_80067684(s32 *pos, s32 arg1);

#endif /* OBJ_550BC_H */
