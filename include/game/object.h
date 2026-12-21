/* The game's objects: what every kind has in common, as 2B10C's functions
   handle it (docs/DECOMPILING.md, "Headers").  Each kind is a struct of
   its owner's that starts with UnkStruct_8003C14C. */
#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "common.h"
#include "psyq/libgte.h"

/* A record of a mission file's tACT chunks (the tag 0x74414354, "TCAt" in
   the file's byte order: 7,585 of them in CW/'s missions), as far as
   2B10C's func_8003C14C reads it; each kind's record goes on past it
   (34DB0's is 0x60 bytes). */
/* Three words copied as one (34DB0's func_80044610 copies them whole,
   loads before stores): where an object is (the base's unk28, a record's
   unk8). */
typedef struct UnkStruct_80044610 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} UnkStruct_80044610;
SIZE_CHECK(UnkStruct_80044610, 0xC);

/* A rotation: three rows of three words, 0x10000 = 1.0 (4214's
   func_800188D0 fills one from angles; 2B10C's func_8003C2A4 reads its
   last row), each row a vector as 4214's func_800192AC builds them (cross
   products, copied whole); D_8009AA38 starts with the one whose diagonal
   is 0x10000 (func_8003C14C copies it to a new object). */
typedef struct UnkStruct_800188D0 {
    UnkStruct_80044610 unk0[3];
} UnkStruct_800188D0;
SIZE_CHECK(UnkStruct_800188D0, 0x24);

/* D_8009AA38: the nine words and three more (zero). */
typedef struct UnkStruct_8009AA38 {
    UnkStruct_800188D0 unk0;
    UnkStruct_80044610 unk24;
} UnkStruct_8009AA38;
SIZE_CHECK(UnkStruct_8009AA38, 0x30);

typedef struct UnkStruct_8003C2A4 {
    u8 unk0[4];
    u8 unk4; /* its kind: 0x57 to 0x5E, 0x5B in no list (2B10C's func_8003B44C) */
    u8 unk5[3];
    UnkStruct_80044610 unk8; /* where the object is */
    u8 unk14; /* its index in 2B10C's D_800A7040 */
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s16 unk18; /* func_8003C2A4: two angles for func_800188D0 */
    s16 unk1A;
    s16 unk1C; /* func_8003C2A4: how far along the matrix's last row */
    u8 unk1E;
    u8 unk1F;
    s32 unk20;
    s32 unk24;
    s16 unk28; /* 1, or -1 (func_8003C404) */
    s16 unk2A; /* func_8003C404 clears it with unk28 == 1, and when <= 0 */
    u16 unk2C;
    u16 unk2E; /* its damage (func_8003C980, func_8003E984) */
    s16 unk30; /* a radius for func_800410BC (func_8003E984) */
    u16 unk32; /* flags: 1 (func_8003C2A4) */
} UnkStruct_8003C2A4;
SIZE_CHECK(UnkStruct_8003C2A4, 0x34); /* (the part known) */

struct UnkStruct_8003C14C;

/* What func_8003C980 passes with message 0xE: the part known. */
typedef struct UnkStruct_8003C9FC {
    s32 unk0;
    u16 unk4; /* the record's unk2E */
    s8 unk6;
    u8 unk7;
    struct UnkStruct_8002AD58 *unk8; /* (48F14's func_8005B5A0: the actor it is from) */
} UnkStruct_8003C9FC;
SIZE_CHECK(UnkStruct_8003C9FC, 0xC);

struct UnkStruct_8005B934;
struct UnkStruct_8005CA04;

/* What an UnkStruct_8003C980's unk48 points to: the part known. */
typedef struct UnkStruct_8003F428 {
    /* what it belongs to, which the handler finds through the object's
       unk1C (48F14's pools' elements: func_8005B934, func_8005CA04) */
    union {
        struct UnkStruct_8005B934 *unk0;
        struct UnkStruct_8005CA04 *unk1;
    } unk0;
    /* a message, the object, two arguments (func_8003F428); with message
       4, an SVECTOR or NULL (64904's func_800754B8) */
    intptr_t (*unk4)(s32, struct UnkStruct_8003C14C *, uintptr_t, s32);
} UnkStruct_8003F428;
SIZE_CHECK(UnkStruct_8003F428, 8); /* (the part known) */

/* A count and its points. */
typedef struct UnkStruct_8003CE88 {
    s32 unk0;
    SVECTOR unk4[1]; /* (unk0 of them, or unk0 of them per frame; func_8003CE30
                        scales each by 16) */
} UnkStruct_8003CE88;
SIZE_CHECK(UnkStruct_8003CE88, 0xC);

/* A count and its UnkStruct_8003CE88s, one per frame. */
typedef struct UnkStruct_8003CEA4 {
    s32 unk0;
    UnkStruct_8003CE88 *unk4[1];
} UnkStruct_8003CEA4;
SIZE_CHECK(UnkStruct_8003CEA4, 8);

/* A group of a mesh's faces (its unk14): func_8003A90C finds the one a
   key is in. */
typedef struct UnkStruct_8003A90C {
    u8 unk0; /* its depth: under the last group of depth unk0 - 1 (func_8003AA94) */
    u8 unk1; /* its first normal (4214's func_80013F08) */
    u8 unk2; /* how many normals */
    u8 unk3; /* the first key */
    u8 unk4; /* how many keys */
    u8 unk5[2];
    /* flags: 0x80, the table's last entry; 0x20, 0x10, 8: unk8, unkA,
       unkC are values, else indices of the mesh's unk18 from the frame;
       4, 2, 1: unkE, unk10, unk12 the same (func_8003AA94) */
    u8 unk7;
    s16 unk8; /* where it is (x 16) */
    s16 unkA;
    s16 unkC;
    s16 unkE; /* its angles */
    s16 unk10;
    s16 unk12;
} UnkStruct_8003A90C;
SIZE_CHECK(UnkStruct_8003A90C, 0x14);

/* A face of a mesh: what kind (bits 8 to 11 of unk0: 3 and 4, three and
   four points; 5 to 8 others, 4214's func_80015B68), its group (bits 12
   to 14: 4214's func_80016A64 draws the groups its argument has bits
   for), whether it reflects (bit 15: 4214's func_80016E6C), how 4214's
   func_80015F38 draws it (bits 0 to 7) and where its colours are (bits
   16 to 31, a byte offset into the mesh's unk28), and its points'
   indices (func_8003A960) and its normals' (unk8). */
typedef struct UnkStruct_8003A9A0 {
    u32 unk0;
    u8 unk4[4];
    u8 unk8[4];
} UnkStruct_8003A9A0;
SIZE_CHECK(UnkStruct_8003A9A0, 0xC);

/* A count and its faces. */
typedef struct UnkStruct_8003A960 {
    s32 unk0;
    UnkStruct_8003A9A0 unk4[1]; /* (unk0 of them) */
} UnkStruct_8003A960;
SIZE_CHECK(UnkStruct_8003A960, 0x10);

/* What a model (UnkStruct_8003CF6C) is made of: func_8003CDAC,
   func_8003CE30 and func_8003D0F0 look its points up in it: the part
   known. */
typedef struct UnkStruct_8003CDAC {
    s32 unk0;
    s32 unk4;
    struct UnkStruct_800597C0 *unk8; /* its animated textures (48F14.h; the player's unk210) */
    union {
        u32 unk0; /* flags: bit 25, the points are unk38's */
        struct { /* (41EA0's func_800516A0 sets them one by one) */
            u16 unk0; /* how many frames */
            u32 unk2_0 : 4;
            u32 unk2_4 : 4;
            u32 unk3_0 : 1;
            u32 unk3_1 : 1;
            u32 unk3_2 : 1;
            u32 unk3_3 : 1;
            u32 unk3_4 : 1;
            u32 unk3_5 : 1;
            u32 unk3_6 : 1;
            u32 unk3_7 : 1;
        } unk1;
    } unkC;
    struct UnkStruct_80044988 *unk10; /* its animations (34DB0's func_80044988; 48F14's func_8005920C) */
    UnkStruct_8003A90C *unk14; /* its groups of faces (func_8003A960) */
    s16 *unk18; /* the groups' values; a model's unk48 is where its frame's start (func_8003AA94) */
    UnkStruct_8003CEA4 *unk1C; /* else unk30's indices into these */
    UnkStruct_8003CEA4 *unk20; /* the normals, as unk1C (4214's func_80013F08) */
    UnkStruct_8003A960 *unk24; /* its faces */
    struct UnkStruct_800172A8 *unk28; /* the faces' colours (4214's func_80015F38) */
    struct UnkStruct_80017058 *unk2C; /* sizes, a run per frame (4214's func_80016A64) */
    u8 unk30[4]; /* an index per point, 0xFF: none */
    struct UnkStruct_80013F08 *unk34; /* a point and a size per frame (func_8003D0F0,
                                         4214's func_800175F8) */
    UnkStruct_8003CE88 *unk38; /* unk0 points per frame */
} UnkStruct_8003CDAC;
SIZE_CHECK(UnkStruct_8003CDAC, 0x3C); /* (the part known) */

/* A model: what an UnkStruct_8003C980's unk34 points to, with a matrix
   and place at +4 as the others have (func_8003D9C4), and what 4214's
   func_80017508 draws: the part known. */
typedef struct UnkStruct_8003CF6C {
    UnkStruct_8003CDAC *unk0; /* what it is made of, or NULL */
    UnkStruct_8009AA38 unk4;
    UnkStruct_80044610 unk34; /* its point when unk0 is NULL (func_8003D0F0) */
    s32 unk40; /* a distance (func_8003CF6C): its frame's radius (4214's func_800175F8) */
    u16 unk44;
    u16 unk46; /* a radius (5F2F0's func_80070730 reads it signed: a player's) */
    s16 unk48; /* the frame of unk0 */
    u8 unk4A; /* flags: 0x10 (func_8003CF6C) */
    s8 unk4B; /* (73BA8: its sound, -1 for none; 280BC's func_800397AC: how many turrets) */
} UnkStruct_8003CF6C;
SIZE_CHECK(UnkStruct_8003CF6C, 0x4C); /* (the part known) */

/* A piece of an actor's (its unkC8), which func_8003B144 moves. */
typedef struct UnkStruct_8003B144 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10; /* 0: stopped */
    s8 unk12;
    s8 unk13;
} UnkStruct_8003B144;
SIZE_CHECK(UnkStruct_8003B144, 0x14);

/* The actors' base, 0xA0 bytes: 1ADB4's func_8002AD58, the handler every
   actor kind passes what it doesn't handle to, answers message 1 (what a
   kind's handler answers with its size: 0xA0, 0xA4, 0xCC, 0xD0, 0x120)
   with 0xA0, and sets it up with message 2 (func_8002A5F4).  Each kind is
   a struct that starts with it (UnkStruct_8003BA50, 30BD0's kinds).  It
   has a handler of its own, a value and its maximum (unk1C, unk1E: 2B10C's
   func_8003B65C tells the quarter it is in) and an entry of 2B10C's
   D_800A0C70 (unk20); an UnkStruct_8003C980 can be attached to one
   (func_8003D680, func_8003C980, func_8003B6A4): the part known. */
typedef struct UnkStruct_8002AD58 {
    struct UnkStruct_8002AD58 *unk0; /* the next in 3D084's list (D_8009FA40) */
    /* its kind's handler (2B10C's func_8003B2D0 for one kind): a message,
       itself, what goes with the message (a number or a pointer: 0xE, an
       UnkStruct_8003C9FC; 2, its definition), an argument */
    s32 (*unk4)(s32, struct UnkStruct_8002AD58 *, uintptr_t, s32);
    s32 unk8;
    /* commands (34DB0's func_800449F8: 0x32 to 0x34; 30BD0's
       func_80041728: 0x52, 0x53) and their values, unk0 0: the end */
    struct {
        u8 unk0; /* func_8003AA94 clears it */
        u8 unk1;
    } unkC[4];
    u16 unk14; /* flags: 0x800 (func_8003AA94); what 3D084's func_8004D69C
                  and func_8004DC64 look it up by */
    u8 unk16; /* a kind, 1 to 0x22 (func_8003BF50; func_8003AA94 makes kind 4; 30BD0's func_80041DC4: 0x22) */
    u8 unk17; /* 3D084's func_8004DD68 sends to the actors with the same */
    u8 unk18; /* 3D084's func_8004DDF4 sends to the actors with the same */
    u8 unk19; /* at most 0xF */
    u16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 unk20; /* its entry of D_800A0C70 */
    u8 unk21;
    s8 unk22; /* -1 (func_8003AA94) */
    u8 unk23;
    /* flags: 8, 0x4000, 0x40000, 0x400000 (unk22 to pass on: 30BD0's
       func_80041880); func_8003AA94 sets 0x120001D, clears 0x402000 */
    s32 unk24;
    UnkStruct_8003CF6C unk28; /* its model: an attached UnkStruct_8003C980's unk34 */
    UnkStruct_8003CDAC *unk74; /* what is left when it goes: its model (1ADB4's func_80031690) */
    UnkStruct_80044610 unk78; /* where it faces (3D084's func_8004E5F0; a player's: its unkA0) */
    s32 unk84;
    /* the nearest actor (51FD8's func_800620D8), unk90 its distance,
       one in its way: 3D084's func_8004EC74 sends 0xD while it isn't
       NULL (280BC's func_80037B28 slows down for it) */
    struct UnkStruct_8002AD58 *unk88;
    s32 unk8C; /* the unk8 of what hit it last, with 0x40000000, or 0 (1ADB4's
                   func_8002A810); a player's: of what ended it, 0x40000000
                   with it if it came by message 0xE (41EA0's func_80058378) */
    s16 unk90; /* 0x7F00 (func_8002A5F4) */
    u8 unk92; /* both 0 or not (func_8003B2D0) */
    u8 unk93;
    u8 *unk94; /* a text, run each time it is hit (41EA0's func_80058378) */
    u8 *unk98; /* a text of the mission's tEXT chunk, run when it goes
                  (3D084's func_8004D958, 5A31C's func_80069D68) */
    u8 *unk9C; /* another (3D084's func_8004DEE0) */
} UnkStruct_8002AD58;
SIZE_CHECK(UnkStruct_8002AD58, 0xA0);

/* What an actor is made from, as far as 1ADB4's func_8002A5F4 (message 2
   of func_8002AD58) reads it into the base; each kind's goes on past it
   (30BD0's kinds). */
typedef struct UnkStruct_8002A5F4 {
    union {
        u16 unk0; /* the actor's unk14 */
        s32 unk1; /* (48F14's makers write the word) */
    } unk0;
    u8 unk4; /* its kind: the actor's unk16 */
    u8 unk5[3];
    UnkStruct_80044610 unk8; /* where it is: the model's place and unk34 */
    s32 unk14; /* the actor's unk24 (0x80: 0x1000000 too, 0x400000 cleared) */
    s16 unk18; /* (48F14's makers: 0x28, 1000, 20000) */
    u16 unk1A; /* the actor's unk1A */
    u8 unk1C; /* the actor's unk18 */
    u8 unk1D; /* the actor's unk17 */
    u8 unk1E; /* the actor's unk23 */
    u8 unk1F; /* the actor's unk19 (at most 0xF) */
    u8 unk20; /* the actor's unk20 */
    u8 unk21; /* the actor's unk21 */
    u8 unk22; /* the actor's unk92 */
    u8 unk23; /* the actor's unk93 */
} UnkStruct_8002A5F4;
SIZE_CHECK(UnkStruct_8002A5F4, 0x24);

/* What a kind's handler gets with message 2 (its third argument), which
   it passes on to func_8002AD58: the part known. */
typedef struct UnkStruct_8003AA94 {
    void *unk0[2]; /* (3D084's UnkStruct_8004D444's) */
    union {
        UnkStruct_8002A5F4 *unk0; /* what the actor is made from (func_8002A5F4) */
        struct UnkStruct_8003AAC8 *unk1; /* kind 4 (2B10C's func_8003AA94) */
    } unk8;
} UnkStruct_8003AA94;
SIZE_CHECK(UnkStruct_8003AA94, 0xC); /* (the part known) */

/* The actor kinds 2B10C knows (kind 4 is func_8003B2D0's, 0xCC bytes;
   kinds 2, 7 and 0xF point to another actor): the part known. */
typedef struct UnkStruct_8003BA50 {
    UnkStruct_8002AD58 unk0;
    u8 unkA0; /* kind 4: what func_800175A0 draws it with */
    s8 unkA1; /* how many of unkC8 are left (func_8003B144) */
    s8 unkA2; /* how many unkC8 has */
    u8 unkA3;
    s16 unkA4; /* below it a piece stops (func_8003B144) */
    u8 unkA6[2];
    union {
        /* kind 4: a bit per face of its mesh, the faces whose points are
           all in one group (func_8003AA94; func_8003A960 clears them) */
        u32 unk0[8];
        struct {
            u8 unk0[0x18];
            UnkStruct_8002AD58 *unk18; /* kind 7: another, of kind 0x12 or not (func_8003BF50) */
            s32 unk1C; /* kind 0xF: 0, it goes off (5A31C's func_8006BA50) */
        } unk1;
    } unkA8;
    union {
        UnkStruct_8003B144 *unk0; /* kind 4 (func_8003B2D0's): its pieces, one per group of its mesh (func_8003AA94, func_8003B144) */
        UnkStruct_8002AD58 *unk1; /* kinds 2 and 0xF: as unkC0 (func_8003BF50) */
    } unkC8;
} UnkStruct_8003BA50;
SIZE_CHECK(UnkStruct_8003BA50, 0xCC); /* (the part known) */

/* What an object's +0x1C points to (8003C980 and 8003C7B8 read it, 34DB0's
   func_80044610 copies its place), in the list D_8009F320 (func_8003D0AC
   frees it): the part known. */
typedef struct UnkStruct_8003C980 {
    struct UnkStruct_8003C980 *unk0; /* the next in D_8009F320 */
    /* With unk38 == 0, unk1: what it is attached to (func_8003D680);
       else, unk0: its matrix and place, laid out as an object's
       (func_8003D9C4, when unk34 is NULL). */
    union {
        UnkStruct_8009AA38 unk0;
        struct {
            UnkStruct_8002AD58 *unk0;
            s32 unk4; /* its unk8, or -1 */
        } unk1;
    } unk4;
    UnkStruct_8003CF6C *unk34; /* whose matrix and place win (func_8003D9C4) */
    u8 unk38; /* 0: unk4 is unk4.unk1 */
    u8 unk39; /* flags: 1 (3B290's func_8004AAD4 sets it), 2 (unk34 is
                 its own block: func_8003CF20), 4, 8 (unk3E is 0) */
    s16 unk3A; /* how many objects use it (func_8003C7B8; 3B290's pieces
                  count too, func_8004AAD4): 0, it goes (func_8003D240) */
    s16 unk3C; /* a size: its model's unk40 >> 4, or the block's unk0 >> 4 */
    s16 unk3E; /* how many of those ... (func_8003C7B8) */
    /* the actor's unk92 and unk93 (func_8003D680), tested as one
       (func_8003CF6C) */
    union {
        u16 unk0;
        u8 unk1[2];
    } unk40;
    u8 unk42; /* what the actor's handler answers to 0x10, or 1 */
    u8 unk43;
    struct UnkStruct_8003FD74 *unk44; /* what it was made from (2FD70) */
    UnkStruct_8003F428 *unk48; /* its handler (func_8003F428) */
} UnkStruct_8003C980;
SIZE_CHECK(UnkStruct_8003C980, 0x4C); /* (the part known) */

/* Every object's first 0x64 bytes: func_8003C14C (2B10C) sets them from
   the object's record, and the kinds allocate 0x68 bytes and more. */
typedef struct UnkStruct_8003C14C {
    struct UnkStruct_8003C14C *unk0; /* the next in a list (34DB0's func_800445B0) */
    s16 unk4;
    u8 unk6;
    s8 unk7; /* -1: none (func_8003CA80) */
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18; /* func_8003CAE4 counts it down */
    u16 unk1A; /* flags: 0x800, 0x1000 (func_8003CAE4) */
    UnkStruct_8003C980 *unk1C;
    UnkStruct_8003C2A4 *unk20; /* its record */
    /* its kind's handler: a message, the object, two arguments (the first,
       and what it returns, may be an address) */
    intptr_t (*unk24)(s32, struct UnkStruct_8003C14C *, uintptr_t, s32);
    UnkStruct_80044610 unk28; /* where it is */
    UnkStruct_8009AA38 unk34; /* its matrix (set from D_8009AA38) and ... */
} UnkStruct_8003C14C;
SIZE_CHECK(UnkStruct_8003C14C, 0x64);

/* A place on 3D084's map (func_8004EDC8 shows it), a 0x200th of a
   position's; 30BD0's func_80042504 copies it as a word. */
typedef union UnkStruct_8004EDC8 {
    struct {
        s16 unk0; /* z / 0x200 */
        s16 unk2; /* x / 0x200 */
    } unk0;
    s32 unk1;
} UnkStruct_8004EDC8;
SIZE_CHECK(UnkStruct_8004EDC8, 4);

/* An actor kind of 30BD0's, 0xD0 bytes: its handler is func_800426A8,
   which func_80042504 sets up from an UnkStruct_80042504; it puts itself
   in a player's unk300 or both (func_800423F0), and commands 0x4B and
   0x4C change unkA4 and unkA8 (func_800425BC).  3D084's func_8004EDC8
   shows its eight places on the map. */
typedef struct UnkStruct_800426A8 {
    UnkStruct_8002AD58 unk0;
    s8 unkA0; /* which player's unk300: 0, 1, else both (func_800423F0) */
    u8 unkA1; /* 1: not in their unk300 yet */
    u8 unkA2;
    u8 unkA3;
    /* eight fields of three bits, one per place (command 0x4B: the field,
       the value; 4: shown) */
    u32 unkA4;
    /* as an actor's unk23: a colour of D_800A6F60 (the low five bits:
       command 0x4C, the byte and the value), 3 bits more */
    u8 unkA8[8];
    UnkStruct_8004EDC8 unkB0[8];
} UnkStruct_800426A8;
SIZE_CHECK(UnkStruct_800426A8, 0xD0);

#endif /* GAME_OBJECT_H */
