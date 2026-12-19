/* EB18: the machine around the game: the controllers (Psy-Q's LIBPAD:
   their buffers D_800A78F0, their motors D_800A6FF8, their buttons'
   bits D_800AAC50), the vertical blank's callback, and the memory cards
   (LIBCARD, the BIOS's events: D_8009AB08). */
#ifndef OBJ_EB18_H
#define OBJ_EB18_H

#include "common.h"
#include "game/player.h"

/* A controller's buffer, as LIBPAD's PadInitDirect fills it (two, one
   per port). */
typedef struct UnkStruct_800A78F0 {
    union {
        u32 unk0; /* the buttons in the top half, 0 when held (func_8001EF8C) */
        u8 unk1[4]; /* 0: 0, the controller answers; 1: its kind << 4 (4
                       digital, 7 analog: func_8001EF34) */
    } unk0;
    u8 unk4; /* the right stick's x, y (an analog controller's: func_8001E7B8) */
    u8 unk5;
    u8 unk6; /* the left stick's */
    u8 unk7;
    u8 unk8[0x1C];
} UnkStruct_800A78F0;
SIZE_CHECK(UnkStruct_800A78F0, 0x24);

/* A controller's motors (two, one per port). */
typedef struct UnkStruct_800A6FF8 {
    u8 unk0; /* its port as LIBPAD numbers them (0x00, 0x10) */
    u8 unk1; /* 1: the motors are set up (func_8001EC94) */
    u8 unk2[2]; /* what PadSetAct sends */
    u8 unk4[2]; /* the index in unk2 of each motor (0: the small, 1: the
                   large), 0xFF: none */
    u8 unk6[2];
    s32 unk8[2]; /* when each stops (D_8009FA2C), 0: not running */
    u8 unk10[6]; /* what PadSetActAlign sends */
    u8 unk16; /* the kind of the last motor found */
    u8 unk17; /* 0: the motors are off (func_8001EC04) */
} UnkStruct_800A6FF8;
SIZE_CHECK(UnkStruct_800A6FF8, 0x18);

/* For each port, the controller's bit of each of the game's 14 buttons
   (func_8001E588 sets them, func_8001E620 reads them). */
typedef struct UnkStruct_800AAC50 {
    u32 unk0[14];
} UnkStruct_800AAC50;
SIZE_CHECK(UnkStruct_800AAC50, 0x38);

/* In the .bss after LIBPAD's (its owner isn't known yet). */
extern UnkStruct_800A6FF8 D_800A6FF8[2];
extern UnkStruct_800A78F0 D_800A78F0[2];
extern UnkStruct_800AAC50 D_800AAC50[2];
/* Commons, in the .sbss after 4214's (their owners aren't known yet;
   every object reads them with lui/lw). */
extern volatile u8 D_8009FA3C; /* 1: func_8001EFF8 waits for the GPU (DrawSync), then
                         calls A874's func_8001BFE4 and func_8001BFA8 */
extern s32 D_8009FA60; /* counts with D_8009FA2C while D_8009FA00 is 4 or 0xD */

void *func_8001E318(void *dst, void *src, u32 count);
u8 *func_8001E44C(u8 *dst, u8 *src, s32 count);
void *func_8001E4C0(void *dst, s32 value, u32 count);
s32 func_8001E4E4(void);
s32 func_8001E540(void);
void func_8001E588(u32 port);
u32 func_8001E620(u32 port);
s32 func_8001E7B8(s32 *x, s32 *y, s32 port, s32 stick);
void func_8001E87C(void);
void func_8001E910(void);
void func_8001E930(UnkStruct_80047088 *player, s32 on);
void func_8001E96C(s32 port, s32 on);
void func_8001E9AC(s32 port, s32 on);
void func_8001EA20(UnkStruct_80047088 *player, s32 level);
void func_8001EA5C(s32 port, s32 level);
u8 func_8001EAEC(s32 port);
u8 func_8001EB2C(s32 port);
void func_8001EB6C(void);
void func_8001EBA8(s32 port);
void func_8001EC04(s32 port, s32 on);
void func_8001EC94(u32 port);
u32 func_8001EF34(s32 port);
u32 func_8001EF8C(u32 port);
void func_8001EFF8(void);
void func_8001F0B8(void);
s32 func_8001F0FC(void (*func)(void));
s32 func_8001F12C(void (*func)(void));
void func_8001F158(void);
void func_800200A8(void);
void func_800200F0(void);

#endif /* OBJ_EB18_H */
