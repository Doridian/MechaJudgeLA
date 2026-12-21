/* 361C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_361C_H
#define OBJ_361C_H

#include "common.h"
#include "A16C.h"

union UnkStruct_8009FA08; /* 5CCC4.h's */

/* (Given what 51FD8's func_80063428 returns: 14FA8's func_80024A24.) */
void func_80012E1C(union UnkStruct_8009FA08 *tables);
void func_80013550(UnkStruct_80019C38 *entry);
void func_800136C8(s32 steps);

#endif /* OBJ_361C_H */
