/* 5F2F0: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_5F2F0_H
#define OBJ_5F2F0_H

#include "common.h"
#include "game/object.h"

void func_8006EAF0(UnkStruct_8003C2A4 *record);
/* (These with a place: 2FD70's func_8003F6E4, a player's.) */
void func_8006F844(UnkStruct_80044610 *pos);
/* Sets up 5F2F0's pool (2FD70's func_8003F79C). */
void func_8006EDC4(void);
/* Frees 5F2F0's pool (2FD70's func_8003F854). */
void func_8006EDF0(void);
void func_8006F170(s32 arg0);
void func_80070048(UnkStruct_8003C14C *list, s32 arg1);
void func_80070158(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos);
void func_800703A8(UnkStruct_8003C2A4 *record);
void func_8007364C(s32 arg0);
/* (48F14's func_8005D060: a place, then what func_8007377C joins) */
s32 func_80073500(UnkStruct_80044610 *pos, s32 arg1, s32 arg2, s32 arg3);
void func_80073700(UnkStruct_80044610 *pos);
void func_8007377C(s32 from, s32 to, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13);
void func_80073F88(UnkStruct_8003C2A4 *record);

#endif /* OBJ_5F2F0_H */
