/* 5CCC4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_5CCC4_H
#define OBJ_5CCC4_H

#include "common.h"
#include "game/object.h"

/* What func_8006C84C makes (0x1C bytes, of its first argument's size and
   its second's): the part known. */
typedef struct UnkStruct_8006C84C {
    u8 unk0[0x18];
    u8 unk18; /* flags: 1, 4 (48F14's func_8005D060) */
    u8 unk19[3];
} UnkStruct_8006C84C;
SIZE_CHECK(UnkStruct_8006C84C, 0x1C); /* (the part known) */

/* (41EA0's func_80055E10, by the player's buttons: 0 to 2.) */
void func_8006BA50(struct UnkStruct_80047088 *obj, s32 arg1);
void func_8006C34C(struct UnkStruct_80047088 *obj, s32 arg1);
void func_8006C488(UnkStruct_8002AD58 *actor);
UnkStruct_8006C84C *func_8006C84C(s32 arg0, s32 arg1);
void func_8006CA68(UnkStruct_8006C84C *arg0);
/* (48F14's func_8005DFF0: a size and a colour) */
void func_8006CB58(UnkStruct_8006C84C *arg0, UnkStruct_8009AA38 *m, s32 size, s32 arg3, s32 arg4, s32 arg5, s32 r,
                   s32 g, s32 b);
void func_8006D770(UnkStruct_8003C14C *list, s32 arg1);
/* The handler of 5F2F0's kind 0x5C (its func_8006EB80). */
s32 func_8006E814(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8006E988(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos);

#endif /* OBJ_5CCC4_H */
