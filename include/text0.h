/* text0 (the handwritten GTE code before 361C): what other objects use of
   it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_TEXT0_H
#define OBJ_TEXT0_H

#include "common.h"
#include "game/object.h"
#include "psyq/libgte.h"

/* SetGeomOffset(arg0, arg1), then SetGeomScreen(arg2). */
void func_80010030(s32 arg0, s32 arg1, s32 arg2);
/* n rows of three through the GTE's matrix: in into out (2B10C's
   func_8003AA94: 4, a matrix and its vector). */
void func_8001006C(UnkStruct_8009AA38 *in, UnkStruct_8009AA38 *out, s32 n);
/* n points (three halves each) through the GTE's matrix into out, x 16,
   y negated (30BD0's func_80041488: a model's point). */
void func_80010234(UnkStruct_8003CED8 *in, UnkStruct_80044610 *out, s32 n);
/* Loads a matrix and its vector into the GTE (30BD0's func_80041488). */
void func_80010750(UnkStruct_8009AA38 *m);
/* A point on the screen as func_8001047C gives it. */
typedef struct UnkStruct_8001047C {
    s32 unk0; /* x and y, a half each */
    s16 unk4; /* its depth */
    s16 unk6;
} UnkStruct_8001047C;
SIZE_CHECK(UnkStruct_8001047C, 8);

/* n points through the GTE's perspective into out, a byte of flags each
   into flags (30BD0's func_80042128). */
s32 func_8001047C(SVECTOR *in, UnkStruct_8001047C *out, u8 *flags, s32 n);
/* Loads a matrix into the GTE (2B10C's func_8003AA94). */
void func_80010820(UnkStruct_800188D0 *arg0);

#endif /* OBJ_TEXT0_H */
