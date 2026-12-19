/* CA7C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_CA7C_H
#define OBJ_CA7C_H

#include "common.h"

/* A block of `size` bytes from Psy-Q's malloc3 (with a word before it for
   its size), NULL if there is none; func_8001E2C0 gives it back. */
void *func_8001E240(s32 size, s32 arg1);
void func_8001E2C0(void *block);

#endif /* OBJ_CA7C_H */
