/* 14FA8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_14FA8_H
#define OBJ_14FA8_H

#include "common.h"
#include "119FC.h"
#include "game/object.h"

/* What func_80029650 is given: its unk0's unkC is a count it takes one
   from. */
struct UnkStruct_80029650;
/* The player goes (48F14's func_80058D78): once each, a sound. */
void func_80025CFC(struct UnkStruct_80047088 *obj);
void func_80025D6C(UnkStruct_80044610 *pos);
void func_80029650(struct UnkStruct_80029650 *arg0);
void func_80029720(void);
s32 func_80029748(s32 *arg0);
/* (5A31C's func_80069D68: a sound by number.) */
void func_800298EC(s32 id);
void func_80029974(s32 id);
s32 func_80029A60(s32 id, struct UnkStruct_8002AD58 *actor, u8 now);
u8 func_80029BC0(void);
void func_8002A16C(u8 arg0);
void func_8002A23C(UnkStruct_800A0968 *stream);
void func_8002A26C(void);

#endif /* OBJ_14FA8_H */
