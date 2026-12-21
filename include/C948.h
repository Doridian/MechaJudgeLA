/* C948: a rectangle of one colour drawn on the screen
   (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_C948_H
#define OBJ_C948_H

#include "common.h"
#include "4214.h"

void func_8001C148(u8 r, u8 g, u8 b, UnkStruct_8001C214 *rect, u8 arg4);
/* A rectangle of a 15-bit colour (3803C's func_80047BE8, func_80047F30). */
void func_8001C214(u32 colour, s32 x, s32 y, s32 w, s32 h, u8 arg5);

#endif /* OBJ_C948_H */
