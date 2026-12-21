/* 67EB8: the front end's menus, the memory card and the strings' drawing;
   what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_67EB8_H
#define OBJ_67EB8_H

#include "common.h"

extern char *D_8009F3D0; /* the movies' directory, "Movies\" */
extern char *D_8009F3D8; /* 14FA8's func_80025370's directories: "CW\\" */
extern char *D_8009F3E0; /* and "PA\\" */
extern u8 D_8009F3E5; /* not 0: 14FA8's func_80025370 loads nothing */
extern char *D_8009F3EC; /* the next mission's name, without its ".mis", or NULL */
extern s8 D_8009F3F0; /* 14FA8's func_80025370's entry of D_8009B42C */

#if VERSION_EU
void func_80078C3C_eu(s32 language);
#else
void func_800780C0(s32 language);
#endif
void func_8007BFCC(s32 player, s32 arg1);
void func_8007F8BC(void);
s32 func_8007F8CC(void);
void func_8007F8E0(void);
s32 func_8007F9CC(void);
void func_8007FA48(void);
void func_8007FA88(void);
void func_8007FACC(void);
void func_80080B08(void);
char *func_80083130(char **credits);
void func_80083280(u8 x, u8 y, u8 w, u8 h);

#endif /* OBJ_67EB8_H */
