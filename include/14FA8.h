/* 14FA8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_14FA8_H
#define OBJ_14FA8_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"

extern s32 D_8009F284; /* what func_800197A8 is given as a mission starts */

void func_800247A8(void);
void func_80024904(char *name);
void func_800249BC(char *name);
void func_80024A24(char *name);
void func_80024D14(char *name);
u8 func_80024E3C(char *name);
void func_80024EC8(void);
void func_80025348(void);
s32 func_80025370(void);
void func_8002549C(s32 z);
void func_80025690(void);
s32 func_800259D8(void);
void func_80025B7C(char *name);
/* The player goes (48F14's func_80058D78): once each, a sound. */
void func_80025CFC(UnkStruct_80047088 *actor);
/* (2B10C's func_8003E984: a flash at `pos`.) */
void func_80025D6C(UnkStruct_80044610 *pos);
void func_80025E18(s32 id, s32 volume, s32 player);
void func_80025F58(void);
void func_800260B8(UnkStruct_80047088 *actor, s32 player, s32 arg2, s32 w, s32 accept);
void func_800267C8(UnkStruct_80047088 *actor, s32 player, s32 stopped, s32 arg3);
void func_80026D1C(void);
void func_80026D5C(void);
void func_80026D9C(s32 elapsed);
void func_80026DDC(UnkStruct_80047088 *actor, s32 player, s32 stopped, s32 arg3);
void func_80026E1C(s32 player, UnkStruct_80047088 *actor);
void func_80026E5C(s32 player, UnkStruct_80047088 *actor);
void func_80026E9C(s32 r, s32 g, s32 b, s32 w);
void func_80026F68(s32 player, u8 wide);
void func_8002703C(void);
void func_800271A4(void);
void func_80027510(void);
void func_80027D70(void);
void func_80027D9C(void);
void func_80027E68(void);
void func_80027EBC(void);
void func_80027EE4(void);
void func_80027F80(UnkStruct_800471C4 *own, u8 *layout, s32 x, s32 colour);
void func_80028164(void);
void func_80028618(char *name);
s32 func_800287F4(char *name, u8 other);

#endif /* OBJ_14FA8_H */
