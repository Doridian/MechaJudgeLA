/* CA7C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_CA7C_H
#define OBJ_CA7C_H

#include "common.h"

/* A block of `size` bytes from Psy-Q's malloc3 (with a word before it for
   its size), NULL if there is none; func_8001E2C0 gives it back. */
/* (48F14's func_80059BA0: loads the file `name` into a block of its own,
   *buf, NULL if none; above 0 if it did) */
s32 func_8001E110(char *name, s32 arg1, void **buf, s32 *size, s32 arg4);
void *func_8001E240(s32 size, s32 arg1);
void func_8001E2C0(void *block);

extern s32 D_8009F238; /* (48F14's func_80059BA0 passes it to func_8001E110) */

#endif /* OBJ_CA7C_H */
