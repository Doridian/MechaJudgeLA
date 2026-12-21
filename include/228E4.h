/* 228E4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_228E4_H
#define OBJ_228E4_H

#include "common.h"
#include "1ADB4.h"
#include "34DB0.h"
#include "48F14.h"
#include "A16C.h"
#include "game/object.h"
#include "game/player.h"

/* An actor of kind 9, 0x134 bytes: its handler is func_80032F3C (1ADB4's
   func_8002AE54), which sets it up from an UnkStruct_80032180 (message 2)
   and moves it (message 6, func_800324E0): it flies about a place
   (unkD0), at a height over the ground, after an actor it finds. */
typedef struct UnkStruct_80032F3C {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800600E8 unkA0; /* what it shoots at (func_80060238) */
    UnkStruct_8002AD58 *unkC8; /* what it goes for */
    s32 unkCC; /* its unk8 */
    UnkStruct_80044610 unkD0; /* the place it stays about */
    UnkStruct_80044610 unkDC; /* where it goes (func_800320E4, at random about unkD0); falling (unkFA 3), how fast */
    UnkStruct_80044610 unkE8; /* how it leans */
    s32 unkF4; /* how fast it flies */
    s16 unkF8; /* how fast it turns */
    u8 unkFA; /* 0: after unkC8; 1: to unkDC; 3: it falls; 4: it takes off; 5: it is down */
    u8 unkFB; /* flags: 1, 2, 4, 8 (func_80032180) */
    s16 unkFC; /* how long unkFA is 0, then 1 */
    s16 unkFE;
    s16 unk100; /* how long until unkFA changes */
    s16 unk102; /* how long until it looks for unkC8 again */
    u8 unk104; /* what 3D084's func_8004E80C looks for: its arg3, arg1, arg2, arg4 */
    u8 unk105;
    s16 unk106;
    s16 unk108; /* x 16 */
    s16 unk10A; /* nearer than it (x 16), it turns away */
    s16 unk10C; /* how far from unkD0 it goes: z and x (x 256) */
    s16 unk10E;
    s16 unk110; /* heights over the ground (x 16): the lowest, */
    s16 unk112; /* the highest */
    s16 unk114; /* and the one it keeps */
    s16 unk116; /* how long it still turns away */
    s32 unk118; /* 0x10000 / (unk112 - unk114), in heights */
    s32 unk11C; /* 0x10000 / (unk114 - unk110) */
    UnkStruct_800448D8 unk120; /* its model's track */
} UnkStruct_80032F3C;
SIZE_CHECK(UnkStruct_80032F3C, 0x134);

/* What an UnkStruct_80032F3C is made from (func_80032180). */
typedef struct UnkStruct_80032180 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24; /* its unkA0 */
    u8 unk34; /* its unk104 */
    u8 unk35; /* its unk105 */
    s16 unk36; /* its unk106 */
    u8 unk38; /* its unkFA (2: 1) */
    u8 unk39; /* its unkFB */
    s16 unk3A; /* its unk108 */
    s16 unk3C; /* its unk10A */
    s16 unk3E; /* its unk110 */
    s16 unk40; /* its unk114 */
    s16 unk42; /* its unk112 */
    s16 unk44; /* its unkF8 */
    s16 unk46; /* its unkF4 (x 0x1000 / 300) and unk84 */
    s16 unk48; /* its unk10C (/ 32) */
    s16 unk4A; /* its unk10E (/ 32) */
    s16 unk4C; /* its unkFC (x 75 / 64) */
    s16 unk4E; /* its unkFE (x 75 / 64) */
    s16 unk50; /* with unk39 & 8: where it is, z and x (x 0x200) */
    s16 unk52;
} UnkStruct_80032180;
SIZE_CHECK(UnkStruct_80032180, 0x54);

/* What an UnkStruct_800357C0's unk134 points to, 0xB4 bytes
   (func_800331CC allocates it): the part known. */
typedef struct UnkStruct_80047F30 {
    UnkStruct_80044610 unk0; /* where the first player starts */
    UnkStruct_80044610 unkC; /* where it starts itself: it goes back there to heal */
    s16 unk18; /* how long until it thinks again (func_800336DC); 48F14's func_80061020 clears it */
    u8 unk1A; /* what it does: 2, it stays about unkC (defends); 1, about unk0 (attacks); 0, between them */
    u8 unk1B; /* the side it is against: an actor's unk18 */
    u8 unk1C; /* 0 or 1, at random: which of D_8009AC50 and D_8009AC54 */
    u8 unk1D; /* its unkFA as it was made */
    s16 unk1E; /* its unk1C below it, it goes back to unkC */
    s16 unk20; /* its unkF8 as it was made */
    u8 unk22[2];
    s32 unk24; /* its unkF4 as it was made */
    /* the first 12 as UnkStruct_800471C4's unk0 (48F14's func_80061020,
       func_8006125C, func_80059E9C); unk28[11] counts its falls */
    u16 unk28[16];
    s32 unk48[2]; /* as UnkStruct_800471C4's unk20 (48F14's func_80059E9C): when it first fell, and first took ... */
    UnkStruct_800600E8 unk50; /* two more that shoot, as its unkA0 */
    UnkStruct_800600E8 unk78;
    UnkStruct_8005A0C4 unkA0; /* its health's bar (3803C's func_80047F30) */
} UnkStruct_80047F30;
SIZE_CHECK(UnkStruct_80047F30, 0xB4);

/* An actor of kind 0x25, 0x138 bytes: the kind 9's with an opponent's
   head (4214's D_8009F9EC is it): its handler is func_800357C0, which
   sets it up from an UnkStruct_800331CC. */
typedef struct UnkStruct_800357C0 {
    UnkStruct_80032F3C unk0;
    UnkStruct_80047F30 *unk134;
} UnkStruct_800357C0;
SIZE_CHECK(UnkStruct_800357C0, 0x138);

/* What an UnkStruct_800357C0 is made from (func_800331CC). */
typedef struct UnkStruct_800331CC {
    UnkStruct_80032180 unk0;
    u8 unk54; /* the side it is against (its unk134's unk1B) */
    u8 unk55[3];
    UnkStruct_80060668 unk58; /* its unk134's unk50 */
    UnkStruct_80060668 unk68; /* its unk134's unk78 */
} UnkStruct_800331CC;
SIZE_CHECK(UnkStruct_800331CC, 0x78);

/* An actor of kind 2, 0xFC bytes, a shot: its handler is func_80036624,
   which sets it up from an UnkStruct_8005E47C (func_80035904) and moves
   it (func_80035B7C). */
typedef struct UnkStruct_80036624 {
    UnkStruct_8002AD58 unk0;
    s16 unkA0; /* where it started (/ 256) */
    s16 unkA2;
    s16 unkA4;
    s16 unkA6; /* how far it goes (/ 256) */
    UnkStruct_80044610 unkA8; /* where it was last */
    UnkStruct_80044610 unkB4; /* how it leans */
    s32 unkC0; /* unkC4's unk8 */
    UnkStruct_8002AD58 *unkC4; /* what it goes for */
    UnkStruct_8002AD58 *unkC8; /* whose */
    s32 unkCC; /* its unk8 */
    s16 unkD0; /* its blast's radius (/ 256; 30BD0's func_800410BC) */
    s16 unkD2; /* how fast it gets faster */
    s16 unkD4; /* how fast it goes at most (/ 16) */
    s16 unkD6; /* its angle as it spins */
    u16 unkD8; /* what 3D084's func_8004E80C looks for: its arg2 ... */
    s16 unkDA; /* how long it goes at full speed */
    u8 unkDC; /* its weapon's kind: 0x12 (it splits in three), 0x13, 0x15 (it goes on to another) */
    u8 unkDD; /* ... and its arg1, 0xFF: 5A31C's func_8006C224 looks */
    u8 unkDE[2];
    s32 unkE0; /* 0: straight on; 1: after unkC4; 2: it climbs first; 3: over the ground; 4: it looks for another */
    s32 unkE4; /* flags: 1 (less power the further it is), 2 (it spins) */
    UnkStruct_800448D8 unkE8; /* its model's track */
} UnkStruct_80036624;
SIZE_CHECK(UnkStruct_80036624, 0xFC);

/* An actor of kind 7, 0xD4 bytes, thrown in an arc: its handler is
   func_80036E6C, which sets it up from an UnkStruct_8005EB74
   (func_80036940) and moves it (func_80036BD4). */
typedef struct UnkStruct_80036E6C {
    UnkStruct_8002AD58 unk0;
    UnkStruct_80044610 unkA0; /* how fast it goes */
    s32 unkAC; /* what pulls it down */
    s32 unkB0; /* its blast's radius, or 0: only unkBC is hit */
    u8 unkB4; /* its weapon's kind: 4, 0x14 (four more at the top) */
    u8 unkB5; /* what 2FD70's func_800402DC gives the four */
    u8 unkB6[2];
    s32 unkB8; /* unkBC's unk8 */
    UnkStruct_8002AD58 *unkBC; /* what it was thrown at */
    UnkStruct_8002AD58 *unkC0; /* whose */
    s32 unkC4; /* its unk8 */
    UnkStruct_80044610 unkC8; /* where it was thrown from (unkC0's unk28.unk34) */
} UnkStruct_80036E6C;
SIZE_CHECK(UnkStruct_80036E6C, 0xD4);

/* An actor of kind 0xF, 0xD4 bytes, one that falls and lies there: its
   handler is func_80037708, which sets it up from an UnkStruct_8005ECB8
   (func_80037064) and moves it (func_800371FC). */
typedef struct UnkStruct_80037708 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_80044610 unkA0; /* how fast it goes */
    UnkStruct_80044610 unkAC; /* where it was last */
    s32 unkB8; /* what pulls it down */
    s32 unkBC; /* its blast's radius */
    s32 unkC0;
    s32 unkC4; /* how long it is left; 0: it goes off (5A31C's func_8006BA50) */
    UnkStruct_8002AD58 *unkC8; /* whose */
    s32 unkCC; /* its unk8 */
    u8 unkD0; /* flags: 1, it lies on the ground; 2, it tumbles */
    u8 unkD1; /* its angle as it tumbles (x 16) */
    s16 unkD2; /* how near an actor sets it off (x 16), 0: none */
} UnkStruct_80037708;
SIZE_CHECK(UnkStruct_80037708, 0xD4);

/* An actor of kind 0x12: the part known. */
typedef struct UnkStruct_80035B7C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x14];
    UnkStruct_80047088 *unkB4; /* its player */
} UnkStruct_80035B7C;
SIZE_CHECK(UnkStruct_80035B7C, 0xB8); /* (the part known) */

/* An actor of kind 0x15: the part known. */
typedef struct UnkStruct_800366E8 {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x4C];
    UnkStruct_8002AD58 *unkEC; /* as kind 0x12's unkB4 */
} UnkStruct_800366E8;
SIZE_CHECK(UnkStruct_800366E8, 0xF0); /* (the part known) */

/* What an actor of kind 2 is made from (its handler func_80036624; 48F14's
   func_8005E47C makes one): the part known. */
typedef struct UnkStruct_8005E47C {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80019CA0 *unk24;
    UnkStruct_80044610 *unk28; /* a direction */
    s32 unk2C; /* unk48 x 2, or x 16 without unk4A */
    s32 unk30; /* 1: unk34 is set */
    UnkStruct_8002AD58 *unk34; /* what it goes for */
    UnkStruct_8002AD58 *unk38; /* whose */
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u16 unk48;
    u16 unk4A;
    u8 unk4C;
    u8 unk4D;
    s16 unk4E;
    u8 unk50;
    u8 unk51;
    u8 unk52[2];
    s32 unk54; /* its unkE4 */
    u8 unk58[8];
} UnkStruct_8005E47C;
SIZE_CHECK(UnkStruct_8005E47C, 0x60); /* (the part known) */

/* What an actor of kind 7 is made from (its handler func_80036E6C; 48F14's
   func_8005E9E4 and func_8005EB74 make one): the part known. */
typedef struct UnkStruct_8005EB74 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80019CA0 *unk24;
    UnkStruct_80044610 unk28; /* a direction (48F14's func_8005E624), or 0 */
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    UnkStruct_8002AD58 *unk40; /* what it is thrown at */
    UnkStruct_8002AD58 *unk44; /* whose */
    u8 unk48;
    s8 unk49;
    s8 unk4A;
    u8 unk4B;
} UnkStruct_8005EB74;
SIZE_CHECK(UnkStruct_8005EB74, 0x4C);

/* What an actor of kind 0xF is made from (its handler func_80037708;
   48F14's func_8005ECB8 and func_8005EE04 make one): the part known. */
typedef struct UnkStruct_8005ECB8 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80019CA0 *unk24;
    UnkStruct_80044610 unk28; /* a direction, or 0 */
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    UnkStruct_8002AD58 *unk44; /* whose */
    u8 unk48;
    u8 unk49;
    u16 unk4A;
} UnkStruct_8005ECB8;
SIZE_CHECK(UnkStruct_8005ECB8, 0x4C);

void func_800320E4(UnkStruct_80032F3C *obj);
s32 func_80032180(s32 msg, UnkStruct_80032F3C *obj, UnkStruct_8003AA94 *arg2, s32 arg3);
s32 func_800324E0(s32 msg, UnkStruct_80032F3C *obj, s32 dt);
s32 func_80032F3C(s32 msg, UnkStruct_80032F3C *obj, uintptr_t arg2, s32 arg3);
void func_800330E8(UnkStruct_800357C0 *obj);
s32 func_800331CC(s32 msg, UnkStruct_800357C0 *obj, UnkStruct_8003AA94 *arg2, s32 arg3);
void func_80033608(UnkStruct_800357C0 *obj, UnkStruct_8002AD58 *actor);
void func_800336A8(UnkStruct_800357C0 *obj, UnkStruct_8002AD58 *actor);
void func_800336DC(UnkStruct_800357C0 *obj);
UnkStruct_8003015C *func_80035184(UnkStruct_800357C0 *obj, s32 *dist);
void func_8003526C(UnkStruct_800357C0 *obj);
void func_8003532C(s32 msg, UnkStruct_800357C0 *obj, s32 dt);
void func_80035698(UnkStruct_800357C0 *obj);
s32 func_800357C0(s32 msg, UnkStruct_800357C0 *obj, uintptr_t arg2, s32 arg3);
void func_80035904(UnkStruct_80036624 *obj, UnkStruct_8003AA94 *arg1, s32 arg2);
void func_80035B7C(UnkStruct_80036624 *obj, s32 dt);
s32 func_80036624(s32 msg, UnkStruct_80036624 *obj, uintptr_t arg2, s32 arg3);
void func_80036940(UnkStruct_80036E6C *obj, UnkStruct_8003AA94 *arg1, s32 arg2);
void func_80036AB4(UnkStruct_80036E6C *obj, s32 arg1);
void func_80036BD4(UnkStruct_80036E6C *obj, s32 dt, s32 arg2);
s32 func_80036E6C(s32 msg, UnkStruct_80036E6C *obj, uintptr_t arg2, s32 arg3);
void func_80037064(UnkStruct_80037708 *obj, UnkStruct_8003AA94 *arg1, s32 arg2);
void func_800371FC(UnkStruct_80037708 *obj, s32 dt);
s32 func_80037708(s32 msg, UnkStruct_80037708 *obj, uintptr_t arg2, s32 arg3);

#endif /* OBJ_228E4_H */
