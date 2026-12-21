/* A874: the game's vector and matrix helpers (docs/DECOMPILING.md,
   "Headers"); vectors are UnkStruct_80044610s, 0x10000 = 1.0. */
#ifndef OBJ_A874_H
#define OBJ_A874_H

#include "common.h"
#include "game/object.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "4214.h"

/* An image for LoadImage, and what func_8001B4A8 gives to 14FA8's
   func_80029650 once it is loaded. */
typedef struct UnkStruct_800A0520 {
    u32 *unk0;
    struct UnkStruct_80029650 *unk4;
    RECT unk8;
} UnkStruct_800A0520;
SIZE_CHECK(UnkStruct_800A0520, 0x10);

/* What func_8001BBEC queues for func_8001B4A8, which runs 74FE0's
   func_800861E4 with it and then gives unk4 to 14FA8's func_80029650. */
typedef struct UnkStruct_800A0660 {
    s32 unk0;
    struct UnkStruct_80029650 *unk4;
    u8 unk8;
    s32 unkC;
    s32 unk10;
} UnkStruct_800A0660;
SIZE_CHECK(UnkStruct_800A0660, 0x14);

/* A colour as func_8001BCA4 makes it (three words, 0x10000 = 1), read by
   func_8001BD70 by its whole parts. */
typedef struct UnkStruct_8001BD70 {
    u16 unk0;
    s16 unk2;
    u16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
} UnkStruct_8001BD70;
SIZE_CHECK(UnkStruct_8001BD70, 0xC);

extern UnkStruct_800A0520 D_800A0520[20]; /* (D_8009F218, D_8009F21C, D_8009F220) */
extern UnkStruct_800A0660 D_800A0660[4];
/* A DR_AREA and a DR_OFFSET (func_8001B4A8): libpad's .bss as the objects
   are cut. */
extern UnkStruct_8009FA90 D_800A63E0[2];
/* The two frames' display and drawing environments (func_8001BE68). */
extern DISPENV D_800A06B0[2];
extern DRAWENV D_800A06E0[2];

/* The length of (vec[0], vec[1]), roughly, without a square root. */
s32 func_8001A074(s32 *vec);
/* (2B10C's func_8003CF6C: of a difference of two places, compared with a
   distance.) */
s32 func_8001A100(UnkStruct_80044610 *arg0);
/* The distance from a to b across x and z, roughly. */
s32 func_8001A13C(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
/* v scaled to length 1.0 (0x10000). */
void func_8001A180(UnkStruct_80044610 *v);
/* (5F2F0's func_8006EEF8: of a difference of two places.) */
s32 func_8001A314(UnkStruct_80044610 *v);
/* The distance from a to b, roughly: the largest difference plus a quarter
   of the other two (48F14's func_8005E2A0). */
s32 func_8001A4E8(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
void func_8001A578(s32 angle, s32 *vec);
s32 func_8001A644(VECTOR *v);
/* b moved a quarter of the way to a. */
void func_8001A6F8(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
/* How far a is from b on the ground (x and z): the larger difference and
   half the smaller (30BD0's func_800410BC). */
s32 func_8001A750(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
s32 func_8001A7AC(s32 *vec);
/* out = in turned by m's rotation (its transpose), 0x10000 = 1.0. */
void func_8001A81C(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* The same, then moved by m's unk24. */
void func_8001A970(UnkStruct_8009AA38 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
/* a . b, in 0x10000ths (48F14's func_8005CED4) */
s32 func_8001AB00(UnkStruct_80044610 *a, UnkStruct_80044610 *b);
/* v times scale, in 0x10000ths. */
void func_8001AB78(s32 scale, UnkStruct_80044610 *v);
void func_8001ABE0(s32 scale, s32 *v);
/* out = a + b * scale */
void func_8001AC28(UnkStruct_80044610 *a, UnkStruct_80044610 *b, s32 scale, UnkStruct_80044610 *out);
void func_8001ACA4(UnkStruct_80044610 *a, UnkStruct_80044610 *b, s32 scale, UnkStruct_80044610 *out);
/* out = b x a */
void func_8001AD20(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out);
/* out = in turned by m's rotation (not its transpose: func_8001A81C). */
void func_8001AE14(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out);
s32 func_8001AF08(SVECTOR *v);
/* n vertices turned and moved by m (39C00's func_80049980). */
void func_8001AF84(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);
/* n vertices turned by m, not moved (30BD0's func_80040874). */
void func_8001B148(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n);
void func_8001B2C8(s32 n, s32 otlen);
void func_8001B448(void);
void func_8001B4A8(s32 arg0);
/* A view's end; eu and de are given which, and don't use it. */
#if VERSION_US
void func_8001BBAC(void);
#define END_VIEW(view) func_8001BBAC()
#else
void func_8001BBAC(s32 view);
#define END_VIEW(view) func_8001BBAC(view)
#endif
void func_8001BBEC(struct UnkStruct_80029650 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
s32 func_8001BC44(u8 r, u8 g, u8 b);
void func_8001BC64(u32 colour, s32 scale, UnkStruct_80044610 *out);
void func_8001BCA4(u32 colour, UnkStruct_80044610 *out);
void func_8001BCD0(u32 colour, s32 scale, UnkStruct_80044610 *out);
void func_8001BD2C(u32 colour, UnkStruct_80044610 *out);
s32 func_8001BD70(UnkStruct_8001BD70 *c);
s32 func_8001BDE4(u16 colour);
void func_8001BE40(void);
void func_8001BE48(void);
void func_8001BE50(void);
void func_8001BE58(void);
void func_8001BE60(void);
s32 func_8001BE68(void);
void func_8001BF78(void);
void func_8001BFA8(void);
void func_8001BFD8(u8 arg0);
s32 func_8001BFE4(void);
u8 func_8001C034(void);
void func_8001C040(u32 colour);
void func_8001C088(s32 index, u8 isbg);
void func_8001C148(u8 r, u8 g, u8 b, UnkStruct_8001C214 *rect, u8 arg4);
/* A rectangle of a 15-bit colour (3803C's func_80047BE8, func_80047F30). */
void func_8001C214(u32 colour, s32 x, s32 y, s32 w, s32 h, u8 arg5);

extern s32 D_8009F9D4; /* 0x100, or 0 when func_8001C034 is not 0 (14FA8's func_800259D8 draws at it) */

#endif /* OBJ_A874_H */
