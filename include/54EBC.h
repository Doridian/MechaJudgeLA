/* 54EBC: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_54EBC_H
#define OBJ_54EBC_H

#include "common.h"
#include "5491C.h"
#include "5CCC4.h"

/* A tile's 17 x 17 x 3 heights (-0x80: none) onto the screen (handwritten).
   `at` is its corner's place in the view, a row 0x200 further along x, a
   cell 0x200 further along z; bits 16 to 31 of `mask` have 4 x 4 bits, one
   for each block of 4 x 4 cells (its edges too). */
void func_800646BC(UnkStruct_8006429C *tile, UnkStruct_8009FA08 *out, UnkStruct_80064678 *at, u32 mask);

#endif /* OBJ_54EBC_H */
