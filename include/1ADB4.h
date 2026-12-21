/* 1ADB4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_1ADB4_H
#define OBJ_1ADB4_H

#include "common.h"
#include "game/object.h"

/* An actor of kind 0x10 (its handler func_8003015C: func_8002AE54): the
   part known. */
typedef struct UnkStruct_8003015C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x28];
    s32 unkC8; /* flags: 0x20000 (228E4's func_80035184 finds it), 0x2000000 */
} UnkStruct_8003015C;
SIZE_CHECK(UnkStruct_8003015C, 0xCC); /* (the part known) */

/* An actor of kinds 0xE and 0x26 (their handler func_8003151C): the part
   known. */
typedef struct UnkStruct_8003151C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0; /* flags: 8, 228E4's shots pass it */
    u8 unkA1[3];
} UnkStruct_8003151C;
SIZE_CHECK(UnkStruct_8003151C, 0xA4); /* (the part known) */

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
/* (3D084's func_8004DC64, for message 0x7C.) */
void func_80031BEC(s32 key, s32 what, s32 arg);

#endif /* OBJ_1ADB4_H */
