/* 41EA0: the players' objects (game/player.h): what other objects use of
   it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_41EA0_H
#define OBJ_41EA0_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"

/* An actor of the player's (its unkB4; 48F14's func_8005908C passes it to
   func_80057E40): the part known. */
typedef struct UnkStruct_80052D7C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x14];
    UnkStruct_80047088 *unkB4; /* the player */
} UnkStruct_80052D7C;
SIZE_CHECK(UnkStruct_80052D7C, 0xB8); /* (the part known) */

/* An entry of D_8009AD08 (func_8005678C), 0x14 bytes. */
typedef struct UnkStruct_8009AD08 {
    s16 unk0; /* an angle, from the player's unkB0 */
    s16 unk2; /* another */
    s32 unk4; /* a distance */
    UnkStruct_80044610 unk8;
} UnkStruct_8009AD08;
SIZE_CHECK(UnkStruct_8009AD08, 0x14);

extern UnkStruct_8009AD08 D_8009AD08[]; /* (in 4214's .data; its owner not known) */

/* (A common in 4214's .bss that only 41EA0 uses.) */
extern u8 D_800A2290[2][8]; /* per player, eight random values from 7 to 14 (func_80056924) */

void func_80051AC8(UnkStruct_80047088 *obj, s32 arg1);
void func_80051C50(UnkStruct_80047088 *obj, s32 rx, UnkStruct_80044610 *pos, UnkStruct_800188D0 *m);
void func_80052960(UnkStruct_8003CF6C *model, UnkStruct_8009AA38 *a, UnkStruct_8009AA38 *b);
void func_80052D7C(UnkStruct_80052D7C *obj);
void func_800536B4(s32 *arg0, s32 *arg1);
void func_80053730(UnkStruct_80047088 *obj);
void func_80055E10(UnkStruct_80047088 *obj);
s32 func_80055EE8(UnkStruct_80044610 *from, UnkStruct_80044610 *to);
s32 func_8005605C(s32 from, s32 to, s32 n);
void func_8005612C(UnkStruct_80044610 *pos, s16 heading, s32 angle, s16 arg3, s32 arg4, UnkStruct_80044610 *arg5,
                   UnkStruct_80044610 *out, s32 arg7, s32 arg8);
void func_8005678C(UnkStruct_80047088 *obj, s32 index, UnkStruct_80044610 *out, s32 arg3);
s32 func_80056870(UnkStruct_80047088 *obj);
void func_80056924(void);
u8 func_80056994(UnkStruct_800471C4 *arg0, s32 dt);
void func_80057358(UnkStruct_80047088 *obj, s32 arg1);
void func_8005780C(u32 buttons, UnkStruct_8005780C *action);

#endif /* OBJ_41EA0_H */
