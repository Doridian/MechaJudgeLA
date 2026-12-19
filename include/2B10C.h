/* 2B10C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_2B10C_H
#define OBJ_2B10C_H

#include "common.h"
#include "game/object.h"

void func_8003C14C(UnkStruct_8003C14C *obj, UnkStruct_8003C2A4 *record);
u8 func_8003C2A4(UnkStruct_8003C2A4 *record);
void func_8003C404(UnkStruct_8003C2A4 *record);
s32 func_8003C7B8(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3);
s32 func_8003C980(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3);
void func_8003DB70(UnkStruct_8003C2A4 *record, s32 arg1, UnkStruct_8003C980 *arg2, s32 arg3,
                   s32 *arg4, s16 *arg5, u8 *arg6);

#endif /* OBJ_2B10C_H */
