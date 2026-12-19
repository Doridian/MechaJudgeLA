/* 5A31C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_5A31C_H
#define OBJ_5A31C_H

#include "common.h"
#include "game/player.h"

/* Given a text of a mission's tEXT chunk (39C00's func_80049564), and the
   actor it is about or NULL (3D084's func_8004D958). */
s32 func_80069D68(u8 *arg0, s32 arg1, s32 arg2, UnkStruct_8003BA50 *actor);
void func_8006C080(UnkStruct_80047088 *obj);

#endif /* OBJ_5A31C_H */
