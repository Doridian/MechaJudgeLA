/* 51FD8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_51FD8_H
#define OBJ_51FD8_H

#include "common.h"
#include "psyq/libgte.h"
#include "game/object.h"

typedef struct UnkStruct_800A8DC0_4 {
    s32 unk0; /* its unk8 when it was listed */
    UnkStruct_8002AD58 *unk4;
} UnkStruct_800A8DC0_4;
SIZE_CHECK(UnkStruct_800A8DC0_4, 8);

/* The actors near a player (D_800A8DC0: one per player, in the .bss):
   how many, then each. */
typedef struct UnkStruct_800A8DC0 {
    u8 unk0; /* (41EA0's func_8005220C takes 8 at most) */
    u8 unk1[3];
    UnkStruct_800A8DC0_4 unk4[8];
} UnkStruct_800A8DC0;
SIZE_CHECK(UnkStruct_800A8DC0, 0x44);

extern UnkStruct_800A8DC0 D_800A8DC0[2];

/* Adds an actor and a byte to a table of 0x18 (D_800A31A0, D_8009F838 of
   them): 0 when it is full (30BD0's func_80041488, func_80041C6C). */
s32 func_8006314C(UnkStruct_8002AD58 *obj, u8 arg1);
/* Takes the actor out of that table (message 5 of 30BD0's kinds). */
void func_80063194(UnkStruct_8002AD58 *obj);
/* Whether two models touch, dist apart across x and z and dy up (41EA0's
   func_80052098): 0, or flags (1: around; 0x8000 down: a box of b's each). */
s32 func_80061CAC(UnkStruct_8003CF6C *a, UnkStruct_8003CF6C *b, s32 dist, s32 dy);

/* The texture pages by number, CLUT << 16 | page (libpad's .bss as the
   objects are cut; 4214's D_800A8EA4 is the last). */
extern u32 D_800A8E80[10];

/* (5491C's: whether a ball at v, r around, shows on the screen.) */
s32 func_80063FF8(SVECTOR *v, s32 r);

#endif /* OBJ_51FD8_H */
