/* 48F14: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_48F14_H
#define OBJ_48F14_H

#include "common.h"
#include "2B10C.h"
#include "39C00.h"
#include "3D084.h"
#include "4214.h"
#include "41EA0.h"
#include "5CCC4.h"
#include "5F2F0.h"
#include "64904.h"
#include "A16C.h"
#include "game/object.h"
#include "game/player.h"

/* An animated texture of a model's (361C's func_800136C8): its frames,
   corners of 8 bytes a frame (four) or 6 (three), copied one at a time
   over a face's. */
typedef struct UnkStruct_80013358 {
    u8 unk0; /* how many frames */
    u8 unk1; /* the frame now */
    /* how it goes: 0, round; 1, round backwards; 2, there and back; 3, at
       random; 0x11, by a sine; from 0x10 the others, by a cosine */
    u8 unk2;
    u8 unk3; /* flags: 1, four corners; 2, on its way back; 4, stopped */
    s16 unk4; /* how long a frame takes (from 0x10: how fast it goes) */
    s16 unk6; /* what is left of it (from 0x10: its angle) */
    /* where its frames are, after the chunk's textures */
    union {
        s32 unk0; /* (in the file) */
        u16 *unk1;
    } unk8;
    /* what it changes, in the model's unk28 */
    union {
        s32 unk0; /* (in the file) */
        u16 *unk1;
    } unkC;
} UnkStruct_80013358;
SIZE_CHECK(UnkStruct_80013358, 0x10);

/* What a model's unk8 points to: its animated textures, a 3DTA chunk,
   whose tag 361C's func_800131A0 makes the next one in its list
   (func_800597C0: the first one's frames). */
typedef struct UnkStruct_800597C0 {
    struct UnkStruct_800597C0 *unk0;
    s32 unk4; /* the chunk's size */
    s32 unk8; /* how many */
    UnkStruct_80013358 unkC[1];
} UnkStruct_800597C0;
SIZE_CHECK(UnkStruct_800597C0, 0x1C); /* (unkC goes on) */

typedef struct UnkStruct_8009AF3C {
    u8 unk0[4]; /* which of the points of the player's unk210 its lights are at (func_800597C0): 2 */
    SVECTOR unk4[7]; /* the arrow over a player that points at the other (func_800592D0) */
} UnkStruct_8009AF3C;
SIZE_CHECK(UnkStruct_8009AF3C, 0x3C);

/* The middle of the map func_8005AB8C draws. */
typedef struct UnkStruct_8009F7E8 {
    s32 unk0; /* z */
    s32 unk4; /* x */
} UnkStruct_8009F7E8;
SIZE_CHECK(UnkStruct_8009F7E8, 8);

/* A corner of D_8009AFB4's. */
typedef struct UnkStruct_8009AFB4 {
    s16 unk0; /* along the angle */
    s16 unk2; /* across it */
} UnkStruct_8009AFB4;
SIZE_CHECK(UnkStruct_8009AFB4, 4);

/* A strip of a texture's (func_8005A414 loads them from a chunk and puts
   their pixels in VRAM from (0x140, 0x1E0)): its header, then unk2
   entries of 8 bytes. */
typedef struct UnkStruct_8005A654_2 {
    u8 unk0[6];
    /* where its texture is, set by func_8005A2BC */
    u8 unk6; /* (0x80 added) */
    u8 unk7; /* the strip's unk5, and its place in the row << 6 */
} UnkStruct_8005A654_2;
SIZE_CHECK(UnkStruct_8005A654_2, 8);

typedef struct UnkStruct_8005A654 {
    s16 unk0; /* what func_8005A654 finds it by */
    u8 unk2; /* how many entries */
    u8 unk3;
    u8 unk4; /* where in VRAM: x from 0x140 */
    u8 unk5; /* y from 0x1E0 */
    u8 unk6[2];
    UnkStruct_8005A654_2 unk8[1]; /* (unk2 of them) */
} UnkStruct_8005A654;
SIZE_CHECK(UnkStruct_8005A654, 0x10);

/* A strip as its file has it. */
typedef struct UnkStruct_8005A414 {
    s16 unk0;
    u8 unk2; /* how many entries */
    u8 unk3;
    UnkStruct_8005A654_2 unk4[1]; /* (unk2 of them, and the next strip) */
} UnkStruct_8005A414;
SIZE_CHECK(UnkStruct_8005A414, 0xC);

/* A demo's runs, one list per player: unk0 calls of unk2 (func_80059DB8
   puts it in D_8009F7C0's high half); unk0 0, the end. */
typedef struct UnkStruct_80059DB8 {
    u16 unk0;
    u16 unk2;
} UnkStruct_80059DB8;
SIZE_CHECK(UnkStruct_80059DB8, 4);

/* A demo's runs of what func_80059DB8 returns: unk0 calls of unk1;
   unk0 0, the end. */
typedef struct UnkStruct_80059DB8_2 {
    u8 unk0;
    u8 unk1;
} UnkStruct_80059DB8_2;
SIZE_CHECK(UnkStruct_80059DB8_2, 2);

/* A demo, a file "%s_%c%d.dem" (func_80059BFC, D_8009F7D0): the runs
   follow, unk8[i] of each player's, then the others. */
typedef struct UnkStruct_80059BFC {
    s8 unk0; /* the players */
    s8 unk1; /* (D_8009FA94's unk8 and unk98) */
    s8 unk2[6]; /* (D_8009FA94's unk28) */
    s16 unk8[2];
    UnkStruct_80059DB8 *unkC[2];  /* each player's first run */
    UnkStruct_80059DB8 *unk14[2]; /* each player's run now */
    UnkStruct_80059DB8_2 *unk1C;  /* the first of the others */
    UnkStruct_80059DB8_2 *unk20;  /* the one now */
} UnkStruct_80059BFC;
SIZE_CHECK(UnkStruct_80059BFC, 0x24);

/* D_8009F800: a count and up to 0x80 entries of A16C's list, each with
   an UnkStruct_80060E74 (func_80060E28, func_80060E74). */
typedef struct UnkStruct_80060E28 {
    s32 unk0;
    UnkStruct_80019C38 *unk4[0x80];
} UnkStruct_80060E28;
SIZE_CHECK(UnkStruct_80060E28, 0x204);

/* An entry of an UnkStruct_80060F34: two words, the second the entry of
   A16C's list the two find (func_80019BF0; 0: none). */
typedef struct UnkStruct_80060FAC {
    s32 unk0;
    union {
        s32 unk0;
        UnkStruct_80019C38 *unk1;
    } unk4;
} UnkStruct_80060FAC;
SIZE_CHECK(UnkStruct_80060FAC, 8);

/* A count and its entries, from the third word of a chunk (tag
   0x6152534C) on (func_80060E74). */
typedef struct UnkStruct_80060F34 {
    u32 unk0;
    UnkStruct_80060FAC unk4[1]; /* (unk0 of them) */
} UnkStruct_80060F34;
SIZE_CHECK(UnkStruct_80060F34, 0xC);
#ifdef TARGET_PC
/* The port: the entry's list, its pairs of 32-bit words copied to where
   they have room for a pointer (port_entry_block). */
UnkStruct_80060F34 *port_entry_list(UnkStruct_80019C38 *entry);
#endif

/* The data of a tSAC chunk (0x74534143), an entry's (func_80060E74): it
   makes actors from the entry's tACT record, now and then
   (func_800616A0). */
typedef struct UnkStruct_80060E74 {
    UnkStruct_80019CA0 unk0;
    s16 unkC; /* how often (x 5 when loaded; negative: the first at once) */
    s16 unkE; /* how many at most */
    /* flags: 1, it waits; bits 8 to 11 and 12 to 15, how many to make
       next time, of two sorts (func_800614BC, func_800616A0) */
    u16 unk10;
    s16 unk12; /* how many left (0: none) */
    s16 unk14; /* how long until the next */
    s16 unk16; /* how many made */
    u8 *unk18; /* texts of the entry's (5A31C's func_80069D68 runs them) */
    u8 *unk1C;
    UnkStruct_8004D444 unk20; /* what makes the actor */
} UnkStruct_80060E74;
SIZE_CHECK(UnkStruct_80060E74, 0x30);

/* An element of D_800A22A0's pool (0x38 bytes; func_8005BDE4 makes it,
   its handler is func_8005B934). */
typedef struct UnkStruct_8005B934 {
    struct UnkStruct_8005B934 *unk0; /* the next */
    UnkStruct_8002AD58 *unk4;
    UnkStruct_8002AD58 *unk8; /* what it is for (func_8005BCD4 finds it by it) */
    UnkStruct_8002AD58 *unkC;
    s32 unk10; /* unk4's unk8 when it was set: another, it has gone */
    s32 unk14; /* unk8's the same */
    s32 unk18; /* frames left */
    u16 unk1C;
    u8 unk1E;
    u8 unk1F;
    UnkStruct_8003F428 unk20; /* its handler, as 2FD70's func_800402DC takes it */
    s16 unk28; /* a speed: its object's unk9A's length */
    u8 unk2A; /* flags: 1, it goes (func_8005BD20); 2; 4; 8, it hit (func_8005B5A0) */
    u8 unk2B;
    UnkStruct_80044610 unk2C;
} UnkStruct_8005B934;
SIZE_CHECK(UnkStruct_8005B934, 0x38);

/* An arc between two places (func_8005B3D4): what it is from and what it
   hits. */
typedef struct UnkStruct_8005B3D4 {
    UnkStruct_8002AD58 *unk0; /* the one hit */
    UnkStruct_8002AD58 *unk4; /* the one it is from */
    s32 unk8; /* unk0's unk8 when it was set: another, it has gone */
    s32 unkC; /* unk4's the same */
    UnkStruct_80044610 unk10;
    UnkStruct_80044610 unk1C;
    s16 unk28; /* frames until it is made; negative: none */
    u16 unk2A; /* (what the message 0xE takes as its unk4) */
    s16 unk2C; /* how far it hits, less the other's size (x 16) */
    u8 unk2E[2];
} UnkStruct_8005B3D4;
SIZE_CHECK(UnkStruct_8005B3D4, 0x30);

/* An element of D_800A22B0's pool (0x60 bytes; func_8005CBCC makes it,
   its handler is func_8005CA04): the part known. */
typedef struct UnkStruct_8005CA04 {
    struct UnkStruct_8005CA04 *unk0; /* the next */
    UnkStruct_8002AD58 *unk4;
    UnkStruct_8002AD58 *unk8; /* what it is for (func_8005CB80 finds it by it) */
    s32 unkC;
    s32 unk10; /* unk4's unk8 when it was set: another, it has gone */
    s32 unk14; /* unk8's the same */
    s32 unk18; /* frames left */
    u16 unk1C;
    u8 unk1E;
    u8 unk1F;
    UnkStruct_8003F428 unk20; /* its handler, as 2FD70's func_800402DC takes it */
    u8 unk28; /* flags: 1, it goes (func_8005C0C0); 2 */
    s8 unk29; /* frames until func_8005C184 makes another, from 5 */
    u8 unk2A; /* how many of unk38 */
    u8 unk2B;
    UnkStruct_80044610 unk2C;
    UnkStruct_8002AD58 *unk38[10]; /* what it has hit (func_8005C2C8 adds each once) */
} UnkStruct_8005CA04;
SIZE_CHECK(UnkStruct_8005CA04, 0x60); /* (the part known) */

/* One of a shield's twelve sparks (func_8005CEA8 sets it up,
   func_8005D060 moves it). */
typedef struct UnkStruct_8005CEA8 {
    UnkStruct_80044610 unk0; /* its direction, 0x10000 long */
    s16 unkC[2]; /* two angles, unk18 the one in use */
    s16 unk10[2];
    s32 unk14; /* when it turns next (D_8009FAA4's) */
    s8 unk18; /* 0 or 1 */
    u8 unk19; /* flags: 1 */
    u8 unk1A[2];
} UnkStruct_8005CEA8;
SIZE_CHECK(UnkStruct_8005CEA8, 0x1C);

/* A shield round an actor (func_8005D3FC; D_800A22F0 has four), 0x1B0
   bytes. */
typedef struct UnkStruct_8005D3FC {
    UnkStruct_8006C84C *unk0; /* what 5CCC4 draws it with */
    UnkStruct_8002AD58 *unk4; /* the actor */
    s32 unk8; /* its unk8: another, it has gone */
    s32 unkC; /* when it goes (D_8009FAA4's) */
    s32 unk10;
    s32 unk14;
    UnkStruct_8009AA38 unk18; /* the actor's model's matrix and place */
    s16 unk48; /* its size */
    s16 unk4A; /* how fast it grows */
    s16 unk4C; /* the size it grows to */
    s16 unk4E;
    u16 unk50;
    u16 unk52; /* flags: 1, it is on; 4 */
    s32 unk54; /* which of the player's (UnkStruct_800471C4's unk84) */
    UnkStruct_8005CEA8 unk58[12];
    u8 unk1A8[3]; /* its colour */
    u8 unk1AB[3]; /* its colour while unk1AE counts down */
    s8 unk1AE;
    u8 unk1AF;
} UnkStruct_8005D3FC;
SIZE_CHECK(UnkStruct_8005D3FC, 0x1B0);

/* The part of an UnkStruct_80060838 that func_800607B8 scales and the
   makers of things (func_8005E47C to func_8005EE04, func_8005BDE4,
   func_8005CBCC, func_8005D690) read: alignment 2. */
typedef struct UnkStruct_800607B8 {
    u16 unk0; /* the actor's unk1A; a shield's unk50; a kind 0x5C record's
                 unk2E (func_8005C048) */
    s16 unk2; /* (x 16) a shield's unk4C */
    u16 unk4; /* a shield's unk4E */
    s16 unk6; /* / 300 */
    s16 unk8; /* x 0x100 / 300 */
    s16 unkA; /* (x 16) */
    s16 unkC; /* x 0x1000 / 218 */
    u8 unkE;
    u8 unkF; /* which (2FD70's func_800402DC's index) */
    u8 unk10[2];
    u8 unk12;
    u8 unk13;
} UnkStruct_800607B8;
SIZE_CHECK(UnkStruct_800607B8, 0x14);

/* What func_80060838 copies from a chunk (0x10 into its tACT data, as a
   whole: alignment 2) into an UnkStruct_800A2300. */
typedef struct UnkStruct_80060838 {
    u8 unk0; /* what func_8005FF70 finds it by */
    u8 unk1; /* its kind, 1 to 0x15 (func_8005F6E8) */
    u16 unk2;
    u16 unk4; /* how many shots (1ADB4's func_8002B784) */
    s16 unk6;
    s16 unk8; /* x 0x1000 / 218 */
    s16 unkA; /* x 0x1000 / 218 */
    UnkStruct_800607B8 unkC;
} UnkStruct_80060838;
SIZE_CHECK(UnkStruct_80060838, 0x20);

/* An entry of D_800A2300 (func_80060838 makes them; func_8005FF70 finds
   one by its unk0): 0x30 bytes. */
typedef struct UnkStruct_800A2300 {
    UnkStruct_80060838 unk0;
    UnkStruct_80019C38 *unk20[4]; /* entries of A16C's list (func_80019BF0), or NULL */
} UnkStruct_800A2300;
SIZE_CHECK(UnkStruct_800A2300, 0x30);

/* What an UnkStruct_800600E8 is made from (func_80060668): the part
   known. */
typedef struct UnkStruct_80060668 {
    s16 unk0; /* an entry of D_800A2300's unk0 (func_8005FF70); negative: none */
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u16 unk8; /* an angle x 2 (func_8006062C) */
    u16 unkA; /* another */
    u16 unkC;
    s16 unkE; /* frames x 218 / 0x1000 */
} UnkStruct_80060668;
SIZE_CHECK(UnkStruct_80060668, 0x10);

/* What looks for an actor every unk14 frames (func_800600E8; func_80060668
   makes it, func_8005FFB8 takes an actor's commands for it). */
typedef struct UnkStruct_800600E8 {
    UnkStruct_800A2300 *unk0;
    /* flags: 0x20 (func_80060238), 0x40 (3D084's func_8004E80C takes it),
       0x100 (command 0x1E: nothing), 0x4000 (it keeps the actor it found),
       0x8000 (func_80060238: the actor's unk9C text when it loses it) */
    u16 unk4;
    u8 unk6; /* (command 0x1F to 0x23: 1 to 5) */
    u8 unk7;
    s16 unk8; /* (those commands' value) */
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s16 unk14; /* frames */
    s16 unk16; /* frames left */
    UnkStruct_8002AD58 *unk18; /* the actor it found */
    s32 unk1C; /* its unk8 */
    s16 unk20; /* unk0's unk0.unk2; 0: nothing */
    s8 unk22; /* (func_80060238) */
    u8 unk23; /* 0 or 1, in turn (func_80060238, with unk4 & 0x20) */
    s16 unk24; /* a count of frames: unk0's unk0.unkA at first */
    s16 unk26; /* a count: unk0's unk0.unk6 at first */
} UnkStruct_800600E8;
SIZE_CHECK(UnkStruct_800600E8, 0x28);

/* The players' lights (func_800597C0): the colour now, and none. */
extern UnkStruct_8006F898 D_8009F36C;
extern u32 D_8009F370;
/* What func_8005C184's object is for, while it makes it (2B10C's
   func_8003E984 reads it). */
extern UnkStruct_8002AD58 *D_8009F374;
extern UnkStruct_8009AF3C D_8009AF3C;
/* The player's streak (func_800596C4) and the textures it picks from. */
extern UnkStruct_80014C64 D_8009AF78;
extern UnkStruct_8009AF94 D_8009AF94[3];
/* A bar as it starts. */
extern UnkStruct_8005A0C4 D_8009AFA0;
/* An arrow's three corners, around where it points (func_8005A828). */
extern UnkStruct_8009AFB4 D_8009AFB4[3];

/* A map's frame and inside (func_8005AB8C). */
extern UnkStruct_8001C214 D_8009AFC0[5];

/* The player's actor (game/player.h): the first of its two (its handler is
   func_8005908C). */
void func_80058714(UnkStruct_80047088 *obj);
s32 func_800588D4(UnkStruct_80047088 *obj, s32 dt);
void func_80058C3C(UnkStruct_80019CA0 *chunks, UnkStruct_80044610 *pos, UnkStruct_80047088 *obj);
void func_80058D78(UnkStruct_80047088 *obj);
s32 func_8005908C(s32 msg, UnkStruct_80047088 *obj, uintptr_t arg2, s32 arg3);
/* The second (its unkDC: 41EA0.h; its handler is func_80059ABC). */
void func_8005920C(UnkStruct_80052D7C *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_800592D0(UnkStruct_80047088 *obj);
void func_800596C4(UnkStruct_80047088 *obj);
void func_800597C0(UnkStruct_80052D7C *obj);
s32 func_80059ABC(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
UnkStruct_80059BFC *func_80059BA0(char *name);
/* Loads the demo of `players` players for the mission `name` (a ".mis"
   dropped), number D_8009FA84, into D_8009F7D0. */
void func_80059BFC(s32 players, s32 seed, char *name);
void func_80059DB0(char *name); /* (it doesn't use it) */
/* The demo's next: -1 at its end, or if D_8009F7C0 or D_8009F7C4 is
   not 0 yet; else each player's run into them, and the other run's
   unk1. */
s32 func_80059DB8(void);
/* A player's count number `which` (counts: a player's unkAC), or
   D_8009F9EC's if NULL. */
s32 func_80059E9C(UnkStruct_800471C4 *counts, s32 which);
void func_8005A044(void);
void func_8005A068(void);
void func_8005A070(UnkStruct_800471C4 *player);
void func_8005A09C(UnkStruct_8005A0C4 *bar);
void func_8005A0C4(UnkStruct_8005A0C4 *bar, s32 value, s32 max);
/* (`up`: 1, unk10 went from 2 to 1; 0, to 0) */
void func_8005A154(UnkStruct_800471C4 *player, UnkStruct_8005A0C4 *bar, s32 up);
void func_8005A190(UnkStruct_800471C4 *player, s32 index, s32 value);
void func_8005A220(void);
void func_8005A290(void);
void func_8005A2B0(void);
u8 func_8005A2BC(UnkStruct_8005A654 **strips, s32 count);
/* Loads the strips of a file, or func_8005A220. */
void func_8005A414(UnkStruct_80019C38 *entry);
s32 func_8005A654(s32 id);

/* Makes a block of 39C00's (func_80049C38) from `record`, its unk15 the
   entry func_8005A654 finds for `arg0`, into *out (30BD0's
   func_80040734). */
s32 func_8005A6A4(s32 arg0, UnkStruct_80049C38 *record, UnkStruct_800498F0 **out);
/* (3D084's func_8004EDC8, first.) */
void func_8005A738(void);
void func_8005A740(s32 x, s32 angle, s32 colour);
void func_8005A828(s32 x, s32 angle, s32 colour);
/* The angle from the player to (x, z), less its heading: 1 if it is more
   than 0x2000 away in either. */
u8 func_8005A934(UnkStruct_80047088 *obj, s32 z, s32 x, s32 *angle);
void func_8005A9C4(UnkStruct_80047088 *obj);
void func_8005AB8C(UnkStruct_80047088 *obj, UnkStruct_80044610 *arg1, UnkStruct_80044610 *arg2);
/* (3D084's func_8004EDC8, for each actor it shows: its place, a colour of
   3D084's D_800A6F60, 0x5C or 0xC by the player, the top 3 bits of its
   unk23.) 1, or 0 if the place is too far. */
s32 func_8005B088(UnkStruct_80044610 *pos, s32 colour, s32 arg2, s32 arg3);
void func_8005B3D4(s32 dt);
/* (piece: of 64904's object.) */
void func_8005B5A0(UnkStruct_8005B934 *elem, UnkStruct_8002AD58 *actor, UnkStruct_800754B8 *node);
void func_8005B6A8(UnkStruct_800762B0 *obj, UnkStruct_8005B934 *elem);
UnkStruct_8005B934 *func_8005BCD4(UnkStruct_8003BE2C *pool, UnkStruct_8002AD58 *actor);
void func_8005BD20(UnkStruct_8003BE2C *pool, s32 dt);
void func_8005C0C0(UnkStruct_8003BE2C *pool, s32 dt);
UnkStruct_8005CA04 *func_8005CB80(UnkStruct_8003BE2C *pool, UnkStruct_8002AD58 *actor);
/* (a kind 0x57 object's; message 4 returns an SVECTOR *, D_8009F7F0) */
intptr_t func_8005B934(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
void func_8005BDE4(UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *arg1, UnkStruct_8002AD58 *target, UnkStruct_8003CF6C *model, s8 index,
                   UnkStruct_800607B8 *def);
void func_8005C048(UnkStruct_8002AD58 *actor, UnkStruct_800607B8 *def);
/* Every 5 frames: node's object (its unk1E) at pos. */
void func_8005C184(UnkStruct_80044610 *pos, s32 arg1, UnkStruct_8005CA04 *node);
u8 func_8005C2C8(UnkStruct_8005CA04 *node, UnkStruct_8002AD58 *value);
void func_8005CBCC(UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *arg1, UnkStruct_8002AD58 *target, UnkStruct_8003CF6C *model, s8 index,
                   UnkStruct_800607B8 *def);
void func_8005C344(UnkStruct_8003C14C *made, UnkStruct_8005CA04 *node);
intptr_t func_8005CA04(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
void func_8005CEA8(UnkStruct_8005CEA8 *spark);
u8 func_8005CED4(UnkStruct_8005D3FC *shield, UnkStruct_80044610 *out, UnkStruct_8002AD58 *actor);
void func_8005D060(UnkStruct_8005D3FC *shield, UnkStruct_8005CEA8 *spark);
UnkStruct_8005D3FC *func_8005D3FC(UnkStruct_8002AD58 *actor, s32 which);
struct UnkStruct_8006A898;
/* A shield for actor; weapon: a player's (5A31C.h; its func_8006ACB0's), or
   NULL. */
u8 func_8005D690(UnkStruct_8002AD58 *actor, UnkStruct_800607B8 *def, struct UnkStruct_8006A898 *weapon);
/* 1 while the shield stays */
u8 func_8005D8F4(UnkStruct_8005D3FC *shield, s32 dt);
void func_8005DFF0(UnkStruct_8005D3FC *shield);
void func_8005E074(UnkStruct_8005D3FC *shield);
/* Where to aim from `from` at something at pos moving by vel (out: the
   direction, 0x10000 long). */
void func_8005E2A0(UnkStruct_80044610 *from, UnkStruct_80044610 *out, s32 speed, s32 range, UnkStruct_80044610 *pos,
                   UnkStruct_80044610 *vel, s32 t);
/* The velocity (into *out) that throws something from `from` to `to`:
   speed / 300 of it. */
void func_8005E624(s32 speed, UnkStruct_80044610 *out, UnkStruct_80044610 *from, UnkStruct_80044610 *to, s32 gravity);
UnkStruct_8002AD58 *func_8005E47C(UnkStruct_800607B8 *def, UnkStruct_80019CA0 *chunks, UnkStruct_80044610 *pos,
                   UnkStruct_80044610 *dir, UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *target, s32 flags,
                   u8 arg7, u8 arg8, s16 arg9, u8 arg10, s32 arg11);
UnkStruct_8002AD58 *func_8005E9E4(s32 kind, UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *target, UnkStruct_80044610 *to, s32 flags, s32 arg8);
UnkStruct_8002AD58 *func_8005EB74(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *target, UnkStruct_80044610 *to, s32 flags);
UnkStruct_8002AD58 *func_8005ECB8(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, s32 flags);
/* `aimed` 0: along the owner's unk78 if it moves, else dir times def's unk6 */
UnkStruct_8002AD58 *func_8005EE04(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, UnkStruct_80044610 *dir, u8 aimed, s32 flags);
/* (2FD70's func_8003F570, each frame.) */
void func_8005E0AC(s32 dt);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8005E160(UnkStruct_80044610 *pos);
/* Sets up 48F14's pools (2FD70's func_8003F79C). */
void func_8005E1BC(void);
/* Frees them (2FD70's func_8003F854). */
void func_8005E22C(void);
/* A shot that hits at once: `damage` to the target, or to nothing if it is
   too far or something is between; an arc shows it (kind 0xB). */
void func_8005F018(UnkStruct_800600E8 *arg0, UnkStruct_8002AD58 *actor, UnkStruct_80044610 *from,
                   UnkStruct_8002AD58 *target, u8 damage);
u8 func_8005F6E8(UnkStruct_800600E8 *arg0, UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *other, u8 arg3);
/* (3D084's func_8004D598, for an actor with 0x10000000 in its unk24.) */
s32 func_8005FF70(s32 key);
void func_8005FFB8(UnkStruct_800600E8 *arg0, UnkStruct_8002AD58 *actor);
/* 1 if it found an actor this time. */
u8 func_800600E8(UnkStruct_800600E8 *arg0, s32 dt, UnkStruct_8002AD58 *actor);
u8 func_80060238(UnkStruct_800600E8 *arg0, s32 dt, UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *other, u8 arg4);
/* The cosine of a 0x800th of a turn, -0x10000 past it. */
s32 func_8006062C(u32 angle);
void func_80060668(UnkStruct_80060668 *rec, UnkStruct_800600E8 *arg1);
void func_800607B8(UnkStruct_800607B8 *arg0);
void func_80060838(UnkStruct_80019C38 *entry);
void func_800609F4(void);
void func_80060A00(void);
/* Does what a word asks for (hashed: func_80060DD8), for a player; 0 if
   it was one it knows. */
u8 func_80060A0C(u32 word, s32 player);
u32 func_80060DD8(u32 state);
void func_80060E28(void);
void func_80060E50(void);
void func_80061020(UnkStruct_8002AD58 *actor);
void func_80060E74(UnkStruct_80019C38 *entry);
void func_8006125C(UnkStruct_80019C38 *entry, s32 arg1);
/* An entry's messages: 0x46, it waits (arg 0) or goes on (else); 0x47,
   one more to make next time, of the sort arg says. */
void func_800614BC(UnkStruct_80019C38 *entry, s32 msg, s32 arg);
/* func_800614BC for the first entry whose tACT record's word is key. */
void func_8006158C(s32 key, s32 msg, s32 arg);
/* func_800614BC for every entry whose tACT record's unk1D is kind. */
void func_80061600(s32 kind, s32 msg, s32 arg);
void func_800616A0(s32 dt);

#endif /* OBJ_48F14_H */
