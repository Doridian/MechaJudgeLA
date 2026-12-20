/* A7CC: what other objects use of it (docs/DECOMPILING.md, "Headers").
   Handwritten assembly. */
#ifndef OBJ_A7CC_H
#define OBJ_A7CC_H

#include "common.h"
#include "psyq/libgte.h"

/* (48F14's func_8005B5A0: of a difference of two places, compared with a
   distance squared >> 8.) */
s32 func_80019FCC(VECTOR *v);
/* Handwritten: vec[0]^2 + vec[1]^2, each product 0x10000 = 1.0 (A874's
   func_8001A7AC takes its square root). */
s32 func_8001A030(s32 *vec);

#endif /* OBJ_A7CC_H */
