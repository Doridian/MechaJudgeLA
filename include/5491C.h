/* 5491C: what other objects use of it (docs/DECOMPILING.md, "Headers"):
   which tiles of the ground around a place show. */
#ifndef OBJ_5491C_H
#define OBJ_5491C_H

#include "common.h"
#include "game/model.h"
#include "game/object.h"
#include "psyq/libgte.h"

/* A ball around a square of a tile: its middle's height and its radius
   (/ 16). */
typedef struct UnkStruct_8006411C {
    s16 unk0; /* the radius */
    s16 unk2; /* the height */
} UnkStruct_8006411C;
SIZE_CHECK(UnkStruct_8006411C, 4);

/* What a tile's polygons use, copied on 550BC's stack (func_80065134):
   51FD8's func_800639D4 makes the three from unk8's two halves, how many
   unk0 and unk8 have. */
typedef struct UnkStruct_800648E8 {
    UnkStruct_80016C88 *unk0;
    UnkStruct_80016C88 *unk4;
    union {
        s32 unk0;
        UnkStruct_80016C88 *unk1; /* texture coordinates, after unk5D0's entries */
    } unk8;
} UnkStruct_800648E8;
SIZE_CHECK(UnkStruct_800648E8, 0xC);

/* A tile of the ground (a sector: a Sect chunk of 51FD8's func_800639D4),
   16 by 16 cells of 17 by 17 points. */
typedef struct UnkStruct_8006429C {
    UnkStruct_800648E8 unk0;
    s8 unkC[17 * 17][3]; /* the points, 17 a row: three heights each */
    s8 unk36F;          /* its light effect: its entry of 51FD8's D_800A6F38, or -1 */
    u8 unk370[4];
    /* the tile's ball, its four quarters' (1 to 4), then those of each
       quarter's (5 to 20) */
    UnkStruct_8006411C unk374[21];
    s8 unk3C8; /* (550BC's func_80065744) */
    s8 unk3C9;
    s16 unk3CA;         /* how many of unk5D0 */
    u16 unk3CC[16 * 16]; /* the cells, 16 a row: how many polygons in the low four bits, where in the rest (bytes from unk5D0) */
    u8 unk5CC[4];
    u32 unk5D0[1];      /* the polygons: the kind (550BC's D_8009AFE8) in bits 15 to 21 */
} UnkStruct_8006429C;
SIZE_CHECK(UnkStruct_8006429C, 0x5D4); /* (the part known: unk5D0 goes on) */

/* The ground's map (the data of a GRDB chunk, 51FD8's func_80063DC8). */
typedef struct UnkStruct_8009F80C {
    s32 unk0;
    s32 unk4; /* how many tiles a row has */
    s32 unk8; /* how many rows */
    UnkStruct_80044610 unkC;
    s32 unk18; /* how many tiles at each edge are not played in */
    u8 unk1C[8];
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
