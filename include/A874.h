/* A874: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A874_H
#define OBJ_A874_H

#include "common.h"

s32 func_8001A074(s32 *vec);
void func_8001A578(s32 angle, s32 *vec);
/* A rectangle of a 15-bit colour (3803C's func_80047BE8, func_80047F30). */
void func_8001C214(u16 colour, s32 x, s32 y, s32 w, s32 h, u8 arg5);

#endif /* OBJ_A874_H */
