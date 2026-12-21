/* 3F8F0: paths: a mission file's tables of nodes (func_800511E4 lists
   them), what follows one (func_80050E0C sets it up on an actor,
   func_80050D14 steps it), and paths of steps (func_80051318,
   func_800513D0) (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_3F8F0_H
#define OBJ_3F8F0_H

#include "common.h"
#include "game/object.h"
#include "A16C.h"

/* A node of a path. */
typedef struct UnkStruct_80050DAC {
    /* bits 2 to 31: the nodes after it, 10 bits each, the first highest
       (0x3FF: none); unk1[0] & 2: closed (func_8004F0F0, func_8004F330) */
    union {
        u32 unk0;
        u8 unk1[4];
    } unk0;
    /* bits 6 to 15: a fourth node after it; bits 0 to 3 (unk1[0]): how
       many are on their way to it (func_8005027C) */
    union {
        u16 unk0;
        u8 unk1[2];
    } unk4;
    /* where it is, 0x100ths (in the file z, x and how to find y:
       func_800511E4) */
    s16 unk6;
    s16 unk8;
    s16 unkA;
} UnkStruct_80050DAC;
SIZE_CHECK(UnkStruct_80050DAC, 0xC);

/* A path: its nodes. */
typedef struct UnkStruct_800A2210 {
    s16 unk0;
    s16 unk2; /* how many */
    UnkStruct_80050DAC unk4[1]; /* (unk2 of them) */
} UnkStruct_800A2210;
SIZE_CHECK(UnkStruct_800A2210, 0x10);

/* The chunk a path is in: an entry's (UnkStruct_80019C38) unk0. */
typedef struct UnkStruct_800511E4 {
    UnkStruct_80019CA0 unk0;
    UnkStruct_800A2210 unkC;
} UnkStruct_800511E4;
SIZE_CHECK(UnkStruct_800511E4, 0x1C);

/* Three halves: a place or a direction, 0x100ths of a position's. */
typedef struct UnkStruct_80050F08 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} UnkStruct_80050F08;
SIZE_CHECK(UnkStruct_80050F08, 6);

/* How an actor follows a path, in its record (func_80050E0C). */
typedef struct UnkStruct_80050E0C {
    u16 unk0; /* flags: the UnkStruct_8005027C's unk3C */
    s16 unk2; /* its speed (x 0x100 / 300 / 16) */
    s16 unk4; /* its unk26 */
    s16 unk6; /* its unk34 */
    s16 unk8; /* its unk36 (x 0x100 / 300) */
    s16 unkA; /* its unk38 (the same) */
    s16 unkC; /* its unk3A */
    s16 unkE; /* its unk2E */
    s16 unk10; /* its unk42 */
    u8 unk12; /* its unk3C's bits 24 to 31 */
    u8 unk13;
} UnkStruct_80050E0C;
SIZE_CHECK(UnkStruct_80050E0C, 0x14);

/* What follows a path for an actor, in the actor. */
typedef struct UnkStruct_8005027C {
    UnkStruct_800A2210 *unk0; /* the path, or NULL */
    UnkStruct_80050F08 unk4;  /* where the node it left is */
    UnkStruct_80050F08 unkA;  /* from there to the node it goes to */
    UnkStruct_80050F08 unk10; /* from that to the next */
    UnkStruct_80050F08 unk16; /* how a corner bends (func_8004FFD0) */
    s32 unk1C; /* how far along unkA */
    s16 unk20; /* unkA's length, 0x100ths */
    s16 unk22; /* unk10's */
    s16 unk24; /* how far from the node the corner starts and ends */
    s16 unk26; /* how high above the path (x 16) */
    s16 unk28; /* how much it turns at the corner */
    s16 unk2A; /* 1 / unk24 */
    s16 unk2C; /* how much it tilts */
    s16 unk2E; /* a range (x 16: func_8004F330's for 3D084's func_8004E5F0) */
    s16 unk30; /* its speed */
    s16 unk32; /* the speed it goes to */
    s16 unk34; /* its speed in a corner (0x1000: unk30) */
    s16 unk36; /* how fast it speeds up */
    s16 unk38; /* how fast it slows down */
    s16 unk3A; /* how often it picks at random, of 0x1000 (func_8004F330) */
    /* flags: 1, it may go back; 2, corners at a quarter of the speed; 0x10,
       it is on the ground (func_80050B54 takes it up to unk26); 0x20, it leans in corners; 0x40,
       it stopped; 0x100, no tilt; 0x400, it turns round at once; 0x800, no
       rounded corners; 0x1000, no turning; 0x8000, it goes at the path's
       end (3D084's func_8004D958); 0x10000, slowed for a corner; bits 24
       to 27, how it picks the next node (func_8004F330); bits 28 and 29,
       where in a corner: 1 before the node, 2 after it */
    union {
        u32 unk0;
        u8 unk1[4];
    } unk3C;
    s16 unk40; /* frames until unk32 is unk30 again (its sign kept) */
    s16 unk42; /* a node (func_8004F330's ways 2 and 9), or an actor's key */
    s16 unk44; /* the node it goes to */
    s16 unk46; /* the next; negative: none yet */
    s16 unk48; /* the node it left */
    s16 unk4A; /* the one before */
    s16 unk4C; /* its heading along unkA, now, and along unk10 */
    s16 unk4E;
    s16 unk50;
    s16 unk52; /* its tilt, the same three */
    s16 unk54;
    s16 unk56;
    s16 unk58; /* how much it leans in the corner, and now */
    s16 unk5A;
    UnkStruct_8002AD58 *unk5C; /* the actor it goes to or away from */
    s32 unk60; /* its unk8 */
    /* the sine and cosine of its heading (unk0, unk8), and the tilt's
       cosine */
    UnkStruct_80044610 unk64;
    UnkStruct_80044610 unk70; /* unk10's direction */
} UnkStruct_8005027C;
SIZE_CHECK(UnkStruct_8005027C, 0x7C);

/* A step of a path of steps (an aAPH chunk's). */
typedef struct UnkStruct_80051580 {
    s32 unk0; /* z a frame */
    s32 unk4; /* x */
    s32 unk8; /* how long */
} UnkStruct_80051580;
SIZE_CHECK(UnkStruct_80051580, 0xC);

/* A tAPH chunk's data: the part known. */
typedef struct UnkStruct_80051580_2 {
    u8 unk0[8];
    u32 unk8; /* how many steps */
} UnkStruct_80051580_2;
SIZE_CHECK(UnkStruct_80051580_2, 0xC); /* (the part known) */

/* What goes along a path of steps (func_80051318 starts it). */
typedef struct UnkStruct_80051318 {
    UnkStruct_80019C38 *unk0; /* its entry of A16C's list, or NULL */
    s32 unk4;
    s32 unk8; /* the step's length */
    s32 unkC; /* how much of it is done */
    UnkStruct_80044610 unk10; /* its direction */
    UnkStruct_80051580 *unk1C; /* the steps */
    UnkStruct_80051580 *unk20; /* the next */
    s32 unk24; /* its number */
    s32 unk28; /* how many */
    UnkStruct_80044610 unk2C; /* where it started */
} UnkStruct_80051318;
SIZE_CHECK(UnkStruct_80051318, 0x38);

/* Opens (what 0) or closes (1) a node of a path (5A31C's func_80069D68, 0x3B). */
void func_8004F0F0(s32 index, u32 what, s32 node);
void func_8004F188(UnkStruct_8005027C *walk, UnkStruct_8002AD58 *actor);
s32 func_8004F330(UnkStruct_8005027C *walk, UnkStruct_8002AD58 *actor, s32 index);
void func_8004F764(UnkStruct_8005027C *walk, UnkStruct_8002AD58 *actor, u8 corner);
void func_8004FFD0(UnkStruct_8005027C *walk, s32 dist, UnkStruct_8002AD58 *actor);
/* What changed: 1, the place; 2, the directions. */
s32 func_8005027C(UnkStruct_8005027C *walk, s32 dt, UnkStruct_8002AD58 *actor);
u8 func_80050B54(UnkStruct_8005027C *walk, s32 dt, UnkStruct_8002AD58 *actor);
s32 func_80050D14(UnkStruct_8005027C *walk, s32 dt, UnkStruct_8002AD58 *actor);
s32 func_80050DAC(UnkStruct_800A2210 *path, UnkStruct_80044610 *pos);
/* Starts an actor at the node where pos is; entry NULL: no path. */
void func_80050E0C(UnkStruct_80050E0C *def, UnkStruct_8005027C *walk, UnkStruct_80019C38 *entry,
                   UnkStruct_8002AD58 *actor, UnkStruct_80044610 *pos);
void func_800511E4(UnkStruct_80019C38 *entry);
void func_8005130C(void);
void func_80051318(UnkStruct_80051318 *walk, UnkStruct_80019C38 *entry, UnkStruct_80044610 *pos);
/* Moves pos along: 1 if it came to the end and starts again (*count: the
   steps begun). */
s32 func_800513D0(UnkStruct_80051318 *walk, UnkStruct_80044610 *pos, s32 dt, s32 *count);
/* Step n's whole move, from 1: 0 if there is none. */
s32 func_80051580(UnkStruct_80019C38 *entry, s32 n, UnkStruct_80044610 *out);
void func_80051650(UnkStruct_80019C38 *entry);

#endif /* OBJ_3F8F0_H */
