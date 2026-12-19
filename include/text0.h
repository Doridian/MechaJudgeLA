/* text0: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_TEXT0_H
#define OBJ_TEXT0_H

#include "common.h"
#include "psyq/libgte.h"
#include "game/object.h"
#include "4214.h"
#include "game/model.h"

/* SetGeomOffset(arg0, arg1), then SetGeomScreen(arg2). */
void func_80010030(s32 arg0, s32 arg1, s32 arg2);
/* n vectors through the GTE's rotation (handwritten). */
void func_8001006C(UnkStruct_80044610 *in, UnkStruct_80044610 *out, s32 n);
void func_80010234(SVECTOR *in, UnkStruct_80044610 *out, s32 n);
/* out = a x b (the GTE's outer product, at a 16th of the precision). */
void func_80010974(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out);
/* n vertices through the GTE's rotation (func_800101D4) or its light
   matrix (func_8001010C: normals), and onto the screen (func_8001047C:
   each one's flag in flags, all of them or'ed returned). */
void func_8001010C(SVECTOR *in, SVECTOR *out, s32 n);
/* func_8001010C with each y less a 16th (eu's and de's own). */
#if VERSION_EU
void func_8001016C_eu(SVECTOR *in, SVECTOR *out, s32 n);
#elif VERSION_DE
void func_8001016C_de(SVECTOR *in, SVECTOR *out, s32 n);
#endif
void func_800101D4(SVECTOR *in, SVECTOR *out, s32 n);
s32 func_8001047C(SVECTOR *in, UnkStruct_8001047C *out, u8 *flags, s32 n);
/* m into the GTE's rotation (handwritten); func_80010820 the same from
   a rotation's rows alone. */
void func_80010750(UnkStruct_800188D0 *m);
void func_80010820(UnkStruct_80044610 *rows);

#endif /* OBJ_TEXT0_H */
