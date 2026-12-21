/* 228E4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_228E4_H
#define OBJ_228E4_H

#include "common.h"
#include "34DB0.h"
#include "A16C.h"
#include "game/object.h"
#include "game/player.h"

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

/* An actor of kind 0x12: the part known. */
typedef struct UnkStruct_80035B7C {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x14];
    UnkStruct_80047088 *unkB4; /* its player */
} UnkStruct_80035B7C;
SIZE_CHECK(UnkStruct_80035B7C, 0xB8); /* (the part known) */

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
    s32 unk54;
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
    UnkStruct_8002AD58 *unk40; /* its target */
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

s32 func_80032F3C(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
s32 func_800357C0(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
s32 func_80036624(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
s32 func_80036E6C(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
s32 func_80037708(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);

#endif /* OBJ_228E4_H */
