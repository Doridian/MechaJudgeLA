/* The game's objects: what every kind has in common, as 2B10C's functions
   handle it (docs/DECOMPILING.md, "Headers").  Each kind is a struct of
   its owner's that starts with UnkStruct_8003C14C. */
#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "common.h"

/* A record of a mission file's tACT chunks (the tag 0x74414354, "TCAt" in
   the file's byte order: 7,585 of them in CW/'s missions), as far as
   2B10C's func_8003C14C reads it; each kind's record goes on past it
   (34DB0's is 0x60 bytes). */
typedef struct UnkStruct_8003C2A4 {
    u8 unk0[0x15];
    u8 unk15;
    u8 unk16;
    u8 unk17[7];
    u8 unk1E;
    u8 unk1F;
    s32 unk20;
    s32 unk24;
    u8 unk28;
    u8 unk29;
    s16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u8 unk30[2];
    u16 unk32;
} UnkStruct_8003C2A4;
SIZE_CHECK(UnkStruct_8003C2A4, 0x34); /* (the part known) */

struct UnkStruct_8003C14C;

/* Three words copied as one (34DB0's func_80044610 copies them whole,
   loads before stores). */
typedef struct UnkStruct_80044610 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} UnkStruct_80044610;
SIZE_CHECK(UnkStruct_80044610, 0xC);

/* What an object's +0x1C points to (8003C980 and 8003C7B8 read it, 34DB0's
   func_80044610 copies its unk28): the part known. */
typedef struct UnkStruct_8003C980 {
    u8 unk0[0x28];
    UnkStruct_80044610 unk28;
    struct UnkStruct_8003C14C *unk34;
    u8 unk38;
    u8 unk39; /* flags (3B290's func_8004AAD4 sets 1) */
    u16 unk3A; /* how many of 3B290's pieces point to it (func_8004AAD4) */
} UnkStruct_8003C980;
SIZE_CHECK(UnkStruct_8003C980, 0x3C); /* (the part known) */

/* Every object's first 0x64 bytes: func_8003C14C (2B10C) sets them from
   the object's record, and the kinds allocate 0x68 bytes and more. */
typedef struct UnkStruct_8003C14C {
    struct UnkStruct_8003C14C *unk0; /* the next in a list (34DB0's func_800445B0) */
    s16 unk4;
    u8 unk6;
    u8 unk7;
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
    u16 unk18;
    u16 unk1A;
    UnkStruct_8003C980 *unk1C;
    UnkStruct_8003C2A4 *unk20; /* its record */
    /* its kind's handler: a message, the object, two arguments */
    s32 (*unk24)(s32, struct UnkStruct_8003C14C *, s32, s32);
    UnkStruct_80044610 unk28;
    s32 unk34[9]; /* set from D_8009AA38 */
    s32 unk58;
    s32 unk5C;
    s32 unk60;
} UnkStruct_8003C14C;
SIZE_CHECK(UnkStruct_8003C14C, 0x64);

#endif /* GAME_OBJECT_H */
