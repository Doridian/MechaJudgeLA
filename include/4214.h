/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"
#include "psyq/libgpu.h"

/* A block of `size` bytes from the game's allocator (its second argument
   a kind of block: 1 for objects, 2 for records), NULL if there is none;
   func_800181D4 gives it back. */
void *func_80017EBC(s32 size, s32 arg1);
void func_800181D4(void *block);
s32 func_80019668(void);

/* In the .sbss after 4214's (its owner not known yet). */
extern volatile s32 D_8009FA2C; /* a count of frames, read twice in a row (356F8's func_800462D0) */
extern struct UnkStruct_80047088 *D_8009FA58[2]; /* one per player (356F8's func_80047554) */

/* Two buffers of 0x34-byte and 0x1C-byte slots for the GPU's primitives,
   each with how far it is filled (D_8009F9F0, D_8009FA90: a slot is taken
   by stepping it on while it is below the end) and its end (D_8009FA28,
   D_8009F9C0): 3803C's func_80047BE8 and func_80049100. */
typedef union UnkStruct_8009F9F0 {
    POLY_G4 g4;
    u8 unk0[0x34];
} UnkStruct_8009F9F0;
SIZE_CHECK(UnkStruct_8009F9F0, 0x34);

typedef union UnkStruct_8009FA90 {
    DR_TPAGE tpage;
    SPRT sprt;
    LINE_F2 f2;
    u8 unk0[0x1C];
} UnkStruct_8009FA90;
SIZE_CHECK(UnkStruct_8009FA90, 0x1C);

extern UnkStruct_8009FA90 *D_8009F9C0;
extern UnkStruct_8009F9F0 *D_8009F9F0;
extern UnkStruct_8009F9F0 *D_8009FA28;
extern UnkStruct_8009FA90 *D_8009FA90;

extern s32 D_8009F9B0; /* 0: 3803C's func_800485AC draws */
extern s32 D_8009F9B4; /* 14FA8's func_80029748 fills it (3803C's func_800486FC) */
extern s32 D_8009FA00; /* 4 or 5 (3803C's func_800486FC, func_800487CC) */
extern s32 D_8009FA0C;
extern s32 D_8009FAA4; /* a count of frames */
extern s32 D_8009FACC; /* below 0x82: 356F8's func_80046C84's id (3803C's func_80049260) */

/* What D_8009F9EC's unk134 points to: the part known. */
typedef struct UnkStruct_80047F30 {
    u8 unk0[0xA4];
    s32 unkA4; /* unkA4 * unkA8: a bar's length in 0x10000ths (3803C's func_80047F30) */
    s32 unkA8;
} UnkStruct_80047F30;
SIZE_CHECK(UnkStruct_80047F30, 0xAC); /* (the part known) */

/* An object 3803C's func_80047F30 draws the bars of, when there is one:
   the part known. */
typedef struct UnkStruct_8009F9EC {
    u8 unk0[0x1C];
    s16 unk1C; /* what is left of unk1E */
    s16 unk1E;
    u8 unk20[0x114];
    UnkStruct_80047F30 *unk134;
} UnkStruct_8009F9EC;
SIZE_CHECK(UnkStruct_8009F9EC, 0x138); /* (the part known) */

/* What 3803C's func_80047F30 shows (228E4 changes it): the part known. */
typedef struct UnkStruct_8009FA94 {
    u8 unk0[0x4C];
    s32 unk4C; /* shown from 1 ("L%02d") */
    u8 unk50[0xC];
    s32 unk5C; /* 1: func_80047F30 shows the numbers */
    u8 unk60[4];
    s32 unk64[2]; /* one per player ("%03ld") */
    s32 unk6C[2][2]; /* two per player ("%02ld/%02ld") */
    u8 unk7C[8];
    s32 unk84; /* unk84 + unk88 below 4: the first number blinks */
    s32 unk88;
} UnkStruct_8009FA94;
SIZE_CHECK(UnkStruct_8009FA94, 0x8C); /* (the part known) */

extern UnkStruct_8009F9EC *D_8009F9EC;
extern UnkStruct_8009FA94 *D_8009FA94;

#endif /* OBJ_4214_H */
