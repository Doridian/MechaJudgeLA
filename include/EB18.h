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

/* A frame of a memory card, 0x80 bytes as LIBCARD's _card_read and
   _card_write move them: block 0's first 36 are the card's header ("MC"),
   its 15 directory entries, then 20 more (func_80020B64 writes them). */
typedef union UnkStruct_80020B28 {
    u8 unk0[0x80]; /* the last is the XOR of the others (func_800207CC) */
    struct {
        u8 unk0[4]; /* 0x51: a save's first block; 0xA0, 0xA1, 0xA3: free
                       (func_800207CC) */
        s32 unk4; /* a save's size: 0x2000 (func_80020F34) */
        u16 unk8; /* 0xFFFF (func_80020F34, func_80020B64) */
        char unkA[0x14]; /* a save's name (func_800207CC) */
        u8 unk1E[0x62];
    } unk1;
} UnkStruct_80020B28;
SIZE_CHECK(UnkStruct_80020B28, 0x80);

/* Two strings per directory entry (func_800207CC). */
typedef struct UnkStruct_800207CC {
    char unk0[0x40]; /* its name, "Empty", or "UNKNOWNA" ... */
    char unk40[0x40];
} UnkStruct_800207CC;
SIZE_CHECK(UnkStruct_800207CC, 0x80);

/* A memory card's state, 0x1BB8 bytes (func_80020610) the caller gives
   func_80020618; its events' handlers (func_80020120) move it on. */
typedef struct UnkStruct_8009AB08 {
    u32 unk0; /* its channel as LIBCARD numbers them: the port << 4 */
    s32 unk4[16]; /* per directory entry: 1 a save or unknown, 2 free; 0 not read */
    char *unk44[16]; /* unkC4[i].unk0 */
    char *unk84[16]; /* unkC4[i].unk40 */
    UnkStruct_800207CC unkC4[16];
    s32 unk8C4; /* how many func_80020530 has over func_8002059C */
    s32 unk8C8; /* how many func_80020120 has over func_8002036C */
    void (*unk8CC)(void); /* the VSync callback before func_80020024 */
    u8 unk8D0[4];
    /* its events (OpenEvent): SwCARD's EvSpIOE, EvSpERROR, EvSpTIMOUT,
       EvSpNEW, then HwCARD's */
    s32 unk8D4[8];
    volatile u32 unk8F4; /* what is under way: 1 _card_load, 2 reading, 3 and 6
                   writing; 0 none */
    volatile s32 unk8F8; /* what is asked: 2 read, 3 write, 5 format, 6 ... */
    volatile s32 unk8FC; /* the channel _card_info and the others are given */
    volatile s32 unk900; /* the outcome: -2 ... -5, or the channel once done */
    volatile s32 unk904;
    volatile s32 unk908;
    volatile s32 unk90C; /* 1: unk914's first two words are a frame's number and a sum */
    u8 *unk910; /* where the next frame goes or comes from */
    volatile s32 unk914[0x20]; /* the frame read or written */
    volatile s32 unk994; /* how many frames so far */
    volatile s32 unk998; /* the frame's number */
    volatile s32 unk99C; /* how many are left */
    volatile s32 unk9A0; /* tries left */
    volatile s32 unk9A4; /* 1: failed */
    volatile s32 unk9A8;
    volatile s32 unk9AC;
    volatile UnkStruct_80020B28 unk9B0[36]; /* the card's block 0, as far as it is read */
    volatile u32 unk1BB0; /* vertical blanks since the last event (func_80020024) */
    volatile s32 unk1BB4;
} UnkStruct_8009AB08;
SIZE_CHECK(UnkStruct_8009AB08, 0x1BB8);

/* The card func_80020618 was given (func_80020600 forgets it).  It is in
   the .data (4214's piece), where -G8 can't have put a 4-byte global of
   this file: so it isn't EB18's own. */
extern UnkStruct_8009AB08 *D_8009AB08;

/* A run of ASCII whose Shift-JIS characters are in the same order: the
   first's Shift-JIS, and its ASCII (func_800210D0). */
typedef struct UnkStruct_8009AB0C {
    u16 unk0;
    u16 unk2;
} UnkStruct_8009AB0C;
SIZE_CHECK(UnkStruct_8009AB0C, 4);

extern UnkStruct_8009AB0C D_8009AB0C[3];
extern u16 D_8009AB18[33];

/* In the .bss after LIBPAD's (its owner isn't known yet). */
extern UnkStruct_800A6FF8 D_800A6FF8[2];
extern UnkStruct_800A78F0 D_800A78F0[2];
extern UnkStruct_800AAC50 D_800AAC50[2];
/* Commons, in the .sbss after 4214's (their owners aren't known yet;
   every object reads them with lui/lw). */
extern volatile u8 D_8009FA3C; /* 1: func_8001EFF8 waits for the GPU (DrawSync), then
                         calls A874's func_8001BFE4 and func_8001BFA8 */
extern volatile s32 D_8009FA60; /* counts with D_8009FA2C while D_8009FA00 is 4 or 0xD */
#ifdef TARGET_PC
#define D_8009FA60 PORT_CLOCK(D_8009FA60, 1)
#endif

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
s32 func_8001F180(void);
void func_8001F1B8(s32 frame, s32 count, u8 *buf, s32 summed);
void func_8001F24C(s32 frame, s32 count, u8 *buf, s32 summed);
void func_8001F2E0(u32 frame, s32 count, u8 *buf, s32 summed);
s32 func_8001F37C(void);
s32 func_8001F394(void);
s32 func_8001F784(void);
s32 func_8001F818(void);
s32 func_8001F968(void);
s32 func_8001FAB8(void);
s32 func_8001FD28(void);
s32 func_8001FE40(void);
s32 func_8001FF44(void);
void func_80020024(void);
void func_800200A8(void);
void func_800200F0(void);
void func_80020120(void);
void func_8002036C(void);
void func_80020530(void);
void func_8002059C(void);
void func_80020600(void);
s32 func_80020610(void);
UnkStruct_8009AB08 *func_80020618(u32 port, UnkStruct_8009AB08 *buf);
void func_800206D0(void);
void func_8002078C(void);
s32 func_800207B4(s32 arg0);
void func_800207CC(void);
void func_80020B28(UnkStruct_80020B28 *frames);
u32 func_80020A9C(s32 arg0);
s32 func_80020B64(void);
u32 func_80020C90(char *name);
u32 func_80020D3C(char *name, u8 *buf, u32 size);
s32 func_80020DF8(u32 entry);
u32 func_80020E68(u32 size);
void func_80020F34(char *name, s32 entry);
s32 func_80020FDC(char *name, u8 *buf, u32 size, s32 arg3);
u16 func_800210D0(u8 c);

#endif /* OBJ_EB18_H */
