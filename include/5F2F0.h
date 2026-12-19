/* 5F2F0: what other objects use of it (docs/DECOMPILING.md, "Headers").
   Three kinds of object (2B10C's func_8003E984 makes them by their
   record's kind): 0x5C (func_8006EB80, its handler 5CCC4's
   func_8006E814), 0x59 (func_8007043C) and 0x58 (func_80074024); a pool
   of beams (D_800A3538, func_8006F0E8 starts one); and a list of
   emitters (D_8009F38C). */
#ifndef OBJ_5F2F0_H
#define OBJ_5F2F0_H

#include "common.h"
#include "game/object.h"
#include "2B10C.h"
#include "A16C.h"
#include "psyq/libgte.h"

/* The object of kind 0x5C, 0xA0 bytes: func_8006EB80 makes it from its
   record (2B10C's UnkStruct_8003C590); its handler is 5CCC4's
   func_8006E814. */
typedef struct UnkStruct_8006EB80 {
    UnkStruct_8003C14C unk0;
    u16 unk64; /* the record's unk40: doubled with unk98 & 4, again with 0x10; the base's unk8 or unkA (unk98 & 1) */
    u8 unk66[2];
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74; /* 5 */
    s16 unk76; /* 0x14 */
    s16 unk78;
    s16 unk7A; /* 0xE2 */
    s16 unk7C;
    s16 unk7E; /* 0xE2 */
    s16 unk80; /* 0x20 */
    s16 unk82; /* 0x19 */
    s16 unk84; /* 5 */
    s16 unk86;
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    u16 unk98; /* flags: 1, 4, 0x10 */
    u8 unk9A[6];
} UnkStruct_8006EB80;
SIZE_CHECK(UnkStruct_8006EB80, 0xA0);

/* A beam, 0x48 bytes, in the pool D_800A3538 (ten of them): a segment of
   length unk34 that moves from unk4 by unk28 (a 16th per step, unk3C
   steps); func_8006F310 draws it. */
typedef struct UnkStruct_8006EEF8 {
    UnkStruct_8003BEF0 unk0;
    UnkStruct_80044610 unk4; /* where it starts */
    UnkStruct_80044610 unk10[2]; /* its back end and its front end */
    UnkStruct_80044610 unk28; /* how far it goes per step (x 16) */
    s16 unk34; /* its length (a 16th) */
    s16 unk36;
    s16 unk38;
    u16 unk3A; /* steps so far */
    u16 unk3C; /* how many steps */
    u16 unk3E; /* flags: 0x8000, the first step (not counted) */
    u32 unk40; /* its colour (<< 8) */
    s16 unk44; /* its width */
    u8 unk46[2];
} UnkStruct_8006EEF8;
SIZE_CHECK(UnkStruct_8006EEF8, 0x48);

extern UnkStruct_8003BE2C D_800A3538;

void func_8006EAF0(UnkStruct_8003C590 *record);
UnkStruct_8006EB80 *func_8006EB80(UnkStruct_8003C590 *record);
void func_8006ED78(UnkStruct_80019C38 *arg0);
/* Sets up 5F2F0's pool (2FD70's func_8003F79C). */
void func_8006EDC4(void);
/* Frees 5F2F0's pool (2FD70's func_8003F854). */
void func_8006EDF0(void);
u8 func_8006EE14(UnkStruct_8006EEF8 *beam, s32 dt);
void func_8006EEF8(UnkStruct_8006EEF8 *beam, s32 length, s16 width, s32 speed, u32 colour, UnkStruct_80044610 *from,
                   UnkStruct_80044610 *to);
s32 func_8006F0E8(s32 length, s16 width, s32 speed, u32 colour, UnkStruct_80044610 *from, UnkStruct_80044610 *to);
void func_8006F170(s32 dt);
void func_8006F21C(SVECTOR a, SVECTOR b, s32 dx, s32 dy, u32 c0, u32 c3, s16 z);
void func_8006F310(UnkStruct_8006EEF8 *beam, UnkStruct_80044610 *pos);
/* (These with a place: 2FD70's func_8003F6E4, a player's.) */
void func_8006F844(UnkStruct_80044610 *pos);
void func_80070048(UnkStruct_8003C14C *list, s32 arg1);
void func_80070158(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos);
void func_800703A8(UnkStruct_8003C2A4 *record);
void func_8007364C(s32 arg0);
void func_80073700(UnkStruct_80044610 *pos);
void func_80073F88(UnkStruct_8003C2A4 *record);

#endif /* OBJ_5F2F0_H */
