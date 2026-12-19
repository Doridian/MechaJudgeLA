/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"

/* A block of `size` bytes from the game's allocator (its second argument
   a kind of block: 1 for objects, 2 for records), NULL if there is none;
   func_800181D4 gives it back. */
void *func_80017EBC(s32 size, s32 arg1);
void func_800181D4(void *block);
s32 func_80019668(void);

/* In the .sbss after 4214's (its owner not known yet). */
extern volatile s32 D_8009FA2C; /* a count of frames, read twice in a row (356F8's func_800462D0) */
extern struct UnkStruct_80047088 *D_8009FA58[2]; /* one per player (356F8's func_80047554) */

#endif /* OBJ_4214_H */
