/* 14FA8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_14FA8_H
#define OBJ_14FA8_H

#include "common.h"
#include "119FC.h"
#include "game/object.h"

/* What func_80029650 is given: its unk0's unkC is a count it takes one
   from. */
struct UnkStruct_80029650;
/* Loads what D_8009F3F0 says, unless D_8009F3E5 is set (670C4's main). */
void func_80025370(void);
void func_8002549C(s32 colour);
/* The player goes (48F14's func_80058D78): once each, a sound. */
void func_80025CFC(struct UnkStruct_80047088 *obj);
/* Plays a mission file's mission (670C4's main; the front end's own, "FE.mis",
   with frontEnd 1). */
void func_800287F4(char *name, u8 frontEnd);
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
u8 func_8002A58C(void);

#endif /* OBJ_14FA8_H */
