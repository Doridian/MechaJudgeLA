/* 670C4: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_670C4_H
#define OBJ_670C4_H

#include "common.h"
#include "A16C.h"

/* A picture shown while a mission loads (14FA8's func_80025370). */
typedef struct UnkStruct_8009B42C {
    char *unk0; /* its file, after D_8009F3D8's or D_8009F3E0's */
    s8 unk4;    /* 1: D_8009F3E0's */
    u8 unk5;    /* func_800861E4's `dither` */
} UnkStruct_8009B42C;
SIZE_CHECK(UnkStruct_8009B42C, 8);

extern UnkStruct_8009B42C D_8009B42C[23];
extern char *D_8009F3D8;
extern char *D_8009F3E0;
extern u8 D_8009F3E5; /* not 0: no picture this time */
extern s8 D_8009F3F0; /* D_8009B42C's */

/* (14FA8's: D_8009F9C4's game.) */
void func_800780DC(void);
void func_8007852C(void);
void func_80078DD0(void);
/* The loaders of the "Cmic", "Ctdt", "Ctin" and "Cmdc" files. */
void func_80082358(UnkStruct_80019C38 *entry);
void func_800824CC(UnkStruct_80019C38 *entry);
void func_800825AC(UnkStruct_80019C38 *entry);
void func_8008263C(UnkStruct_80019C38 *entry);

#endif /* OBJ_670C4_H */
