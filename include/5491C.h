/* 5491C: what other objects use of it (docs/DECOMPILING.md, "Headers"):
   which tiles of the ground around a place show. */
#ifndef OBJ_5491C_H
#define OBJ_5491C_H

#include "common.h"
#include "psyq/libgte.h"

/* A ball around a square of a tile: its middle's height and its radius
   (/ 16). */
typedef struct UnkStruct_8006411C {
    s16 unk0; /* the radius */
    s16 unk2; /* the height */
} UnkStruct_8006411C;
SIZE_CHECK(UnkStruct_8006411C, 4);

/* A tile of the ground: the part known. */
typedef struct UnkStruct_8006429C {
    u8 unk0[0x374];
    /* the tile's ball, its four quarters' (1 to 4), then those of each
       quarter's (5 to 20) */
    UnkStruct_8006411C unk374[21];
} UnkStruct_8006429C;
SIZE_CHECK(UnkStruct_8006429C, 0x3C8); /* (the part known) */

/* The ground's map: the part known. */
typedef struct UnkStruct_8009F80C {
    s32 unk0;
    s32 unk4; /* how many tiles a row has */
    u8 unk8[0x1C];
    u32 unk24[1]; /* a tile each: its index in D_8009F808 in bits 2 to 15 */
} UnkStruct_8009F80C;
SIZE_CHECK(UnkStruct_8009F80C, 0x28); /* (the part known: unk24 goes on) */

/* A point, copied as its two words. */
typedef union UnkStruct_80064678 {
    SVECTOR unk0;
    s32 unk1[2];
} UnkStruct_80064678;
SIZE_CHECK(UnkStruct_80064678, 8);

/* A tile near a place (func_80064460; 550BC's D_800AB3B8 has 25 a view). */
typedef struct UnkStruct_80064460 {
    s32 unk0; /* a bit per 16th that shows, 0: none */
    UnkStruct_8006429C *unk4;
    UnkStruct_80064678 unk8; /* where it is from the view */
} UnkStruct_80064460;
SIZE_CHECK(UnkStruct_80064460, 0x10);

/* (Commons: 51FD8 and 550BC have them too.) */
extern UnkStruct_8006429C **D_8009F808;
extern UnkStruct_8009F80C *D_8009F80C;

s32 func_8006411C(SVECTOR *pos, s32 size, UnkStruct_8006411C *balls);
s32 func_8006429C(UnkStruct_8006429C *tile, SVECTOR pos);
/* The 5 x 5 tiles from (x, z). */
void func_80064460(s32 x, s32 z, UnkStruct_80064460 *out);

#endif /* OBJ_5491C_H */
