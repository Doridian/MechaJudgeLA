/* 356F8: the game's sound effects as the game plays them: a table of
   sound banks (D_800A7938), 24 voices (D_800AACC8) in three lists, 30
   positioned sounds (D_800A1160) whose volume and side come from where
   they are against the listeners (D_800A1920, one per player), and one
   looping sound per player (D_800A1810).  119FC drives the hardware. */
#ifndef OBJ_356F8_H
#define OBJ_356F8_H

#include "common.h"

struct UnkStruct_800A1160;

/* An entry of a bank's unk0 (119FC's func_80024358 reads it). */
typedef struct UnkStruct_80024358 {
    u8 unk0;
    s8 unk1; /* -1: nothing to play */
    u8 unk2[2];
} UnkStruct_80024358;
SIZE_CHECK(UnkStruct_80024358, 0x4);

/* A voice: one sound playing (func_80046B04 starts it, func_80046698
   stops it), 0x2C bytes; D_800AACC8 has 24. */
typedef struct UnkStruct_800AACC8 {
    s32 unk0; /* its bank (an index of D_800A7938), 0xFF for none */
    s8 unk4; /* the volume played (unk5, halved while D_8009F738) */
    s8 unk5; /* the volume asked for, -1 at the start */
    s8 unk6;
    s8 unk7;
    s32 unk8; /* the lists' order: the higher, the later */
    s8 unkC; /* the list it is in: 0 D_8009F74C, 2 D_8009F754, else D_8009F744 */
    s8 unkD; /* its index in D_800AACC8 */
    u8 unkE[2];
    s32 unk10; /* a serial (D_8009F33C), never 0 while it plays; 0 when free */
    UnkStruct_80024358 *unk14; /* the entry of its bank's unk0 it plays */
    struct UnkStruct_800A1160 *unk18; /* the positioned sound playing it */
    struct UnkStruct_800AACC8 *unk1C; /* the next in its list (or free) */
    struct UnkStruct_800AACC8 *unk20; /* the previous in its list */
    struct UnkStruct_800AACC8 *unk24; /* the next of its bank */
    struct UnkStruct_800AACC8 *unk28; /* the previous of its bank */
} UnkStruct_800AACC8;
SIZE_CHECK(UnkStruct_800AACC8, 0x2C);

/* A sound bank, 0x1C bytes; D_800A7938 has 0x6E (func_80045504 clears
   one, func_80047344 fills one). */
typedef struct UnkStruct_800A7938 {
    UnkStruct_80024358 unk0[4]; /* played in turn (func_8004772C) */
    u8 unk10; /* how many of unk0 there are: 0, the bank is empty */
    u8 unk11; /* the one played last */
    u8 unk12; /* how many voices play it (the list unk18) */
    u8 unk13; /* 1 to 10: a priority (func_80046B04's arg1) */
    u8 unk14; /* the most voices it may have, 4 at most; 0: not in use */
    u8 unk15;
    u8 unk16; /* the key func_800472E8 looks for, 0xFF for none */
    u8 unk17;
    UnkStruct_800AACC8 *unk18; /* its voices, in unk8's order */
} UnkStruct_800A7938;
SIZE_CHECK(UnkStruct_800A7938, 0x1C);

/* What func_800458E8 works out for a sound at a place: its volume and
   side (func_800460D4), 0x14 bytes. */
typedef struct UnkStruct_800458E8 {
    s8 unk0; /* the volume, 0 to 0x7F */
    s8 unk1; /* the side: 0 to 0x7F, 0x40 the middle */
    s8 unk2; /* 1: unk1 is set (func_800460D4 does nothing) */
    u8 unk3;
    s32 unk4[2]; /* where the sound is from the first listener (x, z) */
    s32 unkC[2]; /* from the second */
} UnkStruct_800458E8;
SIZE_CHECK(UnkStruct_800458E8, 0x14);

/* A positioned sound, 0x34 bytes: D_800A1160 has 30, in the lists
   D_8009F724 (free) and D_8009F728/D_8009F72C (in unk4's order). */
typedef struct UnkStruct_800A1160 {
    s32 unk0; /* -1: free */
    s32 unk4; /* its order: the volume, plus its bank's unk13 * 16 */
    s16 unk8; /* its bank */
    s8 unkA; /* its index in D_800A1160 */
    u8 unkB;
    s32 unkC; /* where it is: x */
    s32 unk10; /* and z */
    UnkStruct_800458E8 unk14;
    UnkStruct_800AACC8 *unk28; /* the voice playing it, or NULL */
    struct UnkStruct_800A1160 *unk2C; /* the next */
    struct UnkStruct_800A1160 *unk30; /* the previous */
} UnkStruct_800A1160;
SIZE_CHECK(UnkStruct_800A1160, 0x34);

/* A listener (func_80045884), 0x10 bytes: D_800A1920 has one per player. */
typedef struct UnkStruct_800A1920 {
    s32 unk0[3]; /* where it is (x, y, z) */
    s32 unkC; /* its angle, 0 to 0xFFF */
} UnkStruct_800A1920;
SIZE_CHECK(UnkStruct_800A1920, 0x10);

/* A hold on a voice that may have stopped (func_8004749C): its serial. */
typedef struct UnkStruct_8004749C {
    UnkStruct_800AACC8 *unk0;
    s32 unk4; /* the voice's unk10 when it was taken */
} UnkStruct_8004749C;
SIZE_CHECK(UnkStruct_8004749C, 0x8);

/* What D_800A1800 points to (func_80044FF8): the part known. */
typedef struct UnkStruct_80044FF8 {
    u8 unk0[8];
    s32 unk8; /* checked against D_800A1800's unk8 (func_80045164) */
    u8 unkC[0x44];
    s32 unk50; /* x (func_800450A4) */
    u8 unk54[4];
    s32 unk58; /* z */
} UnkStruct_80044FF8;
SIZE_CHECK(UnkStruct_80044FF8, 0x5C); /* (the part known) */

/* D_800A1800. */
typedef struct UnkStruct_800A1800 {
    s32 unk0; /* -1: none */
    UnkStruct_80044FF8 *unk4;
    s32 unk8; /* unk4's unk8 when it was set */
} UnkStruct_800A1800;
SIZE_CHECK(UnkStruct_800A1800, 0xC);

/* A player's looping sound (func_800471C4), 0xC bytes: D_800A1810 has two. */
typedef struct UnkStruct_800A1810 {
    s32 unk0; /* 1: playing */
    s32 unk4; /* which, 0xFF for none */
    UnkStruct_800AACC8 *unk8; /* its voice, kept (func_80046AD8) */
} UnkStruct_800A1810;
SIZE_CHECK(UnkStruct_800A1810, 0xC);

/* D_800A10E0: three per player (func_80046CF0), 0x14 bytes. */
typedef struct UnkStruct_800A10E0 {
    s32 unk0; /* a countdown (func_800462D0), 0: free */
    s32 unk4; /* frames to wait before unk0 counts */
    s32 unk8; /* its bank */
    UnkStruct_8004749C unkC; /* its voice */
} UnkStruct_800A10E0;
SIZE_CHECK(UnkStruct_800A10E0, 0x14);

/* What func_800471C4 reads of an object's unkAC: which player (0 or 1). */
typedef struct UnkStruct_800471C4 {
    u8 unk0[0xC1];
    s8 unkC1; /* the player: 0 or 1 */
} UnkStruct_800471C4;
SIZE_CHECK(UnkStruct_800471C4, 0xC2); /* (the part known) */

/* An object a sound comes from (func_80047088): the part known. */
typedef struct UnkStruct_80047088 {
    u8 unk0[0xAC];
    UnkStruct_800471C4 *unkAC;
} UnkStruct_80047088;
SIZE_CHECK(UnkStruct_80047088, 0xB0); /* (the part known) */

/* What func_80047344 makes a bank from. */
typedef struct UnkStruct_80047344 {
    s16 unk0; /* set: the bank's index */
    u8 unk2[2];
    u8 unk4; /* the bank's unk13: 0 is 1, at most 10 */
    u8 unk5; /* the bank's unk14: at most 4 */
    u8 unk6; /* the bank's unk15 */
    u8 unk7; /* 1: the ids of unk8 are D_800A1830's, else D_800A1880's */
    u8 unk8[4]; /* ids: below 0x46, D_800A1830 or D_800A1880; else D_800A18D0 */
} UnkStruct_80047344;
SIZE_CHECK(UnkStruct_80047344, 0xC);

extern s32 D_8009F32C;
extern u32 D_8009F330;
extern s32 D_8009F334;
extern s32 D_8009F338;
extern s32 D_8009F33C;
extern u8 D_8009F340;
extern s32 D_8009F344;

/* In the .bss (only 356F8 uses them, but D_800A7938: 119FC too). */
extern UnkStruct_8004749C D_800A10C0[4];
extern UnkStruct_800A10E0 D_800A10E0[2][3];
extern UnkStruct_800A1160 D_800A1160[30];
extern UnkStruct_800A1160 *D_800A1780[30];
extern UnkStruct_800A1800 D_800A1800;
extern UnkStruct_800A1810 D_800A1810[2];
extern u8 D_800A1830[0x46]; /* ids below 0x46: their banks */
extern u8 D_800A1880[0x46];
extern u8 D_800A18D0[0x3C]; /* ids 0x46 to 0x81 */
extern UnkStruct_800A1920 D_800A1920[2];
extern UnkStruct_800A7938 D_800A7938[0x6E];
extern UnkStruct_800AACC8 D_800AACC8[24];

void func_80044EF8(void);
void func_80044F8C(void);
void func_80044FEC(void);
void func_80044FF8(s32 arg0, UnkStruct_80044FF8 *arg1);
u8 func_80045028(s32 arg0);
s8 func_80045050(void);
u8 func_800450A4(s32 arg0, UnkStruct_800458E8 *arg1);
UnkStruct_80044FF8 *func_80045164(s32 arg0);
void func_800451B4(s32 arg0);
s32 func_800451E0(void);
void func_800451EC(s32 arg0);
void func_800451F8(s32 arg0);
s32 func_8004522C(void);
void func_80045238(s32 arg0);
s32 func_80045288(void);
void func_80045294(s32 arg0);
s32 func_800452C8(void);
void func_800452D4(void);
void func_8004530C(UnkStruct_800AACC8 *voice);
void func_80045370(void);
void func_800453B8(void);
s32 func_80045494(s32 id, u8 *table, s32 count);
void func_80045504(s32 index);
void func_80045548(UnkStruct_800A1160 *arg0);
void func_800455DC(UnkStruct_800A1160 *arg0);
s32 func_80045678(s32 id, s32 arg1, s32 x, s32 z);
void func_8004572C(s32 arg0, s32 x, s32 z, s32 arg3, s32 index);
u8 func_80045768(s32 arg0, s32 index);
void func_800457B8(s32 arg0, s32 index);
void func_8004582C(void);
void func_80045884(s32 *pos, s32 arg1, s32 angle, s32 index);
s32 func_800458E8(s32 x, s32 z, UnkStruct_800458E8 *arg2, UnkStruct_80047088 *obj);
void func_800460D4(UnkStruct_800458E8 *arg0);
void func_800462D0(void);
UnkStruct_800AACC8 *func_8004665C(void);
void func_80046698(UnkStruct_800AACC8 *voice);
void func_80046804(UnkStruct_800AACC8 *voice);
void func_80046870(UnkStruct_800AACC8 *voice);
void func_800469A0(UnkStruct_800AACC8 *voice);
void func_80046A34(UnkStruct_800AACC8 *voice);
UnkStruct_800AACC8 *func_80046A58(s32 arg0, s32 arg1, s32 arg2, s32 id);
UnkStruct_800AACC8 *func_80046AD8(void);
UnkStruct_800AACC8 *func_80046B04(s32 arg0, s32 arg1, s32 arg2, s32 bank);
UnkStruct_800AACC8 *func_80046C84(s32 id, UnkStruct_80047088 *obj);
void func_80046CF0(UnkStruct_80047088 *obj, s32 id);
UnkStruct_800AACC8 *func_80046E88(s32 id, s32 x, s32 z, s32 arg3, UnkStruct_800AACC8 *voice, UnkStruct_80047088 *obj);
UnkStruct_800AACC8 *func_80046F9C(s32 x, s32 z, u32 bank, UnkStruct_80047088 *obj, s8 arg4);
void func_80047088(s32 arg0, UnkStruct_80047088 *obj);
void func_800471C4(s32 arg0, UnkStruct_80047088 *obj);
void func_80047284(s32 id, s32 x, s32 z);
s32 func_800472E8(s32 key);
s32 func_80047344(UnkStruct_80047344 *arg0, s32 key);
void func_8004749C(UnkStruct_8004749C *arg0, UnkStruct_800AACC8 *voice);
u8 func_800474C4(UnkStruct_8004749C *arg0);
u8 func_800474F0(UnkStruct_8004749C *arg0);
void func_80047554(UnkStruct_800AACC8 *voice);
void func_80047690(u8 arg0);
void func_800476D0(void);
u8 func_8004772C(UnkStruct_800A7938 *bank, UnkStruct_800AACC8 *voice, s32 arg2, s32 arg3, s32 arg4);
void func_800477D8(UnkStruct_800AACC8 *voice, s32 arg1, s32 arg2, s32 arg3);
void func_80047800(UnkStruct_800AACC8 *voice, s32 arg1, s32 arg2, s32 arg3);

#endif /* OBJ_356F8_H */
