/* 1ADB4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_1ADB4_H
#define OBJ_1ADB4_H

#include "common.h"
#include "game/object.h"
#include "30BD0.h"
#include "34DB0.h"
#include "3D084.h"

/* A pickup (kind 0x10; its handler is func_8003015C, func_8002FA20 sets it
   up from an UnkStruct_8002FA20): a player that stands in its box, unkB4
   either side of it, gets what its unkC8 says (func_8002FC90). */
typedef struct UnkStruct_8003015C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x14];
    UnkStruct_80044610 unkB4; /* its box */
    s32 unkC0; /* which of an actor's fields is unkC4's (func_8002F8B8) */
    s16 unkC4;
    u16 unkC6; /* its angle */
    /* flags: func_8002FC90's; 0x2000000, its text runs too (3D084's
       func_8004D958) */
    s32 unkC8;
    s32 unkCC; /* how often it gives */
    s32 unkD0; /* how long since it did */
    s32 unkD4; /* how fast it turns */
} UnkStruct_8003015C;
SIZE_CHECK(UnkStruct_8003015C, 0xD8);

/* What an UnkStruct_8003015C is made from. */
typedef struct UnkStruct_8002FA20 {
    UnkStruct_8002A5F4 unk0;
    s8 unk24; /* the ground it is above (GROUND_KIND) */
    u8 unk25; /* its unkC0 */
    s16 unk26; /* its unkC4 */
    s16 unk28; /* how high above the ground (x 16) */
    s16 unk2A; /* its unkB4 (x 16) */
    s16 unk2C;
    s16 unk2E;
    s32 unk30; /* 300 / its unkCC */
    s32 unk34; /* its unkC8 */
    s16 unk38; /* its angle, or negative: it turns */
    s16 unk3A; /* how fast (x 218) */
} UnkStruct_8002FA20;
SIZE_CHECK(UnkStruct_8002FA20, 0x3C);

/* A place that gives a player something (kind 0x20; its handler is
   func_80030960, func_800302E8 sets it up from an UnkStruct_800302E8): it
   opens as one comes near, and closes when it has given it. */
typedef struct UnkStruct_80030960 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800448D8 unkA0; /* its animation */
    s32 unkB4; /* what it gives: func_8002FC90's flags */
    u8 unkB8[2];
    s16 unkBA; /* what func_8002F8B8 looks for, and where */
    u8 unkBC;
    u8 unkBD; /* 0 closed, 1 opening, 2 open, 3 closing, 4 closed for unkC0, 5 giving */
    s16 unkBE; /* how long it stays closed (x 300), negative: for good */
    s32 unkC0;
    s16 unkC4; /* how much it gives */
    s16 unkC6; /* how near it opens (x 16) */
    s16 unkC8; /* unkD4's angle */
    u8 unkCA[2];
    s16 unkCC; /* how long it still gives, from 400 */
    u8 unkCE[2];
    UnkStruct_8002AD58 *unkD0; /* whom it gives it to */
    UnkStruct_8003CF6C unkD4; /* what it shows, turning */
    UnkStruct_800448D8 unk120; /* its animation */
} UnkStruct_80030960;
SIZE_CHECK(UnkStruct_80030960, 0x134);

/* What an UnkStruct_80030960 is made from. */
typedef struct UnkStruct_800302E8 {
    UnkStruct_8002A5F4 unk0;
    s8 unk24; /* the ground it is on (GROUND_KIND) */
    u8 unk25; /* its unkBC */
    s16 unk26; /* its unkBA */
    s16 unk28; /* how high above the ground (x 16) */
    s16 unk2A; /* its unkC6 */
    s32 unk2C; /* its unkB4 */
    s16 unk30; /* its angle */
    s16 unk32; /* its unkBE */
    s16 unk34; /* its unkC4 */
    u8 unk36[2];
} UnkStruct_800302E8;
SIZE_CHECK(UnkStruct_800302E8, 0x38);

/* (The ground an actor stands on, for 550BC's func_80067684: -1, -2 or
   from 0, as a record has it.) */
#define GROUND_KIND(k) ((k) == 0 ? -1 : (k) == 1 ? -2 : (k) - 2)

void func_8002A5B4(UnkStruct_8002AD58 *arg0, s32 index);
