/* 3B290: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_3B290_H
#define OBJ_3B290_H

#include "common.h"
#include "psyq/libgte.h"
#include "game/object.h"
#include "2B10C.h"

/* A piece of D_8009F798's pool (200 of them, func_8004AB4C), in its
   kind's list (UnkStruct_8004C324's unk84): a face of the model, on its
   own (func_8004B5F8). */
typedef struct UnkStruct_8004AAD4 {
    SVECTOR unk0[4]; /* its corners, from its middle */
    SVECTOR unk20; /* its normal */
    u8 unk28; /* how many corners, 3 or 4; flags: 0x80, unk4C is an object's UnkStruct_8003C980 */
    u8 unk29; /* the face's kind (4214's func_800172A8) */
    u16 unk2A; /* where its colours are, from the kind's unk80 */
    s16 unk2C; /* how it is turned, two angles ... */
    s16 unk2E;
    s16 unk30; /* and how fast each goes */
    s16 unk32;
    UnkStruct_80044610 unk34; /* how fast it moves */
    s32 unk40; /* how fast that falls */
    s16 unk44; /* how long it has left, -1: gone (func_8004C0C0) */
    s16 unk46; /* its radius, 16ths */
    struct UnkStruct_8004AAD4 *unk48; /* the next */
    union { /* where it is */
        UnkStruct_8003C980 *ptr;
        UnkStruct_80044610 words;
    } unk4C;
} UnkStruct_8004AAD4;
SIZE_CHECK(UnkStruct_8004AAD4, 0x58);

/* How an object that goes whole moves (func_8004ABE4, func_8004AFC0). */
typedef struct UnkStruct_8004ABE4 {
    s32 unk0; /* how fast it falls */
    s16 unk4; /* how it is turned, two angles ... */
    s16 unk6;
    s16 unk8; /* and how fast each goes */
    s16 unkA;
    UnkStruct_80044610 unkC; /* how fast it moves */
    s16 unk18; /* how long it has left, -1: gone (func_8004B180) */
} UnkStruct_8004ABE4;
SIZE_CHECK(UnkStruct_8004ABE4, 0x1C);

/* This kind (func_8004C324 its handler): an actor's model that flies
   apart, or goes whole. */
typedef struct UnkStruct_8004C324 {
    UnkStruct_8003C14C unk0;
    u8 unk64; /* from its record (3D084's func_8004C920): what is made where a piece ends */
    u8 unk65; /* what is made with each of its first pieces */
    s16 unk66; /* how fast the pieces fly from its middle, at least and at most */
    s16 unk68;
    s16 unk6A; /* how fast along unk70, at least and at most */
    s16 unk6C;
    u8 unk6E[2];
    s16 unk70[3]; /* a direction: its record's angles' matrix's last row */
    s16 unk76; /* how fast they turn, at least and at most */
    s16 unk78;
    s8 unk7A; /* how many have unk65, -1 for all */
    u8 unk7B; /* flags: 4, never up or down; 8, it goes whole; 0x10, only what it is made from changes */
    s8 unk7C; /* how fast they fall, in hundredths */
    s8 unk7D; /* how many pieces, at most 0x32 */
    u8 unk7E[2];
    union {
        UnkStruct_8004ABE4 *unk0; /* with unk7B & 8 */
        u8 *unk1; /* else its model's unk28: the faces' colours, by the byte (UnkStruct_800172A8) */
    } unk80;
    UnkStruct_8004AAD4 *unk84; /* its pieces */
} UnkStruct_8004C324;
SIZE_CHECK(UnkStruct_8004C324, 0x88);

UnkStruct_8004AAD4 *func_8004AA90(void);
void func_8004AAC0(UnkStruct_8004C324 *obj, UnkStruct_8004AAD4 *piece);
UnkStruct_8004AAD4 *func_8004AAD4(UnkStruct_8004C324 *obj, UnkStruct_8004AAD4 *prev, UnkStruct_8004AAD4 *piece);
void func_8004AB4C(void);
void func_8004ABBC(void);
void func_8004AFC0(UnkStruct_8004C324 *obj, s32 arg1);
void func_8004B180(UnkStruct_8004C324 *obj);
/* (2B10C's func_8003AA94: a push, 0 or not, and its vector.) */
s32 func_8004B244(UnkStruct_8004C324 *arg0, UnkStruct_8003D680 *arg1, UnkStruct_80044610 *out);
void func_8004B310(UnkStruct_8004C324 *arg0, UnkStruct_80044610 *arg1, UnkStruct_80044610 *arg2, u8 arg3,
                   u16 *arg4, s16 *arg5, s32 *arg6, UnkStruct_80044610 *arg7);
void func_8004BEE8(UnkStruct_8004C324 *obj, s32 arg1);
void func_8004C0C0(UnkStruct_8004C324 *obj);
void func_8004C228(UnkStruct_8004C324 *obj, s32 arg1);
void func_8004C2B8(UnkStruct_8004C324 *obj);
/* Its handler (3D084's func_8004C920). */
intptr_t func_8004C324(s32 msg, UnkStruct_8004C324 *obj, uintptr_t arg2, s32 arg3);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8004C5C8(UnkStruct_8004C324 *list, UnkStruct_80044610 *pos);

#endif /* OBJ_3B290_H */
