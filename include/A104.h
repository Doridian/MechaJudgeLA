/* A104: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A104_H
#define OBJ_A104_H

#include "common.h"

/* Handwritten: looks x up in 4214's func_80019828 table (D_8009F5B0) by
   its leading zeros (the GTE's LZCR); func_80016C88 scales a vector by
   it to bring it to 0x1000 long. */
s32 func_80019904(s32 x);

#endif /* OBJ_A104_H */
