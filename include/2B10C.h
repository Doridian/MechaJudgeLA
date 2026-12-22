/* 2B10C: the base of the game's objects (game/object.h) and what goes
   with it: the records' table, the damage tables, pools
   (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_2B10C_H
#define OBJ_2B10C_H

#include "common.h"
#include "game/object.h"
#include "A16C.h"

/* An entry of D_800A6578, a record's flags by its index (func_8003B3D8). */
typedef struct UnkStruct_800A6578 {
    union {
        u8 unk0; /* flags: 4 (func_8003C500) */
        u16 unk1; /* the same, read as a half: 1 and 4 (2FD70's func_800402DC) */
    } unk0;
    u8 unk2[2];
} UnkStruct_800A6578;
SIZE_CHECK(UnkStruct_800A6578, 4);

/* Four bytes of an UnkStruct_800A0C70: what func_8003B4E0 and
   func_8003B5AC pick from (each copied whole by func_8003BC7C). */
typedef struct UnkStruct_8003B4E0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkStruct_8003B4E0;
SIZE_CHECK(UnkStruct_8003B4E0, 4);

/* What D_800A0C70 points to, 0x1C bytes: func_8003BC7C makes it from a
   record. */
typedef struct UnkStruct_800A0C70 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    UnkStruct_8003B4E0 unk4[5];
    u16 unk18; /* flags: 1 (func_8003B4E0) */
    u8 unk1A;
    u8 unk1B;
} UnkStruct_800A0C70;
SIZE_CHECK(UnkStruct_800A0C70, 0x1C);

/* The record func_8003BC7C reads (a tACT record of its own kind, loaded
   by func_8003BDA0). */
typedef struct UnkStruct_8003BC7C {
    u8 unk0[0x14];
    u8 unk14; /* its index in D_800A0C70 */
    u8 unk15;
    u16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    UnkStruct_8003B4E0 unk1C[5]; /* byte-aligned here: copied by halves */
} UnkStruct_8003BC7C;
SIZE_CHECK(UnkStruct_8003BC7C, 0x30); /* (the part known) */

/* An element of a pool (UnkStruct_8003BE2C): the next in its list. */
typedef struct UnkStruct_8003BEF0 {
    struct UnkStruct_8003BEF0 *unk0;
} UnkStruct_8003BEF0;
SIZE_CHECK(UnkStruct_8003BEF0, 4); /* (the part known) */

/* A pool of elements of one size (func_8003BE2C): the block, the list in
   use, the free list. */
typedef struct UnkStruct_8003BE2C {
    u8 *unk0; /* the block: the elements, each `size` bytes */
    UnkStruct_8003BEF0 *unk4;
    UnkStruct_8003BEF0 *unk8;
} UnkStruct_8003BE2C;
SIZE_CHECK(UnkStruct_8003BE2C, 0xC);

/* What a new UnkStruct_8003C980 is made from (func_8003D680's fourth
   argument; func_8003C2A4 makes one, 0x4C bytes): unk49 says which of the
   rest are set. */
typedef struct UnkStruct_8003D680 {
    s32 unk0; /* with unk49 & 1 */
    UnkStruct_80044610 unk4; /* a push, with unk49 & 2 (3B290's func_8004B244) ... */
    UnkStruct_80044610 unk10; /* where: with unk49 & 4 */
    s32 unk1C[9]; /* with unk49 & 8: a matrix, copied word by word */
    u16 unk40; /* and how hard */
    u8 unk42[2];
    UnkStruct_8003CF6C *unk44; /* with unk49 & 0x40 */
    u8 unk48;
    u8 unk49; /* flags: 1, 2, 4, 8, 0x40 */
    u8 unk4A[2];
} UnkStruct_8003D680;
SIZE_CHECK(UnkStruct_8003D680, 0x4C);

extern UnkStruct_800A0C70 *D_800A0C70[0x100];
/* A tACT record of kind 0x56 (func_8003BFD0). */
typedef struct UnkStruct_8003BFD0 {
    u8 unk0[4];
    u8 unk4; /* 0x56 */
    u8 unk5[0xF];
    s32 unk14; /* which of D_800A7040's tables the records after it go in */
} UnkStruct_8003BFD0;
SIZE_CHECK(UnkStruct_8003BFD0, 0x18); /* (the part known) */

/* A tACT record of kind 0x5C, 0x54 bytes (5F2F0's func_8006EAF0 keeps a
   copy, func_8006EB80 makes the object, 5F2F0's UnkStruct_8006EB80). */
typedef struct UnkStruct_8003C590 {
    UnkStruct_8003C2A4 unk0;
    u16 unk34; /* the object's unk68 */
    u16 unk36; /* the object's unk6A */
    u16 unk38; /* the object's unk6E */
    u16 unk3A; /* the object's unk70 */
    u16 unk3C; /* the object's unk90 */
    u16 unk3E; /* the object's unk92 */
    s16 unk40; /* the object's unk64: made a multiple of 8, at least 8 */
    u8 unk42; /* the object's unk89 to unk8B */
    u8 unk43;
    u8 unk44;
    u8 unk45; /* the object's unk8D to unk8F */
    u8 unk46;
    u8 unk47;
    s16 unk48; /* the object's unk86; 0: func_8003C590 flags it as it does kinds 0x57 to 0x59 */
    u8 unk4A; /* the object's unk8C */
    u8 unk4B;
    s16 unk4C; /* the object's unk12 */
    u16 unk4E; /* the object's unk94 */
    u16 unk50; /* the object's unk96 */
    u16 unk52; /* the object's unk98 */
} UnkStruct_8003C590;
SIZE_CHECK(UnkStruct_8003C590, 0x54);

/* The objects in seven lists, by their record's unk4 (func_8003B44C). */
extern UnkStruct_8003C14C *D_800A1070[7];
/* The matrix func_8003D9F8 makes. */
extern UnkStruct_8009AA38 D_800A1090;
extern UnkStruct_800A6578 D_800A6578[2][0x100];
/* Each record by its index (unk14), a table per D_8009F310. */
extern UnkStruct_8003C2A4 *D_800A7040[2][0x100];

UnkStruct_8003A90C *func_8003A90C(UnkStruct_8003A90C *entry, s32 key);
/* What func_8003AA94 makes a kind 4 actor from (func_8003B2D0's message
   2 brings a pointer to it at +8): the part known. */
typedef struct UnkStruct_8003AAC8 {
    UnkStruct_8002AD58 *unk0; /* the actor it copies */
    struct UnkStruct_8004C324 *unk4; /* NULL: its pieces fly at random */
    struct UnkStruct_8003D680 *unk8; /* a push (3B290's func_8004B244) */
    u8 unkC; /* its unkA0 */
} UnkStruct_8003AAC8;
SIZE_CHECK(UnkStruct_8003AAC8, 0x10); /* (the part known) */

void func_8003A960(UnkStruct_8003BA50 *arg0, UnkStruct_8003CDAC *mesh, s32 index);
s32 func_8003AA94(s32 msg, UnkStruct_8003BA50 *arg1, UnkStruct_8003AA94 *arg2);
void func_8003B144(s32 arg0, UnkStruct_8003BA50 *arg1, s32 dt);
s32 func_8003B2D0(s32 msg, UnkStruct_8003BA50 *arg1, uintptr_t arg2, s32 arg3);
UnkStruct_800A6578 *func_8003B3D8(u8 index, s32 table);
void func_8003B3F8(UnkStruct_8003C14C *obj, u8 index, s32 table);
void func_8003B44C(UnkStruct_8003C14C *arg0);
u8 func_8003B4E0(u8 index, u8 slot, u8 arg2);
u8 func_8003B5AC(u8 index, u8 slot, s32 which);
s32 func_8003B65C(s32 value, s32 max);
void func_8003B6A4(UnkStruct_8002AD58 *arg0);
u8 func_8003B7D8(UnkStruct_8002AD58 *arg0);
u8 func_8003B838(UnkStruct_8002AD58 *arg0);
void func_8003B898(u8 index, UnkStruct_8002AD58 *arg1, UnkStruct_8003D680 *arg2, u16 mask, s32 arg4);
void func_8003BA50(UnkStruct_8002AD58 *arg0, s32 old);
void func_8003BAE4(UnkStruct_8002AD58 *arg0, u16 mask);
void func_8003BC0C(UnkStruct_8002AD58 *arg0);
void func_8003BC7C(UnkStruct_8003BC7C *record);
void func_8003BDA0(UnkStruct_80019C38 *arg0);
void func_8003BDEC(UnkStruct_8003BE2C *pool);
u8 func_8003BE2C(UnkStruct_8003BE2C *pool, s32 size, s32 count);
UnkStruct_8003BEF0 *func_8003BEF0(UnkStruct_8003BE2C *pool);
void func_8003BF1C(UnkStruct_8003BE2C *pool, UnkStruct_8003BEF0 *prev, UnkStruct_8003BEF0 *elem);
s32 func_8003BF50(UnkStruct_8002AD58 *arg0);
s32 func_8003BFD0(s32 *chunk, s32 size);
void func_8003C110(UnkStruct_80019C38 *arg0);
void func_8003C14C(UnkStruct_8003C14C *obj, UnkStruct_8003C2A4 *record);
u8 func_8003C2A4(UnkStruct_8003C2A4 *record);
void func_8003C404(UnkStruct_8003C2A4 *record);
void func_8003C4C4(u8 index, s32 table, u8 flags);
void func_8003C500(u8 index, u8 last, s32 table);
void func_8003C590(s32 table);
s32 func_8003C7B8(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
s32 func_8003C980(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
void func_8003CA80(UnkStruct_8003C14C *obj);
s32 func_8003CAE4(UnkStruct_8003C14C *obj, s32 dt, u8 *out);
u8 func_8003CDAC(UnkStruct_8003CF6C *arg0, s8 index);
void func_8003CE30(UnkStruct_8003CF6C *arg0, u32 index, UnkStruct_80044610 *out);
void func_8003CF20(UnkStruct_8003C980 *arg0);
void func_8003CF6C(UnkStruct_80044610 *pos);
void func_8003D0AC(void);
void func_8003D0F0(UnkStruct_8003CF6C *arg0, s8 index, u8 random, UnkStruct_80044610 *out);
void func_8003D240(void);
UnkStruct_8003C980 *func_8003D680(UnkStruct_8002AD58 *arg0, u8 index, s32 table, UnkStruct_8003D680 *arg3,
                                  UnkStruct_8003F428 *arg4, u8 arg5);
UnkStruct_8009AA38 *func_8003D9C4(UnkStruct_8003C14C *obj);
/* The matrix an object is drawn with: its model's (with flags 0x100, its
   own as well), or `m` (30BD0's func_80040874). */
UnkStruct_8009AA38 *func_8003D9F8(UnkStruct_8003CF6C *model, u16 flags, s8 arg2, u8 arg3, UnkStruct_8003C980 *g,
                                  UnkStruct_8009AA38 *m);
void func_8003DB70(UnkStruct_8003C2A4 *record, UnkStruct_8003C14C *obj, UnkStruct_8003C980 *g, UnkStruct_8003D680 *arg3,
                   UnkStruct_8009AA38 *m, s16 *radius, s8 *point);
UnkStruct_8003C14C *func_8003E984(UnkStruct_8003C980 *g, UnkStruct_8003C14C *obj, u8 index, UnkStruct_8003D680 *arg3,
                                 s32 table);
u8 func_8003F2AC(UnkStruct_8003C14C *obj, s32 dt);
void func_8003F428(UnkStruct_8003C14C *list, s32 arg1);
void func_8003F4A0(s32 arg0);

#endif /* OBJ_2B10C_H */
