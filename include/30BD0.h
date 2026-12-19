/* 30BD0: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_30BD0_H
#define OBJ_30BD0_H

#include "common.h"
#include "game/object.h"
#include "39C00.h"
#include "A16C.h"
#include "psyq/libgte.h"

/* The kind of object of the records of kind 0x5D (2B10C's func_8003BFD0
   passes them to func_80040DCC): its record, 0x58 bytes. */
typedef struct UnkStruct_80040DCC {
    UnkStruct_8003C2A4 unk0;
    u8 unk34; /* the object's unk64 */
    u8 unk35;
    s16 unk36; /* the object's unk12 */
    s16 unk38; /* two angles: the direction it moves in */
    s16 unk3A;
    /* unk1: how fast it moves, how fast it rises; unk0: one or both
       (the object's unk68) */
    union {
        s32 unk0;
        struct {
            s16 unk0;
            s16 unk2;
        } unk1;
    } unk3C;
    u8 unk40;
    u8 unk41; /* the object's unk87 to unk89 */
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45; /* the object's unk8B to unk8D */
    u8 unk46;
    u8 unk47;
    s16 unk48;
    s16 unk4A;
    s16 unk4C; /* 0x12C / it: the object's unk78 (0: -1) */
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u16 unk56; /* the object's unk66 */
} UnkStruct_80040DCC;
SIZE_CHECK(UnkStruct_80040DCC, 0x58);

/* The object, 0x98 bytes (func_80040E60 makes it, at most 0x15F of them:
   D_8009F318); its handler is func_80040874, func_80040A00 moves them. */
typedef struct UnkStruct_80040E60 {
    UnkStruct_8003C14C unk0;
    s8 unk64; /* what 48F14's func_8005A6A4 makes unk6C from */
    u8 unk65;
    u16 unk66; /* flags: 4, 0x10 and 0x20 (unk87 to unk89 change), 0x100 */
    u8 unk68; /* flags: 1, it moves by unk70 */
    u8 unk69[3];
    /* 39C00's block (48F14's func_8005A6A4 makes it; 2B10C's
       func_8003F2AC gives it back) */
    UnkStruct_800498F0 *unk6C;
    /* how fast it moves (turned with its matrix when unk1A & 4);
       pad: how fast unk12 changes */
    SVECTOR unk70;
    s16 unk78;
    s16 unk7A; /* two angles, for 39C00's func_80049980 */
    s16 unk7C;
    s16 unk7E; /* how fast unk7A and unk7C change */
    s16 unk80;
    s16 unk82; /* how fast unk70.vy changes */
    u8 unk84[3];
    u8 unk87; /* three values unk6C's unk9 to unkB start at ... */
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B; /* ... and go to, unk94 steps (func_800403D0) */
    u8 unk8C;
    u8 unk8D;
    s16 unk8E; /* how fast they change (x 4096) */
    s16 unk90;
    s16 unk92;
    s16 unk94;
    u8 unk96[2];
} UnkStruct_80040E60;
SIZE_CHECK(UnkStruct_80040E60, 0x98);

/* A kind of object, 0xAC bytes: func_80043430 sets it from its record
   (34DB0's func_800447F0 allocates it). */
typedef struct UnkStruct_80043430 {
    UnkStruct_8003C14C unk0;
    u8 unk64[8];
    struct UnkStruct_800498F0 *unk6C;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u16 unk8A;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F[6];
    u8 unk95[7];
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    u8 unkA2;
    u8 unkA3;
    s16 unkA4;
    s16 unkA6;
    s32 unkA8;
} UnkStruct_80043430;
SIZE_CHECK(UnkStruct_80043430, 0xAC);

void func_800403D0(UnkStruct_80040E60 *obj);
void func_80040550(UnkStruct_80040E60 *obj, s32 n);
void func_80040600(UnkStruct_80040E60 *obj, s32 d0, s32 d1, s32 d2);
u8 func_80040734(UnkStruct_80040E60 *obj, UnkStruct_80044610 *pos);
s32 func_80040874(s32 msg, UnkStruct_8003C14C *arg1, s32 arg2, s32 arg3);
void func_80040A00(UnkStruct_8003C14C *list, s32 arg1);
void func_80040DCC(UnkStruct_80040DCC *record);
UnkStruct_80040E60 *func_80040E60(UnkStruct_80040DCC *record);
void func_80041070(UnkStruct_80019C38 *arg0);
void func_800427E8(UnkStruct_80043430 *obj);
void func_80042AF4(UnkStruct_80043430 *obj, s32 arg1, s32 arg2);
u8 func_80043430(UnkStruct_80043430 *obj, UnkStruct_8003C2A4 *record);
void func_800441DC(UnkStruct_8003C14C *list, s32 arg1);

#endif /* OBJ_30BD0_H */
