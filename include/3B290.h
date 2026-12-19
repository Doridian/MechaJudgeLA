/* 3B290: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_3B290_H
#define OBJ_3B290_H

#include "common.h"
#include "game/object.h"

struct UnkStruct_8004B244;
struct UnkStruct_8004B310;

/* A piece of D_8009F798's pool (200 of them, func_8004AB4C), in its
   kind's list (UnkStruct_8004C324's unk84): the part known. */
typedef struct UnkStruct_8004AAD4 {
    u8 unk0[0x28];
    u8 unk28; /* flags: 0x80, unk4C is an object's UnkStruct_8003C980 */
    u8 unk29[0x1B];
    s16 unk44;
    s16 unk46;
    struct UnkStruct_8004AAD4 *unk48; /* the next */
    union {
        UnkStruct_8003C980 *ptr;
        UnkStruct_80044610 words;
    } unk4C;
} UnkStruct_8004AAD4;
SIZE_CHECK(UnkStruct_8004AAD4, 0x58);

/* This kind (func_8004C324 its handler): the part known. */
typedef struct UnkStruct_8004C324 {
    UnkStruct_8003C14C unk0;
    u8 unk64; /* from its record (3D084's func_8004C920) */
    u8 unk65;
    u16 unk66;
    u16 unk68;
    u16 unk6A;
    u16 unk6C;
    u8 unk6E[2];
    s16 unk70[3]; /* a direction: its record's angles' matrix's last row */
    u16 unk76;
    u16 unk78;
    u8 unk7A;
    u8 unk7B; /* flags: 8 */
    u8 unk7C;
    s8 unk7D; /* at most 0x32 */
    u8 unk7E[6];
    UnkStruct_8004AAD4 *unk84; /* its pieces */
} UnkStruct_8004C324;
SIZE_CHECK(UnkStruct_8004C324, 0x88); /* (the part known) */

UnkStruct_8004AAD4 *func_8004AA90(void);
void func_8004AAC0(UnkStruct_8004C324 *obj, UnkStruct_8004AAD4 *piece);
UnkStruct_8004AAD4 *func_8004AAD4(UnkStruct_8004C324 *obj, UnkStruct_8004AAD4 *prev, UnkStruct_8004AAD4 *piece);
void func_8004AB4C(void);
void func_8004ABBC(void);
void func_8004AFC0(UnkStruct_8004C324 *obj, s32 arg1);
void func_8004B180(UnkStruct_8004C324 *obj);
/* (2B10C's func_8003AA94: a push, 0 or not, and its vector.) */
s32 func_8004B244(struct UnkStruct_8004B310 *arg0, struct UnkStruct_8004B244 *arg1, UnkStruct_80044610 *out);
void func_8004B310(struct UnkStruct_8004B310 *arg0, UnkStruct_80044610 *arg1, UnkStruct_80044610 *arg2, u8 arg3,
                   u16 *arg4, s16 *arg5, s32 *arg6, UnkStruct_80044610 *arg7);
void func_8004BEE8(UnkStruct_8004C324 *obj, s32 arg1);
void func_8004C0C0(UnkStruct_8004C324 *obj);
void func_8004C228(UnkStruct_8004C324 *obj, s32 arg1);
void func_8004C2B8(UnkStruct_8004C324 *obj);
/* Its handler (3D084's func_8004C920). */
s32 func_8004C324(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8004C5C8(UnkStruct_8004C324 *list, UnkStruct_80044610 *pos);

#endif /* OBJ_3B290_H */
