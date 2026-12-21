/* 48ED4: func_800586D4, an object of its own between 41EA0 and 48F14. */
#ifndef OBJ_48ED4_H
#define OBJ_48ED4_H

#include "common.h"
#include "game/player.h"

/* What the ground does to the player's health in dt frames (flags into
   *flags: 1, 48F14's func_800588D4 plays it). */
s32 func_800586D4(UnkStruct_80047088 *obj, s32 dt, s32 arg2, s32 *flags);

#endif /* OBJ_48ED4_H */
