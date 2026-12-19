/* The players' objects (4214's D_8009FA58 has one per player): what 356F8
   and 3803C read of them, as far as it is known. */
#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "common.h"
#include "game/object.h"

/* What a player's object's unkAC points to: the part known. */
typedef struct UnkStruct_800471C4 {
    u8 unk0[0x40];
    s32 unk40; /* 0: 30BD0's func_80041880 counts the player's unkC4 */
    u8 unk44[0x14];
    s32 unk58; /* unk58 * unk5C: a bar's length in 0x10000ths (3803C's func_80047F30) */
    s32 unk5C;
    u8 unk60[4];
    u8 unk64; /* below 2: the bar blinks (func_80047F30) */
    u8 unk65[0x3F];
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
    u8 unk0[0x1C];
    s16 unk1C; /* what is left of unk1E (3803C's func_80047F30 draws the ratio) */
    s16 unk1E;
    u8 unk20[0x30];
    u8 unk50[0x50]; /* (48F14's func_8005AB8C) */
    UnkStruct_80044610 unkA0; /* (48F14's func_8005AB8C) */
    UnkStruct_800471C4 *unkAC;
    u8 unkB0[0x14];
    /* an actor: 30BD0's func_80041880 looks for its own (handler
       func_80041B6C) in each player's */
    UnkStruct_8002AD58 *unkC4;
} UnkStruct_80047088;
SIZE_CHECK(UnkStruct_80047088, 0xC8); /* (the part known) */

#endif /* GAME_PLAYER_H */
