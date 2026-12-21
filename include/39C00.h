/* 39C00: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_39C00_H
#define OBJ_39C00_H

#include "common.h"
#include "A16C.h"
#include "game/object.h"
#include "psyq/libgte.h"

/* An entry of a mission's tFUN chunk (the tag 0x7446554E): func_80049420
   scales unk4 and makes unkC and unk10, offsets into the tEXT chunk
   (0x74455854), pointers to its text; func_80049564 counts unk8 down by
   unk4 and passes them to 5A31C's func_80069D68. */
typedef struct UnkStruct_80049420 {
    s32 unk0; /* how many times more (negative: always) */
    s32 unk4;
    s32 unk8;
#ifdef TARGET_PC
    s32 unkC; /* (they stay offsets: an entry is as on the disc) */
    s32 unk10;
#else
    u8 *unkC;
    u8 *unk10;
#endif
} UnkStruct_80049420;
SIZE_CHECK(UnkStruct_80049420, 0x14);

/* An entry of the table func_80049734 sets D_8009F778 to: 8 bytes. */
typedef struct UnkStruct_8004A048 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5[2];
    u8 unk7; /* what func_80049C38 looks the entry up by */
} UnkStruct_8004A048;
SIZE_CHECK(UnkStruct_8004A048, 0x8);

/* The table: a count and the entries, from the third word of the chunk
   func_80049734's entry points to. */
typedef struct UnkStruct_80049734 {
    s32 unk0;
    UnkStruct_8004A048 unk4[1]; /* unk0 of them */
} UnkStruct_80049734;
SIZE_CHECK(UnkStruct_80049734, 0xC); /* (the part known) */

/* What func_8004979C sets D_8009F77C to (48F14's). */
/* A strip of 48F14's (func_8005A2BC). */
typedef struct UnkStruct_8005A2BC {
    u8 unk0; /* how many of unk8 */
    u8 unk1; /* (4214's func_800195F0 of the strip's unk3) */
    u8 unk2[6];
    struct UnkStruct_8005A654_2 *unk8; /* its entries (48F14.h) */
} UnkStruct_8005A2BC;
SIZE_CHECK(UnkStruct_8005A2BC, 0xC);

typedef struct UnkStruct_8009F77C {
    s32 unk0;
    UnkStruct_8005A2BC unk4[1]; /* (unk0 of them) */
} UnkStruct_8009F77C;
SIZE_CHECK(UnkStruct_8009F77C, 0x10);

/* What func_80049C38 makes from a record (tACT, its data less 4 bytes as
   func_80049EA8 passes it): the part known. */
typedef struct UnkStruct_80049C38 {
    u8 unk0[8];
    UnkStruct_80044610 unk8; /* a position: func_80049980's arg1 and arg2 its unk0, unk8 */
    u8 unk14;
    s8 unk15; /* the entry of D_8009F778's table, by its unk7; or < 0 */
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C; /* < 0: a random one */
    s16 unk1E; /* < 0: a random one */
    s16 unk20; /* < 0: a random one */
    s8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26[2];
    s16 unk28;
} UnkStruct_80049C38;
SIZE_CHECK(UnkStruct_80049C38, 0x2C); /* (the part known) */

/* A block of D_8009F784's pool (0x180 of 0x44 bytes, func_80049690), in
   the list of a cell of D_8009F780's grid (func_80049980). */
typedef struct UnkStruct_800498F0 {
    s16 unk0;
    s16 unk2; /* its cell of the grid, -1 for none */
    s32 unk4; /* when it goes (D_8009FAA4's), < 0 never */
    u8 unk8;  /* flags */
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s32 unkC;
    u16 unk10;
    s16 unk12;
    s32 unk14;
    /* without flag 4, the corners func_80049980 turns and moves (centre
       first); with it, [0] the position and [1] the size and turn */
    SVECTOR unk18[5];
    struct UnkStruct_800498F0 *unk40; /* the next in the cell */
} UnkStruct_800498F0;
SIZE_CHECK(UnkStruct_800498F0, 0x44);

/* What 550BC passes func_8004A924: 5 by 5 of them, a cell's each. */
typedef struct UnkStruct_8004A924 {
    s32 unk0; /* the mask of the cell's objects' unk12 to look at */
    u8 unk4[0xC];
} UnkStruct_8004A924;
SIZE_CHECK(UnkStruct_8004A924, 0x10); /* (the part known) */

void func_80049400(void);
void func_80049410(void);
void func_80049420(UnkStruct_80019C38 *entry);
void func_8004953C(s32 index, s32 arg1, s32 arg2);
void func_80049564(s32 arg0);
void func_8004963C(void);
void func_80049690(void);
void func_800496D0(s32 width, s32 height);
void func_80049734(UnkStruct_80019C38 *entry);
void func_8004979C(UnkStruct_8009F77C *arg0);
void func_800497A8(void);
void func_800498F0(UnkStruct_800498F0 *obj);
void func_80049980(UnkStruct_800498F0 *obj, s32 x, s32 z, s32 y, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8);
UnkStruct_800498F0 *func_80049C38(UnkStruct_80049C38 *record, s32 arg1);
s32 func_80049E88(UnkStruct_80049C38 *record, s32 arg1);
void func_80049EA8(UnkStruct_80019C38 *entry);
s32 func_80049EF8(s32 arg0, s32 arg1, s32 arg2);
s32 func_80049F4C(SVECTOR *v);
void func_8004A048(UnkStruct_800498F0 *obj, s32 x, s32 z);
void func_8004A924(s32 x, s32 z, UnkStruct_8004A924 *masks);

#endif /* OBJ_39C00_H */
