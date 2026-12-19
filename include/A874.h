/* A874: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A874_H
#define OBJ_A874_H

#include "common.h"
#include "game/object.h"
#include "psyq/libgte.h"

/* n vertices turned and moved by m (39C00's func_80049980). */
void func_8001AF84(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);
/* (2B10C's func_8003CF6C: of a difference of two places, compared with a
   distance.) */
s32 func_8001A100(UnkStruct_80044610 *arg0);

/* n vertices turned by m, not moved (30BD0's func_80040874). */
void func_8001B148(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);

#endif /* OBJ_A874_H */
