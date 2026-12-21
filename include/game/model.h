/* What 4214 alone uses of the game's 3D models (game/object.h's
   UnkStruct_8003CDAC) and their instances (UnkStruct_8003CF6C) as it draws
   them (docs/DECOMPILING.md, "Headers"): vertices through the GTE (text0's
   func_8001047C, func_8001010C), parts with matrices of their own
   (func_80013CB8), frames of animation, polygons into GPU primitives.
   The part known. */
#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "common.h"
#include "psyq/libgte.h"
#include "game/object.h"

/* What a model has for each frame: a point (func_80013F08 asks
   func_80019E70 whether it shows) and its size (func_800175F8); a box
   (51FD8's func_800618CC). */
typedef struct UnkStruct_800175F8 {
    SVECTOR unk0; /* the box's centre, 16ths; its pad: half its size in x */
    s16 unk8;     /* half its size in y */
    s16 unkA;     /* and in z */
    s16 unkC; /* a radius, 16ths (func_80013AF0) */
    u16 unkE;
} UnkStruct_800175F8;
SIZE_CHECK(UnkStruct_800175F8, 0x10);

typedef struct UnkStruct_80013F08 {
    s32 unk0; /* how many boxes a frame has: above 1, the first is around the others */
    s32 unk4; /* the bytes from a frame's box to its next one (each box's frames are together) */
    UnkStruct_800175F8 unk8[1];
} UnkStruct_80013F08;
SIZE_CHECK(UnkStruct_80013F08, 0x18); /* (the part known: unk8 goes on) */

/* What text0's func_8001047C makes of a vertex: where it is on the screen
   and how deep (the GTE's SXY2 and SZ3). */
typedef struct UnkStruct_8001047C {
    s32 unk0; /* x and y, a half each (30BD0's func_80042004 copies it whole) */
    s16 unk4; /* the depth (func_80042004 reads a half) */
    s16 unk6;
} UnkStruct_8001047C;
SIZE_CHECK(UnkStruct_8001047C, 0x8);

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

/* A corner's texture coordinates, u and v (4214's func_80016C88 writes
   them), or the two as one (30BD0's func_80042004). */
typedef union UnkStruct_80016C88 {
    u8 unk0[2];
    u16 unk1;
} UnkStruct_80016C88;
SIZE_CHECK(UnkStruct_80016C88, 2);

/* A textured polygon as 4214 builds it, in a slot of D_8009F9F0 (4214.h):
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
    UnkStruct_80016C88 unkC; /* u0, v0 */
    u16 unkE;   /* clut */
    s32 unk10;
    UnkStruct_80016C88 unk14;
    u16 unk16; /* tpage */
    s32 unk18;
    UnkStruct_80016C88 unk1C;
    u16 unk1E;
    s32 unk20;
    UnkStruct_80016C88 unk24;
    u16 unk26;
} UnkStruct_80016E6C;
SIZE_CHECK(UnkStruct_80016E6C, 0x28);

/* A polygon's colours, or its texture's (func_800172A8), a byte offset
   (its unk2) into the model's unk28. */
typedef struct UnkStruct_800172A8 {
    u32 unk0; /* r, g, b << 8 */
    u32 unk4;
    u32 unk8;
    u32 unkC;
} UnkStruct_800172A8;
SIZE_CHECK(UnkStruct_800172A8, 0x10); /* (the part known) */

/* A polygon on its own (4214's func_800172A8): its corners on the screen
   and its normal. */
typedef struct UnkStruct_800172A8_Points {
    UnkStruct_8001047C unk0[4];
    SVECTOR unk20;
} UnkStruct_800172A8_Points;
SIZE_CHECK(UnkStruct_800172A8_Points, 0x28);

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
