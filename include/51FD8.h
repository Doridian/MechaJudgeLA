/* 51FD8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_51FD8_H
#define OBJ_51FD8_H

#include "common.h"
#include "game/object.h"

/* Adds an actor and a byte to a table of 0x18 (D_800A31A0, D_8009F838 of
   them): 0 when it is full (30BD0's func_80041488, func_80041C6C). */
s32 func_8006314C(UnkStruct_8002AD58 *obj, u8 arg1);
/* Takes the actor out of that table (message 5 of 30BD0's kinds). */
void func_80063194(UnkStruct_8002AD58 *obj);

extern u32 D_800A8E80[10]; /* the ground's textures: CLUT << 16 | texture page (func_80063C5C) */

#endif /* OBJ_51FD8_H */
