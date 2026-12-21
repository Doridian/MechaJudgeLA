/* 5A31C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_5A31C_H
#define OBJ_5A31C_H

#include "common.h"
#include "game/player.h"

/* Given a text of a mission's tEXT chunk (39C00's func_80049564), and the
   actor it is about or NULL (3D084's func_8004D958). */
s32 func_80069D68(u8 *arg0, s32 arg1, s32 arg2, UnkStruct_8002AD58 *actor);
/* (48F14's func_80060A0C.) */
void func_8006BDFC(UnkStruct_80047088 *obj, s32 arg1);
/* (48F14's func_80058714, for each of the player's three weapons: arg1.) */
void func_8006BE90(UnkStruct_80047088 *obj, s32 arg1, s32 arg2, s32 arg3);
void func_8006C080(UnkStruct_80047088 *obj);
/* (48F14's func_800588D4, each frame.) */
void func_8006C3E0(UnkStruct_80047088 *obj, s32 dt);

#endif /* OBJ_5A31C_H */
