/* 30BD0: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_30BD0_H
#define OBJ_30BD0_H

#include "common.h"
#include "game/object.h"
#include "39C00.h"
#include "A16C.h"
#include "psyq/libgte.h"
#include "text0.h"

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

/* One of an UnkStruct_80043430's particles, 0x1C bytes: in its free list
   (unk64) or its list in use (unk68); func_80042AF4 makes them. */
typedef struct UnkStruct_80042764 {
    struct UnkStruct_80042764 *unk0; /* the next in its list */
    SVECTOR unk4; /* where it is (from the object, / 16); pad: unkC's speed */
    SVECTOR unkC; /* how fast it moves; pad: how fast it slows */
    u8 unk14; /* flags: 1, 2, 4, unk15 to unk17 at their end; 8, 0x10,
                 0x20 going back (func_800428FC) */
    u8 unk15; /* three values, from the object's unk8F to unk94 */
    u8 unk16;
    u8 unk17;
    u16 unk18; /* bits 0 to 12: how long it is left, 0 for ever; 13 to 15 */
} UnkStruct_80042764;
SIZE_CHECK(UnkStruct_80042764, 0x1C);

/* The kind of object of the records of kind 0x5E (34DB0's
   UnkStruct_80044770), 0xAC bytes: func_80043430 sets it from its record
   (34DB0's func_800447F0 allocates it), particles (UnkStruct_80042764),
   at most unk8A of them. */
typedef struct UnkStruct_80043430 {
    UnkStruct_8003C14C unk0;
    UnkStruct_80042764 *unk64; /* the free ones */
    UnkStruct_80042764 *unk68; /* the ones in use */
    UnkStruct_80042764 *unk6C; /* the block of them all */
    s16 unk70;
    s16 unk72; /* pulls on unkC.vy */
    s16 unk74;
    s16 unk76; /* what unkC goes to */
    s16 unk78;
    s16 unk7A;
    s16 unk7C; /* (x unk12 / 4096: the particles' unk12) */
    s16 unk7E; /* the particles' unkC.pad, < 0: a random one up to it */
    s16 unk80; /* how far out they start, -1: unk82 */
    s16 unk82;
    s16 unk84; /* the angles they start at: between unk84 and unk86 */
    s16 unk86;
    s16 unk88; /* how many come at once */
    s16 unk8A; /* how many there can be */
    u8 unk8C; /* flags: 1, 2 (unk8F to unk94) */
    u8 unk8D; /* flags: 1 (func_800441DC), 0x10 and 0x20 */
    s8 unk8E; /* -7 to 7, not 0: the particles' unk18's top bits */
    u8 unk8F; /* the particles' unk15 to unk17: what they start at ... */
    u8 unk90;
    u8 unk91;
    u8 unk92; /* ... and go to */
    u8 unk93;
    u8 unk94;
    u8 unk95;
    s16 unk96; /* how fast they change (func_80043250) */
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0; /* how fast they start, < 0: a random one up to it */
    u8 unkA2; /* 32 - it: how much at random */
    u8 unkA3;
    s16 unkA4; /* how many are in use */
    s16 unkA6; /* how many steps unk8F to unk94 take */
    UnkStruct_80042764 *unkA8; /* unk88 of them, NULL if unk88 >= unk8A */
} UnkStruct_80043430;
SIZE_CHECK(UnkStruct_80043430, 0xAC);

/* An actor kind of 30BD0's (UnkStruct_8002AD58), 0xD0 bytes: its handler
   is func_80041B6C, which sets it up from an UnkStruct_80041488 (message
   2, func_80041488) and moves it (message 6, func_80041880): up and down
   between unkC8 heights, its model's unk4.unk24.unk4 (unk0.unk28), waiting
   at each; command 0x52 sends it to one, 0x53 stops or starts it
   (func_80041728). */
typedef struct UnkStruct_80041B6C {
    UnkStruct_8002AD58 unk0;
    s32 unkA0[3]; /* the heights (x 16, above the ground) */
    s32 unkAC[3]; /* how long it waits at each */
    s32 unkB8; /* how fast it goes up */
    s32 unkBC; /* how fast it goes down */
    s32 unkC0; /* how long it still waits; 0: until a player's unkC4 is it, -1: it moves */
    s16 unkC4; /* message 0xB counts it up to 0x14, message 6 down: while above 0 it waits */
    u8 unkC6; /* flags: 1 and 4 (it waits until a player's unkC4 is it, at each height), 2 (it stops) */
    u8 unkC7; /* what 51FD8's func_8006314C takes with it */
    s8 unkC8; /* how many heights */
    s8 unkC9; /* the height it was last at */
    s8 unkCA; /* the height it goes to */
    s8 unkCB; /* 1: up, 2: down */
    u8 unkCC; /* the base's unk21 while it moves */
    u8 unkCD; /* a sound's id each time it reaches a height (356F8's func_80047284), 0: none */
    u8 unkCE[2];
} UnkStruct_80041B6C;
SIZE_CHECK(UnkStruct_80041B6C, 0xD0);

/* What an UnkStruct_80041B6C is made from (func_80041488). */
typedef struct UnkStruct_80041488 {
    UnkStruct_8002A5F4 unk0;
    s8 unk24; /* its unkC8 */
    s8 unk25; /* the height it starts at, from 1 */
    s16 unk26[3]; /* its unkA0 (/ 16) */
    s16 unk2C[3]; /* its unkAC (x 218 / 256) */
    s16 unk32; /* its unkB8 (x 300 / 16) */
    s16 unk34; /* its unkBC (x 300 / 16) */
    s16 unk36; /* an angle for its matrix (4214's func_800188D0) */
    u8 unk38; /* its unkC6 */
    u8 unk39; /* its unkC7 */
    u8 unk3A; /* its unkCD */
    u8 unk3B;
} UnkStruct_80041488;
SIZE_CHECK(UnkStruct_80041488, 0x3C); /* (the part known) */

/* An actor kind of 30BD0's (UnkStruct_8002AD58), 0xA4 bytes: its handler
   is func_80041C6C, which sets it up from an UnkStruct_80041CC8. */
typedef struct UnkStruct_80041C6C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0; /* what 51FD8's func_8006314C takes with it */
    u8 unkA1[3];
} UnkStruct_80041C6C;
SIZE_CHECK(UnkStruct_80041C6C, 0xA4);

/* What an UnkStruct_80041C6C is made from (func_80041C6C's message 2, at
   0x80041CC8). */
typedef struct UnkStruct_80041CC8 {
    UnkStruct_8002A5F4 unk0;
    s16 unk24; /* two angles for its matrix (4214's func_800188D0) */
    s16 unk26;
    s16 unk28; /* how high above the ground (x 16) */
    u8 unk2A; /* its unkA0 */
    u8 unk2B;
} UnkStruct_80041CC8;
SIZE_CHECK(UnkStruct_80041CC8, 0x2C); /* (the part known) */

/* An actor kind of 30BD0's (UnkStruct_8002AD58), 0x120 bytes, of kind
   0x22 (its unk16, func_80041DC4): its handler is func_80042330, which sets
   it up from an UnkStruct_80041E0C (func_80041E0C) and, while unkA0 has
   1, draws it (func_80042128): a rectangle of 4 x 2 quadrilaterals
   between 5 x 3 points (unkA8). */
typedef struct UnkStruct_80042330 {
    UnkStruct_8002AD58 unk0;
    u8 unkA0; /* flags: 1, it is drawn (func_80041DC4 sets it); 2, while D_8009FAC8 isn't 0 */
    u8 unkA1; /* flags: 1, drawn from behind too */
    s16 unkA2; /* how far its corners are from its middle (x 16: what A16C's func_80019E70 takes) */
    s16 unkA4; /* what func_80041DC4 sets it with, -10: none; it stops when 4214's D_8009F9B4 is another */
    u8 unkA6[2];
    SVECTOR unkA8[15]; /* its points, by rows of three from the top */
} UnkStruct_80042330;
SIZE_CHECK(UnkStruct_80042330, 0x120);

/* What an UnkStruct_80042330 is made from (func_80041E0C). */
typedef struct UnkStruct_80041E0C {
    UnkStruct_8002A5F4 unk0;
    u16 unk24; /* how wide (read as an s16) */
    u16 unk26; /* how high (read as an s16) */
    s16 unk28; /* three angles for its matrix (4214's func_800188D0) */
    s16 unk2A;
    s16 unk2C;
    s16 unk2E; /* how high above the ground (x 16) */
    u8 unk30; /* its unkA1 */
    u8 unk31;
} UnkStruct_80041E0C;
SIZE_CHECK(UnkStruct_80041E0C, 0x34); /* (the part known) */

/* What an UnkStruct_800426A8 is made from (func_80042504). */
typedef struct UnkStruct_80042504 {
    UnkStruct_8002A5F4 unk0;
    u8 unk24; /* its unkA0 */
    u8 unk25;
    u8 unk26; /* its unkA2 */
    u8 unk27; /* its unkA3 */
    s32 unk28; /* its unkA4 */
    u8 unk2C[8]; /* its unkA8 */
    UnkStruct_8004EDC8 unk34[8]; /* its unkB0 */
} UnkStruct_80042504;
SIZE_CHECK(UnkStruct_80042504, 0x54);

void func_800403D0(UnkStruct_80040E60 *obj);
s32 func_80040550(UnkStruct_80040E60 *obj, s32 n);
void func_80040600(UnkStruct_80040E60 *obj, s32 d0, s32 d1, s32 d2);
u8 func_80040734(UnkStruct_80040E60 *obj, UnkStruct_80044610 *pos);
intptr_t func_80040874(s32 msg, UnkStruct_8003C14C *arg1, uintptr_t arg2, s32 arg3);
void func_80040A00(UnkStruct_8003C14C *list, s32 arg1);
void func_80040DCC(UnkStruct_80040DCC *record);
UnkStruct_80040E60 *func_80040E60(UnkStruct_80040DCC *record);
void func_80041070(UnkStruct_80019C38 *arg0);
UnkStruct_80042764 *func_80042764(UnkStruct_80043430 *obj);
void func_80042788(UnkStruct_80043430 *obj, UnkStruct_80042764 *p);
void func_800427A8(UnkStruct_80043430 *obj, UnkStruct_80042764 *prev, UnkStruct_80042764 *p);
void func_800427E8(UnkStruct_80043430 *obj);
void func_80042844(UnkStruct_80043430 *obj);
void func_80042864(UnkStruct_80042764 *p, s32 n);
void func_800428FC(UnkStruct_80043430 *obj, UnkStruct_80042764 *p, s32 d0, s32 d1, s32 d2);
void func_80042AF4(UnkStruct_80043430 *obj, UnkStruct_80042764 *arg1, s32 arg2);
void func_80043250(UnkStruct_80043430 *obj);
u8 func_80043430(UnkStruct_80043430 *obj, UnkStruct_8003C2A4 *arg1);
s32 func_800437E8(UnkStruct_80043430 *obj, s32 dt);
s32 func_80043CA8(UnkStruct_80043430 *obj, s32 dt);
void func_80041488(UnkStruct_80041B6C *obj, UnkStruct_8003AA94 *arg, s32 arg3);
void func_80041728(UnkStruct_80041B6C *obj);
s32 func_80041880(UnkStruct_80041B6C *obj, s32 dt);
s32 func_80041B6C(s32 msg, UnkStruct_80041B6C *obj, uintptr_t arg2, s32 arg3);
s32 func_80041C6C(s32 msg, UnkStruct_80041C6C *obj, uintptr_t arg2, s32 arg3);
void func_80041DC4(UnkStruct_8002AD58 *obj, s32 arg1);
s32 func_80041E0C(s32 msg, UnkStruct_80042330 *obj, UnkStruct_8003AA94 *arg2, s32 arg3);
void func_80042004(s32 uv, UnkStruct_8001047C *pts, u8 *flags);
void func_80042128(UnkStruct_80042330 *obj);
void func_8004228C(UnkStruct_80042330 *obj, s32 dt);
s32 func_80042330(s32 msg, UnkStruct_80042330 *obj, uintptr_t arg2, s32 arg3);
void func_800423F0(UnkStruct_800426A8 *obj);
s32 func_80042470(s32 msg, UnkStruct_800426A8 *obj);
s32 func_80042504(s32 msg, UnkStruct_800426A8 *obj, UnkStruct_8003AA94 *arg2, s32 arg3);
void func_800425BC(UnkStruct_800426A8 *obj);
s32 func_800426A8(s32 msg, UnkStruct_800426A8 *obj, uintptr_t arg2, s32 arg3);
void func_800441DC(UnkStruct_8003C14C *list, s32 dt);

/* What func_800410BC sends an actor it hits (message 9). */
typedef struct UnkStruct_800410BC {
    s32 unk0;                   /* the source's unk14, or 0 */
    UnkStruct_80044610 *unk4;   /* where it went off */
    UnkStruct_8002AD58 *unk8;   /* its source, or NULL */
    s16 unkC;                   /* 1 when there is an inner radius (D_8009F324) */
    u16 unkE;                   /* how much: power at the centre, 0 at the radius */
} UnkStruct_800410BC;
SIZE_CHECK(UnkStruct_800410BC, 0x10);

void func_800410BC(UnkStruct_80044610 *pos, s32 power, s32 radius, UnkStruct_8002AD58 *src);
void func_800413EC(UnkStruct_80044610 *pos, s32 power, s32 radius, s32 inner, UnkStruct_8002AD58 *src, s32 mode);
void func_80041428(UnkStruct_80044610 *pos, s32 power, s32 radius, s32 inner, UnkStruct_80044610 *dir, s32 ahead,
                   UnkStruct_8002AD58 *src);

#endif /* OBJ_30BD0_H */
