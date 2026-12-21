/* 1ADB4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_1ADB4_H
#define OBJ_1ADB4_H

#include "common.h"
#include "game/object.h"
#include "30BD0.h"
#include "34DB0.h"
#include "3D084.h"
#include "48F14.h"

/* A pickup (kind 0x10; its handler is func_8003015C, func_8002FA20 sets it
   up from an UnkStruct_8002FA20): a player that stands in its box, unkB4
   either side of it, gets what its unkC8 says (func_8002FC90). */
typedef struct UnkStruct_8003015C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x14];
    UnkStruct_80044610 unkB4; /* its box */
    s32 unkC0; /* which of an actor's fields is unkC4's (func_8002F8B8) */
    s16 unkC4;
    u16 unkC6; /* its angle */
    /* flags: func_8002FC90's; 0x2000000, its text runs too (3D084's
       func_8004D958) */
    s32 unkC8;
    s32 unkCC; /* how often it gives */
    s32 unkD0; /* how long since it did */
    s32 unkD4; /* how fast it turns */
} UnkStruct_8003015C;
SIZE_CHECK(UnkStruct_8003015C, 0xD8);

/* What an UnkStruct_8003015C is made from. */
typedef struct UnkStruct_8002FA20 {
    UnkStruct_8002A5F4 unk0;
    s8 unk24; /* the ground it is above (GROUND_KIND) */
    u8 unk25; /* its unkC0 */
    s16 unk26; /* its unkC4 */
    s16 unk28; /* how high above the ground (x 16) */
    s16 unk2A; /* its unkB4 (x 16) */
    s16 unk2C;
    s16 unk2E;
    s32 unk30; /* 300 / its unkCC */
    s32 unk34; /* its unkC8 */
    s16 unk38; /* its angle, or negative: it turns */
    s16 unk3A; /* how fast (x 218) */
} UnkStruct_8002FA20;
SIZE_CHECK(UnkStruct_8002FA20, 0x3C);

/* A place that gives a player something (kind 0x20; its handler is
   func_80030960, func_800302E8 sets it up from an UnkStruct_800302E8): it
   opens as one comes near, and closes when it has given it. */
typedef struct UnkStruct_80030960 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800448D8 unkA0; /* its animation */
    s32 unkB4; /* what it gives: func_8002FC90's flags */
    u8 unkB8[2];
    s16 unkBA; /* what func_8002F8B8 looks for, and where */
    u8 unkBC;
    u8 unkBD; /* 0 closed, 1 opening, 2 open, 3 closing, 4 closed for unkC0, 5 giving */
    s16 unkBE; /* how long it stays closed (x 300), negative: for good */
    s32 unkC0;
    s16 unkC4; /* how much it gives */
    s16 unkC6; /* how near it opens (x 16) */
    s16 unkC8; /* unkD4's angle */
    u8 unkCA[2];
    s16 unkCC; /* how long it still gives, from 400 */
    u8 unkCE[2];
    UnkStruct_8002AD58 *unkD0; /* whom it gives it to */
    UnkStruct_8003CF6C unkD4; /* what it shows, turning */
    UnkStruct_800448D8 unk120; /* its animation */
} UnkStruct_80030960;
SIZE_CHECK(UnkStruct_80030960, 0x134);

/* What an UnkStruct_80030960 is made from. */
typedef struct UnkStruct_800302E8 {
    UnkStruct_8002A5F4 unk0;
    s8 unk24; /* the ground it is on (GROUND_KIND) */
    u8 unk25; /* its unkBC */
    s16 unk26; /* its unkBA */
    s16 unk28; /* how high above the ground (x 16) */
    s16 unk2A; /* its unkC6 */
    s32 unk2C; /* its unkB4 */
    s16 unk30; /* its angle */
    s16 unk32; /* its unkBE */
    s16 unk34; /* its unkC4 */
    u8 unk36[2];
} UnkStruct_800302E8;
SIZE_CHECK(UnkStruct_800302E8, 0x38);

/* An actor with an animation and nothing else (kind 0xD; its handler is
   func_8002DB9C, func_8002DAA4 sets it up from an UnkStruct_8002DAA4). */
typedef struct UnkStruct_8002DB9C {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800448D8 unkA0; /* its animation */
} UnkStruct_8002DB9C;
SIZE_CHECK(UnkStruct_8002DB9C, 0xB4);

/* What an UnkStruct_8002DB9C is made from. */
typedef struct UnkStruct_8002DAA4 {
    UnkStruct_8002A5F4 unk0;
    s32 unk24; /* how high above the ground */
    s16 unk28; /* its angle */
    s16 unk2A; /* the ground it is on (GROUND_KIND) */
} UnkStruct_8002DAA4;
SIZE_CHECK(UnkStruct_8002DAA4, 0x2C);

/* What stands on the ground (kind 0xB; its handler is func_8002DEA8,
   func_8002DC94 sets it up): on its own, from an UnkStruct_8002DC94, or as
   the base of a kind 8, 0x21 or 0x24 (unkB4), from its
   UnkStruct_8002C584. */
typedef struct UnkStruct_8002DEA8 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800448D8 unkA0; /* its animation */
    struct UnkStruct_8002D664 *unkB4; /* whose base it is, or NULL */
} UnkStruct_8002DEA8;
SIZE_CHECK(UnkStruct_8002DEA8, 0xB8);

/* What an UnkStruct_8002DEA8 of its own is made from. */
typedef struct UnkStruct_8002DC94 {
    UnkStruct_8002A5F4 unk0;
    s8 unk24; /* the ground it is on (GROUND_KIND) */
    u8 unk25; /* flags: 1, it leans as the ground does */
    s16 unk26; /* its angle */
    s32 unk28; /* how high above the ground */
} UnkStruct_8002DC94;
SIZE_CHECK(UnkStruct_8002DC94, 0x2C);

/* What turns towards what it aims at (kinds 6, 8, 0x1E, 0x21 and 0x24; its
   handler is func_8002D664, func_8002C584 sets it up from an
   UnkStruct_8002C584).  Kinds 8, 0x21 and 0x24 stand on a base (unk104),
   0x21 with another of kind 6 (unk100); a kind 0x24 belongs to a player
   that comes near it (func_8002D1A0). */
typedef struct UnkStruct_8002D664 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800600E8 unkA0; /* what it shoots with */
    UnkStruct_800448D8 unkC8; /* its animation */
    s16 unkDC; /* what it looks for (3D084's func_8004E80C; func_8002CB20) */
    u8 unkDE; /* and how: 0, nothing */
    /* flags: 1, it aims; 2, it turns round and round; 4, neither; 8, it
       aims up and down too; 0x10, at what its unkA0 found; 0x20, it is in 51FD8's table
       (func_8006314C); 0x40, no further than 0x300 from unkEC */
    u8 unkDF;
    UnkStruct_8002AD58 *unkE0; /* what it aims at */
    s32 unkE4; /* its unk8 */
    s16 unkE8; /* how fast it turns */
    s16 unkEA; /* how far it looks (x 16) */
    s16 unkEC; /* its angle at rest */
    u8 unkEE[2];
    s16 unkF0; /* how long until it looks again (from 1500); with unkDF 2, its other angle */
    s16 unkF2; /* its angle */
    s16 unkF4; /* and up or down */
    /* kind 0x24: the two players' unk18, the unk23 each gives it, and what
       it adds to unk92 and unk93 (x unkFE) */
    u8 unkF6;
    u8 unkF7;
    u8 unkF8;
    u8 unkF9;
    u8 unkFA;
    u8 unkFB;
    s16 unkFC; /* kind 0x24: how near a player takes it (x 16) */
    u8 unkFE; /* kind 0x24: 0, nobody's; 1, unkF6's; 2, unkF7's */
    u8 unkFF;
    struct UnkStruct_8002D664 *unk100; /* kind 0x21: the other, and the other's the first */
    UnkStruct_8002DEA8 *unk104; /* its base */
    UnkStruct_8003CDAC *unk108[4]; /* kind 0x1E: its models (command 0x2E) */
} UnkStruct_8002D664;
SIZE_CHECK(UnkStruct_8002D664, 0x118);

/* What an UnkStruct_8002D664 is made from (and its base, func_8002DC94). */
typedef struct UnkStruct_8002C584 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24; /* its unkA0's */
    s8 unk34; /* the ground it is on (GROUND_KIND) */
    u8 unk35; /* its unkDE */
    s16 unk36; /* its unkDC */
    s16 unk38; /* its angle */
    s16 unk3A; /* how high above the ground (x 16) */
    s16 unk3C; /* how fast it turns */
    s16 unk3E; /* its unkEA */
    /* flags: 1, 4: it aims; 1, not yet (its unkDF 0x10); 2, up and down
       too; 8, it turns round and round; 0x10, its unkDF 0x20; 0x20, its
       unkDF 0x40; 0x40, its base's unk20 is 0, 0x80, its own */
    u8 unk40;
    u8 unk41;
    s16 unk42; /* kind 0x21: the other's angle */
    u8 unk44; /* the base's flags (UnkStruct_8002DC94's unk25) */
    u8 unk45;
    s16 unk46; /* the base's angle */
    u8 unk48; /* its unkF6 to unkFC */
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    s16 unk4E;
} UnkStruct_8002C584;
SIZE_CHECK(UnkStruct_8002C584, 0x50);

/* The models of a kind 0x1E, as its UnkStruct_80060F34 lists them. */
typedef struct UnkStruct_8002C584_108 {
    u32 unk0;
    UnkStruct_80060FAC unk4; /* its first */
    UnkStruct_80060FAC unkC;
    UnkStruct_80060FAC unk14[3]; /* the others command 0x2E gives it */
} UnkStruct_8002C584_108;
SIZE_CHECK(UnkStruct_8002C584_108, 0x2C);

/* (The ground an actor stands on, for 550BC's func_80067684: -1, -2 or
   from 0, as a record has it.) */
#define GROUND_KIND(k) ((k) == 0 ? -1 : (k) == 1 ? -2 : (k) - 2)

void func_8002A5B4(UnkStruct_8002AD58 *arg0, s32 index);
void func_8002A5F4(UnkStruct_8002AD58 *obj, UnkStruct_8004D444 *def);
s32 func_8002A810(UnkStruct_8002AD58 *obj, u8 arg1, u8 arg2);
s32 func_8002A940(UnkStruct_8002AD58 *obj, UnkStruct_800410BC *msg);
s32 func_8002AA1C(s32 msg, UnkStruct_8002AD58 *obj, UnkStruct_8002AD58 *hit);
s32 func_8002AB8C(UnkStruct_8002AD58 *obj, u32 what);
s32 func_8002ACB4(UnkStruct_8002AD58 *obj, u8 arg1);
/* The actors' default handler (a kind's handler passes it what it doesn't
   handle): message 1, the base's size; 2, func_8002A5F4. */
s32 func_8002AD58(s32 msg, UnkStruct_8002AD58 *obj, uintptr_t arg2, s32 arg3);
/* The handler of the actors of kind `kind` (48F14's func_80060E74 makes
   it an UnkStruct_8004D444's). */
s32 (*func_8002AE54(u8 kind))(s32, UnkStruct_8002AD58 *, uintptr_t, s32);
/* (3D084's func_8004DC64, for message 0x7C.) */
void func_80031BEC(s32 key, s32 what, s32 arg);
void func_8002C584(UnkStruct_8002D664 *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_8002CB20(UnkStruct_8002D664 *obj);
s32 func_8002CC30(UnkStruct_8002D664 *obj, s32 dt);
void func_8002D1A0(UnkStruct_8002D664 *obj, UnkStruct_8002AD58 *other);
s32 func_8002D664(s32 msg, UnkStruct_8002D664 *obj, uintptr_t arg2, s32 arg3);
s32 func_8002DAA4(UnkStruct_8002DB9C *obj, UnkStruct_8004D444 *def, s32 arg2);
s32 func_8002DB9C(s32 msg, UnkStruct_8002DB9C *obj, uintptr_t arg2, s32 arg3);
s32 func_8002DC94(UnkStruct_8002DEA8 *obj, UnkStruct_8004D444 *def, s32 arg2);
s32 func_8002DEA8(s32 msg, UnkStruct_8002DEA8 *obj, uintptr_t arg2, s32 arg3);
u8 func_8002F8B8(u8 how, s16 what, UnkStruct_8002AD58 *other, u8 pressed);
void func_8002FA20(UnkStruct_8003015C *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_8002FC90(UnkStruct_8002AD58 *actor, s32 flags, s32 amount, s32 *left, s32 *period);
s32 func_8002FF6C(UnkStruct_8003015C *obj, UnkStruct_8002AD58 *other);
void func_80030060(UnkStruct_8003015C *obj, UnkStruct_8002AD58 *other);
s32 func_8003015C(s32 msg, UnkStruct_8003015C *obj, uintptr_t arg2, s32 arg3);
void func_800302E8(UnkStruct_80030960 *obj, uintptr_t arg1, s32 arg2);
void func_80030498(UnkStruct_80030960 *obj, UnkStruct_8002AD58 *other);
s32 func_800306A0(UnkStruct_80030960 *obj, s32 dt);
s32 func_80030960(s32 msg, UnkStruct_80030960 *obj, uintptr_t arg2, s32 arg3);
void func_80031690(UnkStruct_8002AD58 *obj);

#endif /* OBJ_1ADB4_H */
