/* A874: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A874_H
#define OBJ_A874_H

#include "common.h"
#include "4214.h"
#include "psyq/libgte.h"

/* v scaled to length 1.0 (0x10000). */
void func_8001A180(UnkStruct_80044610 *v);
/* out = in turned by m's rotation (its transpose), 0x10000 = 1.0. */
void func_8001A81C(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* out = in turned by m's rotation (not its transpose: func_8001A81C). */
void func_8001AE14(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* n vertices turned and moved by m (39C00's func_80049980). */
void func_8001AF84(UnkStruct_800188D0 *m, SVECTOR *in, SVECTOR *out, s32 n);

#endif /* OBJ_A874_H */
