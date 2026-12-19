/* text0 (the handwritten GTE code before 361C): what other objects use of
   it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_TEXT0_H
#define OBJ_TEXT0_H

#include "common.h"
#include "game/object.h"

/* SetGeomOffset(arg0, arg1), then SetGeomScreen(arg2). */
void func_80010030(s32 arg0, s32 arg1, s32 arg2);
/* n rows of three through the GTE's matrix: in into out (2B10C's
   func_8003AA94: 4, a matrix and its vector). */
void func_8001006C(UnkStruct_8009AA38 *in, UnkStruct_8009AA38 *out, s32 n);
/* Loads a matrix into the GTE (2B10C's func_8003AA94). */
void func_80010820(UnkStruct_800188D0 *arg0);

#endif /* OBJ_TEXT0_H */
