/* EB18: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_EB18_H
#define OBJ_EB18_H

#include "common.h"

/* Copies `size` bytes from `src` to `dst`, a word at a time when all three
   are multiples of 4 (func_8001E44C backwards: overlapping upwards). */
void func_8001E318(void *dst, void *src, s32 size);
void func_8001E44C(void *dst, void *src, s32 size);

#endif /* OBJ_EB18_H */
