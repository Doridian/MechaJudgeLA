/* 41EA0: the players' objects (game/player.h): what other objects use of
   it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_41EA0_H
#define OBJ_41EA0_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"

/* The two players' button actions (func_8005780C): the part known. */
typedef struct UnkStruct_8005780C {
    u32 unk0; /* the buttons */
    s32 unk4; /* 0: just pressed again, 1: just released, 2: up, 3: held */
} UnkStruct_8005780C;
SIZE_CHECK(UnkStruct_8005780C, 8); /* (the part known) */

/* (A common in 4214's .bss that only 41EA0 uses.) */
extern u8 D_800A2290[2][8]; /* per player, eight random values from 7 to 14 (func_80056924) */

void func_80051AC8(UnkStruct_80047088 *obj, s32 arg1);
void func_80051C50(UnkStruct_80047088 *obj, s32 rx, UnkStruct_80044610 *pos, UnkStruct_800188D0 *m);
void func_800536B4(s32 *arg0, s32 *arg1);
void func_80053730(UnkStruct_80047088 *obj);
void func_80056924(void);
u8 func_80056994(UnkStruct_800471C4 *arg0, s32 dt);
void func_80057358(UnkStruct_80047088 *obj, s32 arg1);
void func_8005780C(u32 buttons, UnkStruct_8005780C *action);

#endif /* OBJ_41EA0_H */
