/* A874: the game's vector and matrix helpers (docs/DECOMPILING.md,
   "Headers"); vectors are UnkStruct_80044610s, 0x10000 = 1.0. */
#ifndef OBJ_A874_H
#define OBJ_A874_H

#include "common.h"
#include "game/object.h"
#include "psyq/libgte.h"

/* The length of (vec[0], vec[1]), roughly, without a square root. */
s32 func_8001A074(s32 *vec);
/* (2B10C's func_8003CF6C: of a difference of two places, compared with a
   distance.) */
s32 func_8001A100(UnkStruct_80044610 *arg0);
/* The distance from a to b across x and z, roughly. */
s32 func_8001A13C(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
/* v scaled to length 1.0 (0x10000). */
void func_8001A180(UnkStruct_80044610 *v);
s32 func_8001A314(UnkStruct_80044610 *v);
/* The distance from a to b, roughly: the largest difference plus a quarter
   of the other two. */
s32 func_8001A4E8(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
void func_8001A578(s32 angle, s32 *vec);
s32 func_8001A644(VECTOR *v);
/* b moved a quarter of the way to a. */
void func_8001A6F8(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
s32 func_8001A750(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
s32 func_8001A7AC(s32 *vec);
/* out = in turned by m's rotation (its transpose), 0x10000 = 1.0. */
void func_8001A81C(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* The same, then moved by m's unk24. */
void func_8001A970(UnkStruct_8009AA38 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* a . b */
s32 func_8001AB00(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
void func_8001AB78(s32 scale, UnkStruct_80044610 *v);
void func_8001ABE0(s32 scale, s32 *v);
/* out = a + b * scale */
void func_8001AC28(UnkStruct_80044610 *a, UnkStruct_80044610 *b, s32 scale, UnkStruct_80044610 *out);
void func_8001ACA4(UnkStruct_80044610 *a, UnkStruct_80044610 *b, s32 scale, UnkStruct_80044610 *out);
/* out = b x a */
void func_8001AD20(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out);
/* out = in turned by m's rotation (not its transpose: func_8001A81C). */
void func_8001AE14(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
s32 func_8001AF08(SVECTOR *v);
/* n vertices turned and moved by m (39C00's func_80049980). */
void func_8001AF84(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);
/* n vertices turned by m, not moved (30BD0's func_80040874). */
void func_8001B148(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);
/* A rectangle of a 15-bit colour (3803C's func_80047BE8, func_80047F30). */
void func_8001C214(u16 colour, s32 x, s32 y, s32 w, s32 h, u8 arg5);

#endif /* OBJ_A874_H */
