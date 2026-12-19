/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"
#include "game/object.h"
#include "psyq/libgpu.h"

void func_80013AA0(u8 arg0, u8 arg1);
void func_800164F4(UnkStruct_8003CF6C *arg0);
void func_80017508(UnkStruct_8003CF6C *arg0, s32 *arg1, u8 arg2);
void func_800175A0(UnkStruct_8003CF6C *arg0, u8 arg1, UnkStruct_8003B144 *arg2, u32 *arg3);
/* The matrix in relative to the camera (D_8009F9E4), loaded (30BD0's
   func_80042128). */
void func_800178DC(UnkStruct_8009AA38 *in, UnkStruct_8009AA38 *out);
/* 1 when D_8009F594 has reached D_8009F5A0 (30BD0's func_80043430 halves
   its particles then). */
s32 func_80017B88(void);
/* A block of `size` bytes from the game's allocator (its second argument
   a kind of block: 1 for objects, 2 for records), NULL if there is none;
   func_800181D4 gives it back. */
void *func_80017EBC(s32 size, s32 arg1);
void func_800181D4(void *block);

/* Two values of the table at D_8009A234 for an angle (4096 to the turn):
   the angle's and a quarter turn less's, signed by the quadrant. */
void func_8001846C(s32 angle, s32 *arg1, s32 *arg2);
/* A rotation from three angles of 4096 to the turn (2B10C's
   func_8003C2A4, 39C00's func_80049980). */
void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *out);
/* A rotation from three angles (2B10C's func_8003AA94). */
UnkStruct_800188D0 *func_80018DC0(s32 arg0, s32 arg1, s32 arg2, UnkStruct_800188D0 *out);

/* A pool of `count` blocks of `size` bytes (rounded up to 4), after this
   header in one block of func_80017EBC's (its second argument `arg2`):
   func_800195A4 takes a block from it (NULL if none is left),
   func_800195D0 gives one back, func_80019584 frees the pool. */
typedef struct UnkStruct_800194DC {
    s32 unk0;   /* the blocks' size */
    u8 *unk4;   /* the end of the pool */
    s32 unk8;   /* how many blocks */
    s32 unkC;   /* how many are free */
    void *unk10; /* the first free one (each free one's first word: the next) */
} UnkStruct_800194DC;
SIZE_CHECK(UnkStruct_800194DC, 0x14);

UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2);
void func_80019584(UnkStruct_800194DC *pool);
void *func_800195A4(UnkStruct_800194DC *pool);
void func_800195D0(UnkStruct_800194DC *pool, void *block);
s32 func_80019668(void);
s32 func_800196C4(void);

/* The matrix a new object starts with (2B10C's func_8003C14C). */
extern UnkStruct_8009AA38 D_8009AA38;

/* In the .sbss after 4214's (its owner not known yet). */
extern volatile s32 D_8009FA2C; /* a count of frames, read twice in a row (356F8's func_800462D0) */
extern struct UnkStruct_80047088 *D_8009FA58[2]; /* one per player (356F8's func_80047554) */

/* Two buffers of 0x34-byte and 0x1C-byte slots for the GPU's primitives,
   each with how far it is filled (D_8009F9F0, D_8009FA90: a slot is taken
   by stepping it on while it is below the end) and its end (D_8009FA28,
   D_8009F9C0): 3803C's func_80047BE8 and func_80049100; 4214 steps the
   second by 0x1C, 2B10C's func_8003C7B8 counts what is left. */
/* A textured quadrilateral (POLY_FT4's code, 0x2C) as 30BD0's
   func_80042004 fills a slot: each point's x and y as one word (text0's
   func_8001047C gives them so), its u and v as one half. */
typedef struct UnkStruct_80042004 {
    u32 unk0 : 24; /* a tag's next: its depth */
    u32 unk3 : 8; /* its length, 9 */
    u32 unk4; /* the colour and code as one word */
    struct {
        s32 unk0; /* x and y */
        u16 unk4; /* u and v */
        u16 unk6; /* the first: the clut; the second: the tpage */
    } unk8[4];
} UnkStruct_80042004;
SIZE_CHECK(UnkStruct_80042004, 0x28);

typedef union UnkStruct_8009F9F0 {
    POLY_G4 g4;
    UnkStruct_80042004 ft4; /* (30BD0's func_80042004) */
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
/* A frame count (30BD0's func_800437E8 steps a quarter of its particles'
   colours each frame by it). */
extern s32 D_8009FA50;
/* An actor whose place 2FD70's func_8003F6E4 takes before the player's */
extern UnkStruct_8002AD58 *D_8009F9A0;
extern UnkStruct_8009FA90 *D_8009FA90;

extern s32 D_8009F9B0; /* 0: 3803C's func_800485AC draws */
extern s32 D_8009F9B4; /* 14FA8's func_80029748 fills it (3803C's func_800486FC) */
extern s32 D_8009FA00; /* 4 or 5 (3803C's func_800486FC, func_800487CC); 4 and 0xD: what
                         2FD70's func_8003FA34 does at once, not later */
/* Commons (every object reads them with lui/lw), in the .sbss after
   4214's: their owners aren't known yet. */
extern s32 D_8009FA0C; /* 1: the screen is 640 wide (A16C's func_80019D90); 2 or more:
                         the second player's place counts too (2FD70's
                         func_8003FF7C) */
extern s32 D_8009FAA4; /* a count of frames: what 39C00's UnkStruct_800498F0's unk4 is
                         compared with */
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
