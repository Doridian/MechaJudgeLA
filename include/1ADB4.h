/* 1ADB4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_1ADB4_H
#define OBJ_1ADB4_H

#include "common.h"
#include "game/object.h"
#include "280BC.h"
#include "30BD0.h"
#include "34DB0.h"
#include "3D084.h"
#include "3F8F0.h"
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

/* What comes out when it finds something, shoots and goes back in (kind
   0x1B; its handler is func_8002ED7C, func_8002DFC4 sets it up from an
   UnkStruct_8002DFC4). */
typedef struct UnkStruct_8002ED7C {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800600E8 unkA0; /* what it shoots with */
    UnkStruct_800448D8 unkC8; /* its animation */
    u8 unkDC; /* 0 in, 1 coming out, 2 out, 3 going in, 4 its end, 5 gone (func_8002E2BC) */
    /* flags: 1, it does nothing until unkE2; 2, nothing hits it while in;
       4, it turns towards what it found; 8, its place is where it is out;
       0x10, it turns round and round; 0x20, unkDE and unkE0 are exact;
       0x40, unk113; 0x80, it waits for the end of its animation */
    u8 unkDD;
    s16 unkDE; /* how long it is in, */
    s16 unkE0; /* and out */
    s16 unkE2; /* how long until the next */
    s16 unkE4; /* its angle */
    u8 unkE6; /* how fast its animation runs (x 16), or 0 (command 0x56) */
    u8 unkE7;
    s32 unkE8; /* how fast it moves */
    s32 unkEC; /* how far it is, from 0 to unkF0 */
    s32 unkF0;
    UnkStruct_80044610 unkF4; /* where it is in, */
    UnkStruct_80044610 unk100; /* and how far from there out */
    u8 unk10C; /* its animations: in, */
    u8 unk10D; /* coming out, */
    u8 unk10E; /* going in, */
    u8 unk10F; /* out, */
    u8 unk110; /* after its shot, */
    u8 unk111; /* what it is drawn with (func_8002ACB4) */
    u8 unk112; /* and its end's, 0xFF: none */
    u8 unk113; /* its unk21, which is 0 while it stands still */
} UnkStruct_8002ED7C;
SIZE_CHECK(UnkStruct_8002ED7C, 0x114);

/* What an UnkStruct_8002ED7C is made from. */
typedef struct UnkStruct_8002DFC4 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24; /* its unkA0's */
    u8 unk34; /* its unkDD */
    s8 unk35; /* the ground it is on (GROUND_KIND) */
    s16 unk36; /* how high above the ground (x 16) */
    s16 unk38; /* its angle */
    s16 unk3A; /* its unk100 (x 16): z, */
    s16 unk3C; /* x */
    s16 unk3E; /* and y */
    s16 unk40; /* its unkE8 */
    s16 unk42; /* its unkDE */
    s16 unk44; /* its unkE0 */
    u8 unk46; /* its unk10C to unk112 */
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D[3];
} UnkStruct_8002DFC4;
SIZE_CHECK(UnkStruct_8002DFC4, 0x50);

/* What goes between two places, or turns between two angles (kind 0x19: a
   door; its handler is func_8002F7C8, func_8002EED8 sets it up from an
   UnkStruct_8002EED8). */
typedef struct UnkStruct_8002F7C8 {
    UnkStruct_8002AD58 unk0;
    u8 unkA0; /* how: 0, 4 and 5, it turns, about each axis; 1 to 3, it goes along each */
    u8 unkA1; /* 1: to unkAC's second, 0: to its first (command 0x50) */
    u8 unkA2; /* flags: 1, it starts at the second; 2, there and back; 4, it is in
                 51FD8's table (func_8006314C); 8, it starts by going */
    u8 unkA3; /* its unk21, which is 0 while it stands still */
    u8 unkA4; /* what it plays when it stops (356F8's func_80047284), or 0 */
    u8 unkA5[3];
    s32 unkA8; /* how fast */
    union {
        UnkStruct_80044610 unk0[2]; /* the two places */
        struct {
            s32 unk0; /* the first angle, */
            s32 unk4; /* its angle now, */
            s32 unk8; /* its other one, */
            s32 unkC; /* and the second */
        } unk1;
    } unkAC;
} UnkStruct_8002F7C8;
SIZE_CHECK(UnkStruct_8002F7C8, 0xC4);

/* What an UnkStruct_8002F7C8 is made from. */
typedef struct UnkStruct_8002EED8 {
    UnkStruct_8002A5F4 unk0;
    u8 unk24; /* its unkA0 */
    u8 unk25; /* its unkA2 */
    s8 unk26; /* the ground it is on (GROUND_KIND) */
    u8 unk27; /* its unkA4 */
    s16 unk28; /* how high above the ground (x 16) */
    s16 unk2A; /* its angle */
    union {
        s32 unk0; /* how far it goes */
        struct {
            s16 unk0;
            s16 unk2; /* how far it turns */
        } unk1;
    } unk2C;
    s32 unk30; /* how fast (x 300) */
} UnkStruct_8002EED8;
SIZE_CHECK(UnkStruct_8002EED8, 0x34);

/* The models of a kind 0x1E, as its UnkStruct_80060F34 lists them. */
typedef struct UnkStruct_8002C584_108 {
    u32 unk0;
    UnkStruct_80060FAC unk4; /* its first */
    UnkStruct_80060FAC unkC;
    UnkStruct_80060FAC unk14[3]; /* the others command 0x2E gives it */
} UnkStruct_8002C584_108;
SIZE_CHECK(UnkStruct_8002C584_108, 0x2C);

/* What moves what touches it to another place (kind 0x1D; its handler is
   func_80030D3C, func_80030AD4 sets it up from an UnkStruct_80030AD4). */
typedef struct UnkStruct_80030D3C {
    UnkStruct_8002AD58 unk0;
    UnkStruct_80044610 unkA0; /* the other place */
    u8 unkAC; /* 1: only a player it was made for ... (func_80030AD4) */
    u8 unkAD; /* whom it moves (func_8002F8B8) */
    s16 unkAE;
} UnkStruct_80030D3C;
SIZE_CHECK(UnkStruct_80030D3C, 0xB0);

/* What an UnkStruct_80030D3C is made from. */
typedef struct UnkStruct_80030AD4 {
    UnkStruct_8002A5F4 unk0;
    s32 unk24; /* the other place: x, z (/ 2) */
    s32 unk28;
    s16 unk2C; /* and how high above the ground (x 16) */
    s8 unk2E; /* the ground there (GROUND_KIND) */
    u8 unk2F; /* the ground it is on */
    u8 unk30; /* its unkAC to unkAE */
    u8 unk31;
    s16 unk32;
    s16 unk34; /* its radius */
    s16 unk36; /* how high above the ground (x 16) */
} UnkStruct_80030AD4;
SIZE_CHECK(UnkStruct_80030AD4, 0x38);

/* A place that something enters (kinds 0xE and 0x26; their handler is
   func_8003151C, func_80030DE0 sets it up from an UnkStruct_80030DE0): it
   runs its text, or goes off itself.  A kind 0x26 is a box, on another
   actor. */
typedef struct UnkStruct_8003151C {
    UnkStruct_8002AD58 unk0;
    /* flags: 1, what enters goes; 2, its unk94 runs (else it goes itself);
       4, once a frame; 8, a shot turns back to whose it is; 0x10, off
       (command 0x7A); 0x20, its unk9C runs as it goes on */
    u8 unkA0;
    u8 unkA1; /* what may enter (func_8002F8B8) */
    s16 unkA2;
    s32 unkA4; /* D_8009FAA4 as something last did */
    UnkStruct_8002AD58 *unkA8; /* kind 0x26: what it is on */
    s32 unkAC; /* its key (3D084's func_8004D69C), then its unk8 */
    s8 unkB0; /* which of its model's vertices, negative: its middle */
    s8 unkB1; /* 1: unkAC is still a key */
    s16 unkB2; /* half its box */
    s16 unkB4;
    s16 unkB6;
} UnkStruct_8003151C;
SIZE_CHECK(UnkStruct_8003151C, 0xB8);

/* What an UnkStruct_8003151C is made from. */
typedef struct UnkStruct_80030DE0 {
    UnkStruct_8002A5F4 unk0;
    s16 unk24; /* its radius */
    s16 unk26; /* the ground it is on (GROUND_KIND) */
    u8 unk28; /* its unkA0 to unkA2 */
    u8 unk29;
    s16 unk2A;
    s16 unk2C; /* its unkAC */
    u8 unk2E; /* its unkB0 + 1 */
    u8 unk2F;
    s16 unk30; /* its box: x, z, y */
    s16 unk32;
    s16 unk34;
    u8 unk36[2];
} UnkStruct_80030DE0;
SIZE_CHECK(UnkStruct_80030DE0, 0x38);

/* What func_80031690 leaves where an actor was (kind 0x17; its handler is
   func_8003190C) is made from: a model and its matrix. */
typedef struct UnkStruct_800317BC {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_8003CDAC *unk24;
    UnkStruct_8009AA38 *unk28;
} UnkStruct_800317BC;
SIZE_CHECK(UnkStruct_800317BC, 0x2C);

/* A box that runs a text when something enters it, not an actor
   (D_8009F6F8's list; func_800319D4 makes one from an UnkStruct_800319D4_2
   of the mission). */
typedef struct UnkStruct_800319D4 {
    s16 unk0; /* its middle (/ 256) */
    s16 unk2;
    s16 unk4;
    u8 unk6[2];
    s32 unk8; /* its key */
    s16 unkC; /* its half size (/ 16) */
    s16 unkE;
    s16 unk10;
    s16 unk12; /* an actor's unk14, -1: the players' */
    /* flags: 1, what enters goes; 2, it stays; 4, only a player whose
       unkAC's unk3C.unk4 is 0; 0x10, off (func_80031BEC);
       0x40, func_80031B40 finds it */
    u8 unk14;
    u8 unk15; /* 1: it goes */
    u16 unk16; /* how long until it looks again */
    u8 *unk18; /* its text (5A31C's func_80069D68) */
    UnkStruct_8002AD58 *unk1C; /* the nearest of unk12's, or NULL */
    s32 unk20; /* its unk8 */
    struct UnkStruct_800319D4 *unk24; /* the next */
} UnkStruct_800319D4;
SIZE_CHECK(UnkStruct_800319D4, 0x28);

/* What an UnkStruct_800319D4 is made from. */
typedef struct UnkStruct_800319D4_2 {
    s32 unk0; /* its unk8 */
    u8 unk4[4];
    UnkStruct_80044610 unk8; /* its middle */
    s16 unk14; /* its size: x, z, y */
    s16 unk16;
    s16 unk18;
    s8 unk1A; /* the ground it is on (GROUND_KIND) */
    u8 unk1B; /* its unk14 */
    s16 unk1C; /* its unk12 */
    u8 unk1E[2];
} UnkStruct_800319D4_2;
SIZE_CHECK(UnkStruct_800319D4_2, 0x20);

/* What goes on foot (kind 0x1A; its handler is func_8002C3F0,
   func_8002AF94 sets it up from an UnkStruct_8002AF94): an
   UnkStruct_800382B4 (280BC) that turns towards what it finds, runs from
   what hits it, goes back for more shots and falls down as it dies. */
typedef struct UnkStruct_8002C3F0 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800600E8 unkA0; /* what it shoots with */
    UnkStruct_800448D8 unkC8; /* its animation */
    UnkStruct_8005027C unkDC; /* its path */
    s16 unk158; /* its speed: its unkDC's unk30 at first */
    s16 unk15A; /* how near what it found it stops (x 16) */
    s16 unk15C; /* its angle as it turns */
    u8 unk15E; /* its animation (func_8002B0EC) */
    /* 0, it walks; 1, it found something; 2, it runs; 5, nowhere to go; 6,
       to a node of the path for more shots; 7, it dies (func_8002B1DC) */
    u8 unk15F;
    /* flags: 1, always its whole speed; 2, it doesn't run when it is hit;
       0x80, it doesn't stop for what it found */
    u8 unk160;
    u8 unk161;
    u8 unk162; /* 0; 1, it aims; 2, it shoots */
    u8 unk163; /* what it is drawn with (func_8002ACB4) */
    u8 unk164; /* its animations: standing (and the next, shooting), */
    u8 unk165; /* walking, */
    u8 unk166; /* running, */
    u8 unk167; /* turning */
} UnkStruct_8002C3F0;
SIZE_CHECK(UnkStruct_8002C3F0, 0x168);

/* What an UnkStruct_8002C3F0 is made from. */
typedef struct UnkStruct_8002AF94 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24; /* its unkA0 */
    UnkStruct_80050E0C unk34; /* its unkDC */
    u8 unk48; /* its unk15F */
    u8 unk49; /* its unk163 (| 1) */
    u8 unk4A; /* its unk164 to unk166 */
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E; /* its unk167 */
    u8 unk4F; /* its unk160 */
} UnkStruct_8002AF94;
SIZE_CHECK(UnkStruct_8002AF94, 0x50);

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
typedef s32 (*ActorHandler)(s32, UnkStruct_8002AD58 *, uintptr_t, s32);
ActorHandler func_8002AE54(s32 kind);
void func_8002AF94(s32 msg, UnkStruct_8002C3F0 *obj, UnkStruct_8004D444 *def, s32 arg3);
void func_8002B0EC(UnkStruct_8002C3F0 *obj, s32 index);
void func_8002B1AC(UnkStruct_8002C3F0 *obj);
void func_8002B1D0(UnkStruct_8002C3F0 *obj);
u8 func_8002B1DC(UnkStruct_8002C3F0 *obj, s32 state, UnkStruct_8002AD58 *other);
void func_8002B4B4(UnkStruct_8002C3F0 *obj);
void func_8002B588(UnkStruct_8002C3F0 *obj, s32 angle, s32 dt);
void func_8002B6C8(UnkStruct_8002C3F0 *obj, UnkStruct_8002AD58 *other, s32 dt);
void func_8002B784(UnkStruct_8002C3F0 *obj, s32 dt, s32 arg2);
void func_8002BFB4(UnkStruct_8002C3F0 *obj, UnkStruct_8002AD58 *other);
void func_8002C174(UnkStruct_8002C3F0 *obj);
void func_8002C3B0(s32 msg, UnkStruct_8002C3F0 *obj, UnkStruct_8002AD58 *other, s32 arg3);
s32 func_8002C3F0(s32 msg, UnkStruct_8002C3F0 *obj, uintptr_t arg2, s32 arg3);
void func_8002C584(UnkStruct_8002D664 *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_8002CB20(UnkStruct_8002D664 *obj);
s32 func_8002CC30(UnkStruct_8002D664 *obj, s32 dt);
void func_8002D1A0(UnkStruct_8002D664 *obj, UnkStruct_8002AD58 *other);
s32 func_8002D664(s32 msg, UnkStruct_8002D664 *obj, uintptr_t arg2, s32 arg3);
s32 func_8002DAA4(UnkStruct_8002DB9C *obj, UnkStruct_8004D444 *def, s32 arg2);
s32 func_8002DB9C(s32 msg, UnkStruct_8002DB9C *obj, uintptr_t arg2, s32 arg3);
s32 func_8002DC94(UnkStruct_8002DEA8 *obj, UnkStruct_8004D444 *def, s32 arg2);
s32 func_8002DEA8(s32 msg, UnkStruct_8002DEA8 *obj, uintptr_t arg2, s32 arg3);
s32 func_8002DFC4(UnkStruct_8002ED7C *obj, UnkStruct_8004D444 *def);
void func_8002E2BC(UnkStruct_8002ED7C *obj, s32 state);
void func_8002E528(UnkStruct_8002ED7C *obj);
s32 func_8002E630(UnkStruct_8002ED7C *obj, s32 dt);
s32 func_8002ED7C(s32 msg, UnkStruct_8002ED7C *obj, uintptr_t arg2, s32 arg3);
s32 func_8002EED8(UnkStruct_8002F7C8 *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_8002F280(UnkStruct_8002F7C8 *obj);
s32 func_8002F30C(UnkStruct_8002F7C8 *obj, s32 dt, s32 arg2);
s32 func_8002F7C8(s32 msg, UnkStruct_8002F7C8 *obj, uintptr_t arg2, s32 arg3);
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
s32 func_80030AD4(UnkStruct_80030D3C *obj, UnkStruct_8004D444 *def, s32 arg2);
s32 func_80030C60(UnkStruct_80030D3C *obj, UnkStruct_8002AD58 *other, s32 arg2);
s32 func_80030D3C(s32 msg, UnkStruct_80030D3C *obj, uintptr_t arg2, s32 arg3);
s32 func_80030DE0(UnkStruct_8003151C *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_80031004(UnkStruct_8003151C *obj);
s32 func_80031120(UnkStruct_8003151C *obj, UnkStruct_8002AD58 *other, s32 arg2);
s32 func_80031238(UnkStruct_8003151C *obj, UnkStruct_8002AD58 *other);
void func_800313F0(UnkStruct_8003151C *obj);
s32 func_8003151C(s32 msg, UnkStruct_8003151C *obj, uintptr_t arg2, s32 arg3);
s32 func_80031690(UnkStruct_8002AD58 *obj);
void func_800317BC(UnkStruct_8002AD58 *obj, UnkStruct_8004D444 *def, s32 arg2);
s32 func_8003190C(s32 msg, UnkStruct_8002AD58 *obj, uintptr_t arg2, s32 arg3);
void func_80031984(void);
void func_80031990(void);
void func_800319D4(UnkStruct_80019C38 *entry);
s32 func_80031B40(UnkStruct_80044610 *pos, s32 radius);
/* (3D084's func_8004DC64, for message 0x7C.) */
void func_80031BEC(s32 key, s32 what, s32 arg);
u8 func_80031C74(UnkStruct_800319D4 *box, UnkStruct_8002AD58 *actor);
void func_80031DE8(s32 dt);

#endif /* OBJ_1ADB4_H */
