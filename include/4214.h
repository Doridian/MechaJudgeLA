/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"

/* A block of `size` bytes from the game's allocator (its second argument
   a kind of block: 1 for objects, 2 for records), NULL if there is none;
   func_800181D4 gives it back. */
void *func_80017EBC(s32 size, s32 arg1);
void func_800181D4(void *block);

/* A pool of `count` blocks of `size` bytes (rounded up to 4), after this
   header in one block of func_80017EBC's (its second argument `arg2`):
   func_800195A4 takes a block from it (NULL if none is left),
   func_800195D0 gives one back, func_80019584 frees the pool. */
typedef struct UnkStruct_800194DC {
    s32 unk0;   /* the blocks' size */
    u8 *unk4;   /* the end of the pool */
    s32 unk8;   /* how many blocks */
    s32 unkC;   /* how many are free */
    void *unk10; /* the first free one (each free one's first word: the next) */
} UnkStruct_800194DC;
SIZE_CHECK(UnkStruct_800194DC, 0x14);

UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2);
void func_80019584(UnkStruct_800194DC *pool);
void *func_800195A4(UnkStruct_800194DC *pool);
void func_800195D0(UnkStruct_800194DC *pool, void *block);
s32 func_80019668(void);

#endif /* OBJ_4214_H */
