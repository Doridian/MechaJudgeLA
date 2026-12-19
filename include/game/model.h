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
    struct UnkStruct_80016A64 *unk24; /* its polygons */
    struct UnkStruct_800172A8 *unk28; /* their colours (UnkStruct_80015B68's unk2) */
    struct UnkStruct_80017058 *unk2C; /* sizes, a run per frame */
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

/* A polygon of a model (0xC; unk24 of the model has their count, then
   them): bit fields of a word, then its corners' vertices (unk4) and
   normals (unk8). */
typedef struct UnkStruct_80015B68 {
    u32 unk0_0 : 8;  /* how func_80015F38 draws it: bit 0, bit 1 (semi-
                        transparent), bit 6 (four corners), bits 4-7 */
    u32 unk0_8 : 4;  /* its kind: 3 and 4 three and four corners; 5, 6, 7, 8 */
    u32 unk0_12 : 3; /* its group (func_80016A64 draws the groups its third
                        argument has bits for) */
    u32 unk0_15 : 1; /* it reflects (func_80016E6C) */
    u32 unk2 : 16;   /* where its colours are, in the model's unk28 */
    u8 unk4[4];
    u8 unk8[4];
} UnkStruct_80015B68;
SIZE_CHECK(UnkStruct_80015B68, 0xC);

/* A polygon on its way to the GPU (func_80015B68 fills it in, from the
   vertices on the screen): its corners (the GTE's SXY), its depth, and
   what the model's instance draws it with. */
typedef struct UnkStruct_80015830 {
    s32 unk0[4]; /* x | y << 16 */
    s32 unk10;   /* its depth, less func_80015B68's fourth argument */
    u8 unk14;
    u8 unk15; /* in the GPU code: 2 when it's semi-transparent */
    u16 unk16;
    UnkStruct_80044610 unk18; /* the eye, in the model's space (16ths) */
    u32 unk24;                /* the reflection's CLUT << 16 | its texture page */
} UnkStruct_80015830;
SIZE_CHECK(UnkStruct_80015830, 0x28);

/* A textured polygon as 4214 builds it, 0x34 bytes from D_8009F9F0:
   libgpu's POLY_FT3 or POLY_FT4 with each corner's x and y as one word
   (the GTE's SXY) and the colour with the code as one word. */
typedef struct UnkStruct_80016E6C {
#ifdef TARGET_PC
    void *addr;
    uintptr_t len;
#else
    u32 addr : 24;
    u32 len : 8;
#endif
    u32 unk4; /* r0, g0, b0, code */
    s32 unk8; /* x0, y0 */
    u8 unkC[2]; /* u0, v0 */
    u16 unkE;   /* clut */
    s32 unk10;
    u8 unk14[2];
    u16 unk16; /* tpage */
    s32 unk18;
    u8 unk1C[2];
    u16 unk1E;
    s32 unk20;
    u8 unk24[2];
    u16 unk26;
    u8 unk28[0xC];
} UnkStruct_80016E6C;
SIZE_CHECK(UnkStruct_80016E6C, 0x34); /* (the part known) */

/* A model's polygons: how many, then each. */
typedef struct UnkStruct_80016A64 {
    s32 unk0;
    UnkStruct_80015B68 unk4[1];
} UnkStruct_80016A64;
SIZE_CHECK(UnkStruct_80016A64, 0x10); /* (the part known: unk4 goes on) */

/* A polygon's colours, or its texture's (func_800172A8), a byte offset
   (its unk2) into the model's unk28. */
typedef struct UnkStruct_800172A8 {
    u32 unk0; /* r, g, b << 8 */
    u32 unk4;
    u32 unk8;
    u32 unkC;
} UnkStruct_800172A8;
SIZE_CHECK(UnkStruct_800172A8, 0x10); /* (the part known) */

/* A run of sizes (a frame's: func_80015B68's polygons of kinds 5 and 6). */
typedef struct UnkStruct_8001484C {
    s32 unk0;
    s16 unk4[1];
} UnkStruct_8001484C;
SIZE_CHECK(UnkStruct_8001484C, 0x8); /* (the part known: unk4 goes on) */

/* A model's runs of sizes, one per frame. */
typedef struct UnkStruct_80017058 {
    s32 unk0;
    UnkStruct_8001484C *unk4[1];
} UnkStruct_80017058;
SIZE_CHECK(UnkStruct_80017058, 0x8); /* (the part known: unk4 goes on) */

#endif /* GAME_MODEL_H */
