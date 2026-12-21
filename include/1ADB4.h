/* 1ADB4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_1ADB4_H
#define OBJ_1ADB4_H

#include "common.h"
#include "game/object.h"
#include "A16C.h"

void func_8002A5B4(UnkStruct_8002AD58 *arg0, s32 index);
/* (48F14's func_80058D78: whether the actor goes.) */
s32 func_8002A810(UnkStruct_8002AD58 *actor, s32 arg1, s32 arg2);
/* (Draws the actor's model, with 4214's func_80017508: whether it shows.) */
s32 func_8002ACB4(UnkStruct_8002AD58 *actor, u8 arg1);
/* The actors' default handler (a kind's handler passes it what it doesn't
   handle): message 1, the base's size; 2, func_8002A5F4. */
s32 func_8002AD58(s32 msg, UnkStruct_8002AD58 *obj, uintptr_t arg2, s32 arg3);
/* The handler of the actors of kind `kind` (48F14's func_80060E74 makes
   it an UnkStruct_8004D444's). */
s32 (*func_8002AE54(u8 kind))(s32, UnkStruct_8002AD58 *, uintptr_t, s32);
/* The loader of the tACT records of kind 0x5F (3D084's func_8004D6D4). */
void func_800319D4(UnkStruct_80019C38 *entry);
/* (3D084's func_8004DC64, for message 0x7C.) */
void func_80031BEC(s32 key, s32 what, s32 arg);

#endif /* OBJ_1ADB4_H */
