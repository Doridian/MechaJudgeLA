/* 48F14: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_48F14_H
#define OBJ_48F14_H

#include "common.h"
#include "game/player.h"

/* (3D084's func_8004EDC8, first.) */
void func_8005A9C4(void);
void func_8005AB8C(UnkStruct_80047088 *obj, u8 *arg1, UnkStruct_80044610 *arg2);
/* (3D084's func_8004EDC8, for each actor it shows: its place, a colour of
   3D084's D_800A6F60, 0x5C or 0xC by the player, the top 3 bits of its
   unk23.) */
void func_8005B088(UnkStruct_80044610 *pos, s32 colour, s32 arg2, s32 arg3);
/* (3D084's func_8004D598, for an actor with 0x10000000 in its unk24.) */
void func_80061020(UnkStruct_8003BA50 *actor);

#endif /* OBJ_48F14_H */
