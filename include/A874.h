/* A874: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A874_H
#define OBJ_A874_H

#include "common.h"
#include "game/object.h"
#include "psyq/libgte.h"

s32 func_8001A074(s32 *vec);
/* (2B10C's func_8003CF6C: of a difference of two places, compared with a
   distance.) */
s32 func_8001A100(UnkStruct_80044610 *arg0);
/* v scaled to length 1.0 (0x10000). */
void func_8001A180(UnkStruct_80044610 *v);
/* (5F2F0's func_8006EEF8: of a difference of two places.) */
s32 func_8001A314(UnkStruct_80044610 *v);
/* An estimate of the distance from a to b (48F14's func_8005E2A0). */
s32 func_8001A4E8(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
void func_8001A578(s32 angle, s32 *vec);
/* out = in turned by m's rotation (its transpose), 0x10000 = 1.0. */
void func_8001A81C(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* The dot product of a and b, in 0x10000ths (48F14's func_8005CED4). */
s32 func_8001AB00(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
/* v times scale, in 0x10000ths. */
void func_8001AB78(s32 scale, UnkStruct_80044610 *v);
/* out = in turned by m's rotation (not its transpose: func_8001A81C). */
void func_8001AE14(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* n vertices turned and moved by m (39C00's func_80049980). */
void func_8001AF84(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);
void func_8001BFA8(void);
void func_8001BFE4(void);
/* A rectangle of a 15-bit colour (3803C's func_80047BE8, func_80047F30). */
void func_8001C214(u16 colour, s32 x, s32 y, s32 w, s32 h, u8 arg5);

/* n vertices turned by m, not moved (30BD0's func_80040874). */
void func_8001B148(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);

/* How far a is from b on the ground (x and z): the larger difference and
   half the smaller (30BD0's func_800410BC). */
s32 func_8001A750(UnkStruct_80044610 *a, UnkStruct_80044610 *b);

#endif /* OBJ_A874_H */
