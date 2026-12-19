/* The game's 3D models and their instances, as 4214 draws them
   (docs/DECOMPILING.md, "Headers"): vertices through the GTE (text0's
   func_8001047C, func_8001010C), parts with matrices of their own
   (func_80013CB8), frames of animation.  The part known. */
#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "common.h"
#include "psyq/libgte.h"
#include "game/object.h"

/* A rotation (three rows of three words, 0x10000 = 1.0: D_8009AA38 is the
   identity; func_800188D0 makes it from three angles of 4096 to the turn)
   and a translation. */
typedef struct UnkStruct_800188D0 {
    UnkStruct_80044610 unk0[3];
    UnkStruct_80044610 unk24;
} UnkStruct_800188D0;
SIZE_CHECK(UnkStruct_800188D0, 0x30);

/* A part of a model, 0x14 bytes (func_80013F08 goes through them until one
   has 0x80 in unk7): its matrix (of D_800A0300; its parent's is the one
   before), and a translation (unk8-unkC, 16ths) and three angles
   (unkE-unk12), each the value itself when its bit of unk7 is set, else
   where it is in the animation's values. */
typedef struct UnkStruct_80013CB8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7; /* 0x20, 0x10, 8: unk8, unkA, unkC are values; 4, 2, 1: unkE,
                unk10, unk12; 0x80: the last */
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} UnkStruct_80013CB8;
SIZE_CHECK(UnkStruct_80013CB8, 0x14);

/* A run of vertices (or normals): how many, then each. */
typedef struct UnkStruct_8001428C {
    s32 unk0;
    SVECTOR unk4[1];
} UnkStruct_8001428C;
SIZE_CHECK(UnkStruct_8001428C, 0xC); /* (the part known: unk4 goes on) */

/* A model's vertices (unk1C) or normals (unk20), a run per frame. */
typedef struct UnkStruct_80014490 {
    s32 unk0;
    UnkStruct_8001428C *unk4[1];
} UnkStruct_80014490;
SIZE_CHECK(UnkStruct_80014490, 0x8); /* (the part known: unk4 goes on) */

/* What a model has for each frame: a point (func_80013F08 asks
   func_80019E70 whether it shows) and its size (func_800175F8). */
typedef struct UnkStruct_800175F8 {
    SVECTOR unk0;
    u16 unk8;
    s16 unkA;
    s16 unkC; /* a radius, 16ths (func_80013AF0) */
    u16 unkE;
} UnkStruct_800175F8;
SIZE_CHECK(UnkStruct_800175F8, 0x10);

typedef struct UnkStruct_80013F08 {
    s32 unk0;
    s32 unk4;
    UnkStruct_800175F8 unk8[1];
} UnkStruct_80013F08;
SIZE_CHECK(UnkStruct_80013F08, 0x18); /* (the part known: unk8 goes on) */

/* A model. */
typedef struct UnkStruct_80017668 {
    u8 unk0[0xC];
    u32 unkC; /* 1 << 25: parts (unk14, unk18; unk38 the vertices), else a
                 run of vertices per frame (unk1C, unk20); 1 << 30 */
    s32 unk10;
    UnkStruct_80013CB8 *unk14; /* its parts */
    s16 *unk18;                /* the parts' animation values */
    UnkStruct_80014490 *unk1C; /* vertices */
    UnkStruct_80014490 *unk20; /* normals */
    u8 unk24[0xC];
    u8 unk30[4]; /* a part's vertex (func_80017668) */
    UnkStruct_80013F08 *unk34;
    UnkStruct_8001428C *unk38; /* vertices, unk0 a frame */
} UnkStruct_80017668;
SIZE_CHECK(UnkStruct_80017668, 0x3C); /* (the part known) */

/* An instance of a model (func_80013AF0 sets it up). */
typedef struct UnkStruct_80013AF0 {
    UnkStruct_80017668 *unk0;
    UnkStruct_800188D0 unk4; /* where it is */
    u8 unk34[0xC];
    s32 unk40; /* its frame's radius */
    u16 unk44;
    u16 unk46;
    s16 unk48; /* its frame */
    u8 unk4A;  /* 0x40: its model's unkC & 1 << 30; 0x10, 8, 4: from
                  func_80013AF0's third argument */
} UnkStruct_80013AF0;
SIZE_CHECK(UnkStruct_80013AF0, 0x4C); /* (the part known) */

/* Where a model's part is put (func_8001428C has one for each part): a
   translation (16ths) and two angles of 4096 to the turn. */
typedef struct UnkStruct_80014164 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6[6];
    s16 unkC;
    s16 unkE;
    u8 unk10[4];
} UnkStruct_80014164;
SIZE_CHECK(UnkStruct_80014164, 0x14);

/* What text0's func_8001047C makes of a vertex: where it is on the screen
   and how deep (the GTE's SXY2 and SZ3). */
typedef struct UnkStruct_8001047C {
    DVECTOR unk0;
    s32 unk4;
} UnkStruct_8001047C;
SIZE_CHECK(UnkStruct_8001047C, 0x8);

#endif /* GAME_MODEL_H */
