/* 48F14: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_48F14_H
#define OBJ_48F14_H

#include "common.h"
#include "39C00.h"

/* Makes a block of 39C00's (func_80049C38) from `record`, its unk15 the
   entry func_8005A654 finds for `arg0`, into *out (30BD0's
   func_80040734). */
s32 func_8005A6A4(s8 arg0, UnkStruct_80049C38 *record, UnkStruct_800498F0 **out);

#endif /* OBJ_48F14_H */
