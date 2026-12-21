/* 1ADB4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_1ADB4_H
#define OBJ_1ADB4_H

#include "common.h"
#include "game/object.h"
#include "30BD0.h"
#include "3D084.h"

void func_8002A5B4(UnkStruct_8002AD58 *arg0, s32 index);
void func_8002A5F4(UnkStruct_8002AD58 *obj, UnkStruct_8004D444 *def);
s32 func_8002A810(UnkStruct_8002AD58 *obj, u8 arg1, u8 arg2);
s32 func_8002A940(UnkStruct_8002AD58 *obj, UnkStruct_800410BC *msg);
s32 func_8002AA1C(s32 msg, UnkStruct_8002AD58 *obj, UnkStruct_8002AD58 *hit);
s32 func_8002AB8C(UnkStruct_8002AD58 *obj, u32 what);
s32 func_8002ACB4(UnkStruct_8002AD58 *obj, u8 arg1);
/* The actors' default handler (a kind's handler passes it what it doesn't
   handle): message 1, the base's size; 2, func_8002A5F4. */
s32 func_8002AD58(s32 msg, UnkStruct_8002AD58 *obj, uintptr_t arg2, s32 arg3);
/* The handler of the actors of kind `kind` (48F14's func_80060E74 makes
   it an UnkStruct_8004D444's). */
s32 (*func_8002AE54(u8 kind))(s32, UnkStruct_8002AD58 *, uintptr_t, s32);
/* (3D084's func_8004DC64, for message 0x7C.) */
void func_80031BEC(s32 key, s32 what, s32 arg);

void func_80031690(UnkStruct_8002AD58 *obj);

#endif /* OBJ_1ADB4_H */
