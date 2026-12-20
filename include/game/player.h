/* The players' objects (4214's D_8009FA58 has one per player): what 356F8
   and 3803C read of them, as far as it is known. */
#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "common.h"
#include "game/object.h"

/* A bar (48F14's func_8005A0C4 sets it up, func_8005A190 sets its value;
   D_8009AFA0 is one as it starts): 0x14 bytes. */
typedef struct UnkStruct_8005A0C4 {
    s32 unk0; /* its maximum */
    s32 unk4; /* its value, from 0 */
    s32 unk8; /* 0x600000 / unk0: unk4 * unk8, its length in 0x10000ths
                 (3803C's func_80047F30) */
    s32 unkC; /* unk0 / 3 */
    /* 2: unk4 at unkC or more; 1: below it; 0: none left (func_8005A190);
       below 2: it blinks (func_80047F30) */
    u8 unk10;
    u8 unk11[2];
    u8 unk13; /* what 356F8's func_80046C84 plays when unk10 goes down */
} UnkStruct_8005A0C4;
SIZE_CHECK(UnkStruct_8005A0C4, 0x14);

/* What a player's object's unkAC points to: the part known. */
typedef struct UnkStruct_800471C4 {
    /* counts (48F14's func_80059E9C returns them by index, 0 to 11): two
       for each sort of 48F14's makers' actors (their tACT records' unk1D,
       1 to 4: unk0[2 * (sort - 1)] by func_80061020, the next by
       func_8006125C) */
    u16 unk0[12];
    u8 unk18[8];
    s32 unk20[4]; /* (48F14's func_80059E9C: 15 to 18; 19, the last two's sum) */
    u8 unk30[0x10];
    s32 unk40; /* 0: 30BD0's func_80041880 counts the player's unkC4 */
    u8 unk44[0x10];
    /* its bars (48F14's func_8005A190 takes an index: 0 is all it is
       given) */
    UnkStruct_8005A0C4 unk54[1];
    u8 unk68[0x1C];
    s16 unk84[3]; /* (48F14's func_8005D8F4 counts them down) */
    s16 unk8A[3]; /* above 0: 48F14's shield is the stronger kind (func_8005D3FC) */
    u8 unk90[0x14];
    u8 unkA4; /* the index of the name func_80047F30 shows (3803C's D_8009F348) */
    u8 unkA5[9];
    s16 unkAE; /* above 0: func_80047F30 shows the name */
    u8 unkB0[0x11];
    s8 unkC1; /* the player: 0 or 1 */
    u8 unkC2[0x23E];
    /* an actor of 30BD0's (UnkStruct_800426A8): func_800423F0 sets it,
       func_80042470 clears it; 3D084's func_8004EDC8 shows its places */
    struct UnkStruct_800426A8 *unk300;
    u8 unk304[0x22];
    s16 unk326; /* above 0: func_80047F30's bar blinks blue */
} UnkStruct_800471C4;
SIZE_CHECK(UnkStruct_800471C4, 0x328); /* (the part known) */

/* A player's object: the part known. */
typedef struct UnkStruct_80047088 {
    u8 unk0[0x18];
    u8 unk18; /* the actor's unk18 (48F14's func_80061020, func_8006125C) */
    u8 unk19[3];
    s16 unk1C; /* what is left of unk1E (3803C's func_80047F30 draws the ratio) */
    s16 unk1E;
    u8 unk20[0x30];
    u8 unk50[0x50]; /* (48F14's func_8005AB8C) */
    UnkStruct_80044610 unkA0; /* (48F14's func_8005AB8C) */
    UnkStruct_800471C4 *unkAC;
    s16 unkB0; /* its heading (48F14's func_80058714, func_8005A934) */
    u8 unkB2[0x12];
    /* an actor: 30BD0's func_80041880 looks for its own (handler
       func_80041B6C) in each player's */
    UnkStruct_8002AD58 *unkC4;
} UnkStruct_80047088;
SIZE_CHECK(UnkStruct_80047088, 0xC8); /* (the part known) */

#endif /* GAME_PLAYER_H */
