/* The players' objects (4214's D_8009FA58 has one per player): what 356F8
   and 3803C read of them, as far as it is known. */
#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

#include "common.h"
#include "game/object.h"
#include "game/model.h"
#include "34DB0.h"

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

/* A button action (41EA0's func_8005780C steps it): the part known. */
typedef struct UnkStruct_8005780C {
    u32 unk0; /* the buttons */
    s32 unk4; /* 0: pressed again, 1: just released, 2: up, 3: held */
} UnkStruct_8005780C;
SIZE_CHECK(UnkStruct_8005780C, 8);

/* What a player bumps into things with (its unkEC in its 0x328 bytes;
   41EA0's func_800518A8 fills the corners). */
typedef struct UnkStruct_800518A8 {
    SVECTOR unk0[4]; /* four corners around the model */
    UnkStruct_80044610 unk20[4]; /* where they are */
    /* what it stands on (its unkC4), when func_80053514 last followed it:
       its x, z and heading, and the player's x and z then */
    s32 unk50;
    s32 unk54;
    s16 unk58;
    s8 unk5A;
    s8 unk5B;
    s32 unk5C;
    s32 unk60;
    UnkStruct_80044610 unk64; /* a push, added to the next move (func_80052550) */
    UnkStruct_80044610 unk70; /* how it moves */
    UnkStruct_80044610 unk7C; /* the ground's normal: (0, 0x10000, 0) at first */
} UnkStruct_800518A8;
SIZE_CHECK(UnkStruct_800518A8, 0x88);

/* What a player is made from (its handler's message 2, as an
   UnkStruct_8004D444's unk8): func_800573A4, func_800579D4. */
typedef struct UnkStruct_800573A4 {
    UnkStruct_8002A5F4 unk0;
    s16 unk24; /* its heading; negative: it starts as unkAD 1 */
    s8 unk26; /* 0, 1 or more: func_80067684's second argument */
    s8 unk27; /* which player, -1: the first free */
} UnkStruct_800573A4;
SIZE_CHECK(UnkStruct_800573A4, 0x28);

/* What a player's object's unkAC points to, 0x328 bytes: the part known. */
typedef struct UnkStruct_800471C4 {
    /* counts (48F14's func_80059E9C returns them by index, 0 to 11): two
       for each sort of 48F14's makers' actors (their tACT records' unk1D,
       1 to 4: unk0[2 * (sort - 1)] by func_80061020, the next by
       func_8006125C); 41EA0's func_800579D4 clears them and the four
       after them) */
    u16 unk0[16];
    s32 unk20[4]; /* (48F14's func_80059E9C: 15 to 18; 19, the last two's sum) */
    u32 unk30; /* the buttons held (41EA0's func_80055E10) */
    /* four button actions (func_80055E10 steps them with func_8005780C);
       unk3C's unk4 0: 30BD0's func_80041880 counts the player's unkC4 */
    UnkStruct_8005780C unk34;
    UnkStruct_8005780C unk3C;
    UnkStruct_8005780C unk44; /* unk4 0: the next of unkA4's (func_800569EC) */
    UnkStruct_8005780C unk4C; /* its unk4 the same as unkA5: func_80055E10 */
    /* its bars (48F14's func_8005A190 takes an index: 0 is all it is
       given) */
    UnkStruct_8005A0C4 unk54[1];
    s32 unk68; /* unk6C's unk8: another, it has gone (5A31C's func_8006C3E0) */
    UnkStruct_8002AD58 *unk6C; /* an actor it aims at (5A31C's func_8006C34C) */
    UnkStruct_8002AD58 *unk70; /* one func_8006C34C passes over */
    u8 unk74[4];
    s32 unk78[3]; /* the weapons': time until each fires again (5A31C's func_8006BA50, func_8006C3E0) */
    /* what each has left, then of the stronger kind (48F14's
       func_8005D8F4 counts them down; above 0, 48F14's shield is the
       stronger kind: func_8005D3FC) */
    s16 unk84[6];
    u8 unk90[3]; /* the weapons: entries of 5A31C's D_800A3340, by
                    their unk0; D_8009FA94's unk28, three of the six per
                    player (func_800573A4) */
    u8 unk93[3]; /* how many shots until each waits longer (func_8006BA50) */
    u8 unk96[2];
    UnkStruct_8002AD58 *unk98; /* what the third weapon fired last, to set off (func_8006BA50) */
    s32 unk9C; /* its unk8 */
    u16 unkA0;
    s16 unkA2; /* counted down (func_800569EC); 0 to 0x1C2 as it is hit (func_80058210) */
    u8 unkA4; /* how the view follows it: the index in D_8009AEC4, and of the
                 name func_80047F30 shows (3803C's D_8009F348) */
    u8 unkA5;
    s8 unkA6; /* the view's place now (in its D_8009AEC4's unk0) */
    s8 unkA7; /* the one it tries */
    s16 unkA8; /* (41EA0's func_8005678C) */
    s16 unkAA; /* counted up to 0x78 */
    s8 unkAC; /* its view (4214's func_80017B60, from 48F14's func_80058C3C) */
    s8 unkAD; /* 0 or 1: what it is, func_800549F0's or func_80053A74's */
    s16 unkAE; /* above 0: func_80047F30 shows the name */
    UnkStruct_80044610 unkB0; /* the view's offset (func_800569EC) */
    s32 unkBC; /* how far from unkAD 0 (0) to 1 (0x10000): what is drawn (48F14's
                  func_800597C0) */
    s8 unkC0; /* 1 or -1: unkBC goes up or down */
    s8 unkC1; /* the player: 0 or 1 (41EA0's func_800579D4) */
    s16 unkC2;
    UnkStruct_80044610 unkC4; /* where it starts (48F14's func_80058714) */
    s16 unkD0; /* below 0x100: 41EA0's func_80057358 adds to it */
    s16 unkD2; /* its heading there; negative: minus it, with unkAD and unk2FD 1 */
    s32 unkD4; /* the height the view follows (func_80056530), and how fast */
    s32 unkD8;
    s16 unkDC;
    u8 unkDE; /* not 0: 48F14's func_80058D78 does less, and clears it */
    u8 unkDF; /* func_800579D4 clears it */
    UnkStruct_80044610 unkE0; /* added to its place once (func_80055988; 280BC's
                                 func_8003A160 pushes it) */
    UnkStruct_800518A8 unkEC;
    s16 unk174[2]; /* counted down: each of unk178 kicks back; 0x84 when
                       the second weapon fires (5A31C's func_8006ACB0) */
    /* two models of its own: their points (41EA0's func_80052D7C) */
    UnkStruct_8003CF6C unk178[2];
    UnkStruct_8003CF6C unk210; /* another, with unkDC's matrix, drawn with them (48F14's func_800597C0) */
    /* a copy of the player's model's matrix and place (41EA0's
       func_8005220C), and sizes (func_800518A8) */
    UnkStruct_8003CF6C unk25C;
    UnkStruct_8003CDAC unk2A8; /* what unk25C is made of (func_800516A0) */
    UnkStruct_80013F08 unk2E4; /* and its point and size (func_800518A8) */
    s8 unk2FC; /* which of unk178 fires (0 or 1: 48F14's func_800596C4, 5A31C's func_8006B23C), or negative */
    s8 unk2FD; /* what unkAD is to be */
    s16 unk2FE; /* counted down, from 3000 (41EA0's func_80056994) */
    /* an actor of 30BD0's (UnkStruct_800426A8): func_800423F0 sets it,
       func_80042470 clears it; 3D084's func_8004EDC8 shows its places */
    struct UnkStruct_800426A8 *unk300;
    UnkStruct_80044610 unk304; /* the place the map is drawn from while the game is stopped (14FA8's func_800267C8) */
    s8 unk310; /* not 0: 48F14's func_8005AB8C draws less, 41EA0's func_80055E10 reads no buttons */
    s8 unk311; /* an entry of D_8009AD08 for the view, 0: none (func_800569EC) */
    s8 unk312; /* the pause menu's item, -1: it isn't open (14FA8's func_800260B8) */
    u8 unk313; /* the step of D_800A2290 (func_80056994) */
    s16 unk314; /* how fast unk304 moves along z and x (-0x200 to 0x200) */
    s16 unk316;
    s16 unk318; /* above 0: it isn't drawn (48F14's func_800597C0); 1200 or 150 when it goes (func_80058D78) */
    s16 unk31A; /* counted down, from 600 (func_800584BC, 48F14's func_800588D4) */
    UnkStruct_8005780C unk31C;
    s16 unk324; /* above 0: its unk93 flickers (48F14's func_800597C0) */
    s16 unk326; /* above 0: func_80047F30's bar blinks blue */
} UnkStruct_800471C4;
SIZE_CHECK(UnkStruct_800471C4, 0x328); /* (41EA0's func_800579D4 allocates 0x328) */

/* A player's object: an actor of kind 1 (the base's unk16) on the 0xA0
   base, 0xF4 bytes (its handler, 48F14's func_8005908C, answers message 1
   with 0xF4; 41EA0's func_800579D4, its message 2, passes it to 1ADB4's
   func_8002AD58 to set up the base and allocates unkAC); 41EA0's
   functions take it: the part known. */
typedef struct UnkStruct_80047088 {
    UnkStruct_8002AD58 unk0; /* unk1C, unk1E: what is left of its health
                                and the most (3803C's func_80047F30 draws
                                the ratio) */
    /* where it faces: 3D084's func_8004E5F0 reads it for kind 1 in place
       of the base's unk78 (48F14's func_8005AB8C) */
    UnkStruct_80044610 unkA0;
    UnkStruct_800471C4 *unkAC; /* 0x328 bytes of its own (func_800579D4) */
    s16 unkB0; /* its heading (48F14's func_80058714, func_8005A934; 41EA0's func_8005678C) */
    s16 unkB2;
    s16 unkB4;
    s8 unkB6; /* frames over (48F14's func_800588D4): modulo 8 */
    s8 unkB7; /* modulo 2 */
    u8 unkB8; /* flags: the low three bits a side it hit (func_80052708), 0x10 (func_80051EB8) */
    u8 unkB9; /* flags: 1 */
    u8 unkBA;
    u8 unkBB;
    u8 unkBC[2];
    s16 unkBE; /* its companion's (unkDC) angles past its own */
    s16 unkC0;
    u8 unkC2; /* counted down, from 10 (func_800549F0) */
    u8 unkC3;
    /* an actor: 30BD0's func_80041880 looks for its own (handler
       func_80041B6C) in each player's; func_800579D4 clears it;
       what it stands on, func_80053514 */
    UnkStruct_8002AD58 *unkC4;
    UnkStruct_800448D8 unkC8; /* its animation: unkC its model's frame */
    struct UnkStruct_80052D7C *unkDC; /* its companion (func_80057914): the actor its
                                          shots are from (5A31C's func_8006ACB0) */
    /* its chunks' (func_800579D4) */
    UnkStruct_8003CDAC *unkE0; /* unkDC's model (48F14's func_8005920C) */
    UnkStruct_8003CDAC *unkE4; /* unk178's model */
    UnkStruct_8003CDAC *unkE8; /* unk210's */
    struct UnkStruct_80019CA0 *unkEC; /* what is left of it (48F14's func_80058C3C: a kind 7 definition's unk24) */
    s16 unkF0; /* an angle: 0, the view looks up (41EA0's func_80051C50) */
    s16 unkF2; /* how much higher it is as unkAD 1 */
} UnkStruct_80047088;
SIZE_CHECK(UnkStruct_80047088, 0xF4);

#endif /* GAME_PLAYER_H */
