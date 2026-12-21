/* 5CCC4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_5CCC4_H
#define OBJ_5CCC4_H

#include "common.h"
#include "game/object.h"
#include "game/model.h"
#include "5F2F0.h"

/* What 550BC's handwritten func_800646BC makes of a point of the ground. */
typedef struct UnkStruct_800646BC {
    s32 unk0; /* where it is on the screen, x and y */
    s16 unk4; /* its depth */
    u8 unk6;
    u8 unk7; /* where it is outside: flags (func_800648E8) */
} UnkStruct_800646BC;
SIZE_CHECK(UnkStruct_800646BC, 8);

/* A vertex of a sphere's (UnkStruct_8006C84C), or what text0's
   func_8001047C makes of one in the same place. */
typedef union UnkStruct_8009FA08 {
    SVECTOR in;
    UnkStruct_8001047C out;
    UnkStruct_800646BC ground;
    s16 unk0[4]; /* in, by the axis (func_8006CAAC) */
} UnkStruct_8009FA08;
SIZE_CHECK(UnkStruct_8009FA08, 8);

/* A sphere's face (func_8006C768): 3 or 4 and as many vertices. */
typedef struct UnkStruct_8006C768 {
    s8 unk0; /* how many */
    s8 unk1[4]; /* their indices */
} UnkStruct_8006C768;
SIZE_CHECK(UnkStruct_8006C768, 5);

/* A sphere (a 16th of one, which func_8006CB58 draws up to 16 times,
   mirrored and turned): func_8006C84C makes it, func_8006CA68 frees it. */
typedef struct UnkStruct_8006C84C {
    UnkStruct_8009FA08 *unk0; /* unkA vertices (4096 = 1.0) */
    UnkStruct_8006C768 *unk4; /* unk8 faces */
    s16 unk8;
    s16 unkA;
    s8 unkC; /* how many faces in the longest ring (with flag 1, half) */
    s8 unkD; /* how many rings */
    UnkStruct_8009FA08 *unk10; /* where the vertices go: D_8009FA08 */
    u8 *unk14; /* and their flags: 4214's D_8009FA1C */
    u8 unk18; /* flags: 1; 2, not the lower half; 4, not the back half; 8, it turns
                 with the matrix it is given; 0x10, another shape (func_8006C4C4) */
    u8 unk19[3];
} UnkStruct_8006C84C;
SIZE_CHECK(UnkStruct_8006C84C, 0x1C);

/* One of the ways func_8006CB58 draws an UnkStruct_8006C84C. */
typedef struct UnkStruct_8006CAAC {
    s16 unk0; /* the size by axis, < 0 mirrored */
    s16 unk2;
    s16 unk4;
    s8 unk6; /* which of a vertex's axes is x: 0 or 2 */
    s8 unk7; /* and z */
} UnkStruct_8006CAAC;
SIZE_CHECK(UnkStruct_8006CAAC, 8);

/* The colour of a sphere's rings as func_8006CB58 goes down them. */
typedef struct UnkStruct_8006CE0C {
    UnkStruct_8006F898 unk0;
    u16 unk4[3]; /* r, g, b x 16 */
    u16 unkA[3]; /* how much they change per ring */
} UnkStruct_8006CE0C;
SIZE_CHECK(UnkStruct_8006CE0C, 0x10);

/* The eight ways a ring's eighth is turned (func_8006DC24). */
typedef struct UnkStruct_8009B214 {
    u32 unk0 : 1; /* x negated */
    u32 unk1 : 1; /* z negated */
    u32 unk2 : 1; /* x and z swapped */
} UnkStruct_8009B214;
SIZE_CHECK(UnkStruct_8009B214, 4);

/* func_8001047C's flags of a ring's corners, several tested at once. */
typedef union UnkStruct_8006DC24 {
    u8 unk0[8];
    u16 unk1[4];
    u32 unk2[2];
} UnkStruct_8006DC24;
SIZE_CHECK(UnkStruct_8006DC24, 8);

/* Where the vertices of a sphere go (a common: 550BC's and 51FD8's too). */
extern UnkStruct_8009FA08 *D_8009FA08;

extern UnkStruct_8009B214 D_8009B214[8];

/* (41EA0's func_80055E10, by the player's buttons: 0 to 2.) */
void func_8006C4C4(UnkStruct_8009FA08 *verts, s16 step, s16 squash);
void func_8006C768(UnkStruct_8006C768 *faces, s16 n, s16 arg2, s16 count);
/* A sphere of steps of (about) step degrees, 4096 to the turn. */
UnkStruct_8006C84C *func_8006C84C(s16 step, u8 flags);
void func_8006CA68(UnkStruct_8006C84C *arg0);
void func_8006CAAC(UnkStruct_8009FA08 *out, UnkStruct_8009FA08 *in, s16 count, UnkStruct_8006CAAC *way, s16 index);
/* Draws one at m, its colour from r0, g0, b0 at the top to r1, g1, b1. */
void func_8006CB58(UnkStruct_8006C84C *arg0, UnkStruct_8009AA38 *m, s32 size, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1,
                   u8 b1);
void func_8006D520(UnkStruct_8006EB80 *obj);
void func_8006D770(UnkStruct_8003C14C *list, s32 arg1);
void func_8006DC24(UnkStruct_8006EB80 *obj, UnkStruct_80044610 *pos);
void func_8006E720(UnkStruct_8006EB80 *obj);
/* The handler of 5F2F0's kind 0x5C (its func_8006EB80). */
intptr_t func_8006E814(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8006E988(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos);

#endif /* OBJ_5CCC4_H */
