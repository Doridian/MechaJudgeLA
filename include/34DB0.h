/* 34DB0: a kind of object (30BD0's UnkStruct_80043430) and the tracks
   that step through a table of 16-byte entries (func_80044B34). */
#ifndef OBJ_34DB0_H
#define OBJ_34DB0_H

#include "common.h"
#include "game/object.h"
#include "30BD0.h"
#include "A16C.h"

/* This kind's record (game/object.h's UnkStruct_8003C2A4 and its own):
   func_80044770 copies it, 0x60 bytes. */
typedef struct UnkStruct_80044770 {
    UnkStruct_8003C2A4 unk0;
    s16 unk34; /* 30BD0's UnkStruct_80043430: its unk88 */
    s16 unk36; /* its unk8A, -1: unk34 (func_80043430) */
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E; /* two angles, and how far (its unk76 to unk7A) */
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    s16 unk4E;
    u8 unk50; /* bits 1 to 7, signed: its unk8E */
    u8 unk51; /* its unk8F to unk94 */
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    s16 unk58; /* (its unkA6, made positive) */
    u8 unk5A;
    u8 unk5B;
    s16 unk5C;
    u8 unk5E; /* bits 0 to 3: its unkA2 */
    u8 unk5F;
} UnkStruct_80044770;
SIZE_CHECK(UnkStruct_80044770, 0x60);

/* An entry of a track's table. */
typedef struct UnkStruct_80044B34 {
    u8 unk0; /* the next entry (unk8, unk9: the others func_80044B34 picks from) */
    u8 unk1; /* 0, 3, or something else (func_80044B34) */
    u8 unk2; /* 0, 1 or 2: what happens at the end */
    u8 unk3; /* 0x20, 0x40: random variations */
    s16 unk4;
    s16 unk6;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    s32 unkC;
} UnkStruct_80044B34;
SIZE_CHECK(UnkStruct_80044B34, 0x10);

/* The table: a count, then the entries (func_80044988). */
typedef struct UnkStruct_80044988 {
    u8 unk0;
    u8 unk1[3];
    UnkStruct_80044B34 unk4[1]; /* (unk0 of them) */
} UnkStruct_80044988;
SIZE_CHECK(UnkStruct_80044988, 0x14);

/* A track: where it is in its table. */
typedef struct UnkStruct_800448D8 {
    UnkStruct_80044B34 *unk0; /* the table's entries, or NULL */
    UnkStruct_80044B34 *unk4; /* the current one */
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s8 unk10; /* 1 or -1 */
    u8 unk11; /* the current entry's index */
    u8 unk12; /* the table's count */
    u8 unk13; /* flags: 1, 2 */
} UnkStruct_800448D8;
SIZE_CHECK(UnkStruct_800448D8, 0x14);

/* What func_800449F8 runs on a track: the part known. */
typedef struct UnkStruct_800449F8 {
    u8 unk0[0xC];
    struct {
        u8 unk0; /* 0: the end; 0x32, 0x33, 0x34 */
        u8 unk1;
    } unkC[4];
} UnkStruct_800449F8;
SIZE_CHECK(UnkStruct_800449F8, 0x14); /* (the part known) */

/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_800445B0(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos);
s32 func_80044610(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3); /* (an UnkStruct_80043430) */
void func_80044770(UnkStruct_80044770 *record);
UnkStruct_80043430 *func_800447F0(UnkStruct_8003C2A4 *record);
void func_8004488C(UnkStruct_80019C38 *arg0);
UnkStruct_80044B34 *func_800448D8(UnkStruct_800448D8 *track, s32 index, s32 dir, u8 flags);
void func_80044988(UnkStruct_80044988 *table, UnkStruct_800448D8 *track, u8 forward, s32 index);
void func_800449F8(UnkStruct_800449F8 *arg0, UnkStruct_800448D8 *track);
void func_80044AE8(u32 arg0, u32 arg1, s32 *arg2, u32 *arg3);
s32 func_80044B34(UnkStruct_800449F8 *arg0, UnkStruct_800448D8 *track, s32 arg2, s32 arg3);

#endif /* OBJ_34DB0_H */
