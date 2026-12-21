/* 670C4: main, and the screen of registers a crash shows; what other
   objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_670C4_H
#define OBJ_670C4_H

#include "common.h"

/* What func_800768C4, the exceptions' handler, saves for func_800773D8:
   $at, $v0, then coprocessor 0's Cause, its exception code, EPC,
   BadVaddr, SR and PRId; and the registers, $zero to $ra. */
extern s32 D_800A6E38[8];
extern s32 D_800A6E58[32];

/* The mission's file: its name, then ".mis" (main). */
extern char D_8009B300[20];


void func_800768C4(void);
#if VERSION_EU
struct UnkStruct_80023930;
struct UnkStruct_80023930 *func_80077110_eu(char *name, u32 tag);
#endif
s32 main(void);
u8 func_80076EB0(void);
void func_80076FE0(void);
void func_80077050(void);
void func_80077088(void);
void func_800770A8(s32 x, s32 y, s32 digit);
void func_80077278(s32 x, s32 y, s32 value);
void func_800772E0(void);
void func_80077340(void);
void func_800773D8(void);
void func_8007757C(s32 a, s32 b, s32 c, s32 d);

#endif /* OBJ_670C4_H */
