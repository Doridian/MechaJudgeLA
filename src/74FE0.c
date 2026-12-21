#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libc.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "psyq/libsnd.h"
#include "74FE0.h"
#include "356F8.h"
#include "3803C.h"
#include "4214.h"
#include "A16C.h"
#include "A874.h"
#include "CA7C.h"
#include "EB18.h"

/* A 5-bit component as an 8-bit one. */
#define FROM_5(x) (((x) << 3) | ((x) >> 2))

/* Big-endian numbers. */
#define SWAP16(x) (((x) >> 8) | (((x) & 0xFF) << 8))
#define SWAP32(x) (((x) >> 24) | (((x) >> 8) & 0xFF00) | (((x) & 0xFF00) << 8) | ((x) << 24))

/* The screen's lines, and the first shown on a PAL television. */
#if VERSION_US
#define VIDEO_MODE 0 /* MODE_NTSC */
#define SCREEN_H 240
#define SCREEN_TOP 0
#else
#define VIDEO_MODE 1 /* MODE_PAL */
#define SCREEN_H 256
#define SCREEN_TOP 22
#endif

#define TAG_MDEC       0x4D444543 /* "MDEC" */
#define TAG_MDC2       0x4D444332 /* "MDC2" */
#define TAG_VLC0       0x564C4330 /* "VLC0" */
#define TAG_AD         0x61640000 /* "ad" */
#define TAG_AD10       0x61643130 /* "ad10" */
#define TAG_AD11       0x61643131 /* "ad11" */
#define TAG_AD2        0x61643200 /* "ad2" */
#define TAG_AD20       0x61643230 /* "ad20" */
#define TAG_AD21       0x61643231 /* "ad21" */
#define TAG_AD10_UPPER 0x41643130 /* "Ad10" */
#define TAG_AD11_UPPER 0x41643131 /* "Ad11" */
#define TAG_AU00       0x61753030 /* "au00" */
#define TAG_AU01       0x61753031 /* "au01" */

UnkStruct_8009F4BC *D_8009F4BC;
s32 D_8009F4C0; /* DecDCTin's mode: 1 for 24 bits a pixel, 2 for 16 */
s32 D_8009F4C4; /* 1: 24 bits dithered to 15 as they are loaded */
s32 D_8009F4C8; /* halfwords to two pixels: 3 or 2 */
s32 D_8009F4CC;
u32 D_8009F4D0; /* the largest frame's codes */
u8 D_8009F4D4; /* 1: func_80085F1C has made its tables */
volatile UnkStruct_8009F4D8 *D_8009F4D8;
s32 D_8009F4DC; /* func_80087EA0's flags: 1 small, 2 a hole, 4 24-bit, 8 the MDEC's 15-bit, 0x10 dithered, 0x20 keep the screen */
u8 D_8009F4E0; /* 1: the movie was ended with 0x80000 (skip the rest) */
u8 *D_8009F4E4; /* the codes and pixels: func_80085C4C's */
UnkStruct_8009F4BC *D_8009F4E8;
UnkStruct_8009F970 *D_8009F4EC;
UnkStruct_8009F4D8 *D_8009F4F0;
u32 D_8009F4F4; /* the SPU's buffers */
u32 D_8009F4F8;
UnkStruct_8009F51C *D_8009F4FC;
UnkStruct_8009F520 *D_8009F500;
u8 D_8009F504; /* 1: func_80087EA0 has allocated them */

UnkStruct_8009F51C *D_8009F948; /* the coefficients' codes (func_80089A88) */
UnkStruct_8009F520 *D_8009F94C;
u32 *D_8009F950; /* a slice */
u32 *D_8009F954; /* a frame's codes */
u32 D_8009F958; /* the two pads' buttons that end a movie */
u32 D_8009F95C;
s32 D_8009F960; /* bytes to read at first of each sector of ring */
s32 D_8009F964; /* the sound's pitch */
s32 D_8009F968; /* the ring's sectors */
UnkStruct_8009F970 *D_8009F970;
UnkStruct_8009F974 *D_8009F974; /* the files */
u8 *D_8009F978;
u8 *D_8009F97C;
s32 D_8009F980; /* the ring's sectors */
s32 D_8009F984; /* the spare bytes before it */
s32 D_8009F988; /* how many files */

extern s32 D_8009F508; /* 1: wait for the frames' DMA before reading a sector (func_80088A1C) */
volatile u32 *D_8009F50C;
CdlCB D_8009F510;
CdlCB D_8009F514;
UnkStruct_80019C38 *D_8009F518;
UnkStruct_8009F51C *D_8009F51C;
UnkStruct_8009F520 *D_8009F520;
/* The codes func_80089A88 fills the tables from, in pairs: a code's length
   and its bits, at the top of 16 (the first 13 index the table)... */
static u16 D_8009C1E0[192] = {
    2, 0x8000, 3, 0xC000, 3, 0xE000, 4, 0x6000, 4, 0x7000, 5, 0x4000,
    5, 0x4800, 5, 0x5000, 5, 0x5800, 6, 0x2800, 6, 0x2C00, 6, 0x3800,
    6, 0x3C00, 6, 0x3000, 6, 0x3400, 7, 0x1800, 7, 0x1A00, 7, 0x1C00,
    7, 0x1E00, 7, 0x1400, 7, 0x1600, 7, 0x1000, 7, 0x1200, 6, 0x0400,
    8, 0x0C00, 8, 0x0D00, 8, 0x0800, 8, 0x0900, 8, 0x0E00, 8, 0x0F00,
    8, 0x0A00, 8, 0x0B00, 9, 0x2600, 9, 0x2680, 9, 0x2100, 9, 0x2180,
    9, 0x2500, 9, 0x2580, 9, 0x2400, 9, 0x2480, 9, 0x2700, 9, 0x2780,
    9, 0x2300, 9, 0x2380, 9, 0x2200, 9, 0x2280, 9, 0x2000, 9, 0x2080,
    11, 0x0280, 11, 0x02A0, 11, 0x0300, 11, 0x0320, 11, 0x02C0, 11, 0x02E0,
    11, 0x03C0, 11, 0x03E0, 11, 0x0240, 11, 0x0260, 11, 0x0380, 11, 0x03A0,
    11, 0x0340, 11, 0x0360, 11, 0x0200, 11, 0x0220, 13, 0x01D0, 13, 0x01D8,
    13, 0x0180, 13, 0x0188, 13, 0x0130, 13, 0x0138, 13, 0x0100, 13, 0x0108,
    13, 0x01B0, 13, 0x01B8, 13, 0x0140, 13, 0x0148, 13, 0x01C0, 13, 0x01C8,
    13, 0x0120, 13, 0x0128, 13, 0x01E0, 13, 0x01E8, 13, 0x0150, 13, 0x0158,
    13, 0x0110, 13, 0x0118, 13, 0x01F0, 13, 0x01F8, 13, 0x01A0, 13, 0x01A8,
    13, 0x0190, 13, 0x0198, 13, 0x0170, 13, 0x0178, 13, 0x0160, 13, 0x0168,
};

/* ... and those that start with 8 zeros, without them (the first 9 do). */
static u16 D_8009C360[256] = {
    6, 0xD000, 6, 0xD400, 6, 0xC800, 6, 0xCC00, 6, 0xC000, 6, 0xC400,
    6, 0xB800, 6, 0xBC00, 6, 0xB000, 6, 0xB400, 6, 0xA800, 6, 0xAC00,
    6, 0xA000, 6, 0xA400, 6, 0x9800, 6, 0x9C00, 6, 0x9000, 6, 0x9400,
    6, 0x8800, 6, 0x8C00, 6, 0x8000, 6, 0x8400, 6, 0xF800, 6, 0xFC00,
    6, 0xF000, 6, 0xF400, 6, 0xE800, 6, 0xEC00, 6, 0xE000, 6, 0xE400,
    6, 0xD800, 6, 0xDC00, 7, 0x7C00, 7, 0x7E00, 7, 0x7800, 7, 0x7A00,
    7, 0x7400, 7, 0x7600, 7, 0x7000, 7, 0x7200, 7, 0x6C00, 7, 0x6E00,
    7, 0x6800, 7, 0x6A00, 7, 0x6400, 7, 0x6600, 7, 0x6000, 7, 0x6200,
    7, 0x5C00, 7, 0x5E00, 7, 0x5800, 7, 0x5A00, 7, 0x5400, 7, 0x5600,
    7, 0x5000, 7, 0x5200, 7, 0x4C00, 7, 0x4E00, 7, 0x4800, 7, 0x4A00,
    7, 0x4400, 7, 0x4600, 7, 0x4000, 7, 0x4200, 8, 0x3000, 8, 0x3100,
    8, 0x2E00, 8, 0x2F00, 8, 0x2C00, 8, 0x2D00, 8, 0x2A00, 8, 0x2B00,
    8, 0x2800, 8, 0x2900, 8, 0x2600, 8, 0x2700, 8, 0x2400, 8, 0x2500,
    8, 0x2200, 8, 0x2300, 8, 0x2000, 8, 0x2100, 8, 0x3E00, 8, 0x3F00,
    8, 0x3C00, 8, 0x3D00, 8, 0x3A00, 8, 0x3B00, 8, 0x3800, 8, 0x3900,
    8, 0x3600, 8, 0x3700, 8, 0x3400, 8, 0x3500, 8, 0x3200, 8, 0x3300,
    9, 0x1300, 9, 0x1380, 9, 0x1200, 9, 0x1280, 9, 0x1100, 9, 0x1180,
    9, 0x1000, 9, 0x1080, 9, 0x1400, 9, 0x1480, 9, 0x1A00, 9, 0x1A80,
    9, 0x1900, 9, 0x1980, 9, 0x1800, 9, 0x1880, 9, 0x1700, 9, 0x1780,
    9, 0x1600, 9, 0x1680, 9, 0x1500, 9, 0x1580, 9, 0x1F00, 9, 0x1F80,
    9, 0x1E00, 9, 0x1E80, 9, 0x1D00, 9, 0x1D80, 9, 0x1C00, 9, 0x1C80,
    9, 0x1B00, 9, 0x1B80,
};

/* What each of both stands for when a movie has no VLC0 chunk: run and level
   (the last four aren't read). */
static u16 D_8009C560[228] = {
    0xFE00, 0x0001, 0x03FF, 0x0401, 0x07FF, 0x0002, 0x03FE, 0x0801, 0x0BFF, 0x0003, 0x03FD, 0x0C01,
    0x0FFF, 0x1001, 0x13FF, 0x0402, 0x07FE, 0x1401, 0x17FF, 0x1801, 0x1BFF, 0x1C01, 0x1FFF, 0x7C1F,
    0x0004, 0x03FC, 0x0802, 0x0BFE, 0x2001, 0x23FF, 0x2401, 0x27FF, 0x0005, 0x03FB, 0x0006, 0x03FA,
    0x0403, 0x07FD, 0x0C02, 0x0FFE, 0x2801, 0x2BFF, 0x2C01, 0x2FFF, 0x3001, 0x33FF, 0x3401, 0x37FF,
    0x0007, 0x03F9, 0x0404, 0x07FC, 0x0803, 0x0BFD, 0x1002, 0x13FE, 0x1402, 0x17FE, 0x3801, 0x3BFF,
    0x3C01, 0x3FFF, 0x4001, 0x43FF, 0x0008, 0x03F8, 0x0009, 0x03F7, 0x000A, 0x03F6, 0x000B, 0x03F5,
    0x0405, 0x07FB, 0x0804, 0x0BFC, 0x0C03, 0x0FFD, 0x1003, 0x13FD, 0x1802, 0x1BFE, 0x1C02, 0x1FFE,
    0x2002, 0x23FE, 0x4401, 0x47FF, 0x4801, 0x4BFF, 0x4C01, 0x4FFF, 0x5001, 0x53FF, 0x5401, 0x57FF,
    0x000C, 0x03F4, 0x000D, 0x03F3, 0x000E, 0x03F2, 0x000F, 0x03F1, 0x0406, 0x07FA, 0x0407, 0x07F9,
    0x0805, 0x0BFB, 0x0C04, 0x0FFC, 0x1403, 0x17FD, 0x2402, 0x27FE, 0x2802, 0x2BFE, 0x5801, 0x5BFF,
    0x5C01, 0x5FFF, 0x6001, 0x63FF, 0x6401, 0x67FF, 0x6801, 0x6BFF, 0x0010, 0x03F0, 0x0011, 0x03EF,
    0x0012, 0x03EE, 0x0013, 0x03ED, 0x0014, 0x03EC, 0x0015, 0x03EB, 0x0016, 0x03EA, 0x0017, 0x03E9,
    0x0018, 0x03E8, 0x0019, 0x03E7, 0x001A, 0x03E6, 0x001B, 0x03E5, 0x001C, 0x03E4, 0x001D, 0x03E3,
    0x001E, 0x03E2, 0x001F, 0x03E1, 0x0020, 0x03E0, 0x0021, 0x03DF, 0x0022, 0x03DE, 0x0023, 0x03DD,
    0x0024, 0x03DC, 0x0025, 0x03DB, 0x0026, 0x03DA, 0x0027, 0x03D9, 0x0028, 0x03D8, 0x0408, 0x07F8,
    0x0409, 0x07F7, 0x040A, 0x07F6, 0x040B, 0x07F5, 0x040C, 0x07F4, 0x040D, 0x07F3, 0x040E, 0x07F2,
    0x040F, 0x07F1, 0x0410, 0x07F0, 0x0411, 0x07EF, 0x0412, 0x07EE, 0x1803, 0x1BFD, 0x2C02, 0x2FFE,
    0x3002, 0x33FE, 0x3402, 0x37FE, 0x3802, 0x3BFE, 0x3C02, 0x3FFE, 0x4002, 0x43FE, 0x6C01, 0x6FFF,
    0x7001, 0x73FF, 0x7401, 0x77FF, 0x7801, 0x7BFF, 0x7C01, 0x7FFF, 0x7350, 0x220C, 0x998B, 0x1042,
};

extern UnkStruct_8009F970 *D_8009FA48; /* the small movies' reader (670C4's) */
extern s32 D_8009F9C4; /* 1: func_800861E4 allocates its buffers itself */
u8 *D_8009F9D8; /* 15-bit colours' components by the 8-bit ones: D_800A3A58 in the scratchpad */
u8 *D_8009FABC; /* the dither's thresholds, 16 by 16: D_800A3958 there */

static UnkStruct_800A3958 D_800A3958;
static UnkStruct_800A3A58 D_800A3A58;

/* 24-bit pixels to dithered 15-bit ones, a slice of 16 across. */
#define DITHER(component, value, i) \
    component = (value); \
    if ((component & 7) >= threshold[i]) { \
        component += 8; \
    } \
    component = D_8009F9D8[component]

void func_800847E0(u32 *source, u32 *destination, RECT *rect) {
    u8 *threshold = D_8009FABC;
    u8 *end = threshold + 0x100;
    s32 rows;
    u32 word;
    u32 red;
    u32 green;
    u32 blue;
    u32 pixels;

    for (rows = rect->h; rows > 0; rows--) {
        word = source[0];
        DITHER(red, (word >> 16) & 0xFF, 0);
        DITHER(green, (word >> 8) & 0xFF, 0);
        DITHER(blue, word & 0xFF, 0);
        pixels = red << 10 | green << 5 | blue;
        DITHER(blue, (word >> 24) & 0xFF, 1);
        word = source[1];
        DITHER(red, (word >> 8) & 0xFF, 1);
        DITHER(green, word & 0xFF, 1);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[0] = pixels;
        DITHER(green, (word >> 24) & 0xFF, 2);
        DITHER(blue, (word >> 16) & 0xFF, 2);
        word = source[2];
        DITHER(red, word & 0xFF, 2);
        pixels = red << 10 | green << 5 | blue;
        DITHER(red, (word >> 24) & 0xFF, 3);
        DITHER(green, (word >> 16) & 0xFF, 3);
        DITHER(blue, (word >> 8) & 0xFF, 3);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[1] = pixels;
        word = source[3];
        DITHER(red, (word >> 16) & 0xFF, 4);
        DITHER(green, (word >> 8) & 0xFF, 4);
        DITHER(blue, word & 0xFF, 4);
        pixels = red << 10 | green << 5 | blue;
        DITHER(blue, (word >> 24) & 0xFF, 5);
        word = source[4];
        DITHER(red, (word >> 8) & 0xFF, 5);
        DITHER(green, word & 0xFF, 5);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[2] = pixels;
        DITHER(green, (word >> 24) & 0xFF, 6);
        DITHER(blue, (word >> 16) & 0xFF, 6);
        word = source[5];
        DITHER(red, word & 0xFF, 6);
        pixels = red << 10 | green << 5 | blue;
        DITHER(red, (word >> 24) & 0xFF, 7);
        DITHER(green, (word >> 16) & 0xFF, 7);
        DITHER(blue, (word >> 8) & 0xFF, 7);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[3] = pixels;
        word = source[6];
        DITHER(red, (word >> 16) & 0xFF, 8);
        DITHER(green, (word >> 8) & 0xFF, 8);
        DITHER(blue, word & 0xFF, 8);
        pixels = red << 10 | green << 5 | blue;
        DITHER(blue, (word >> 24) & 0xFF, 9);
        word = source[7];
        DITHER(red, (word >> 8) & 0xFF, 9);
        DITHER(green, word & 0xFF, 9);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[4] = pixels;
        DITHER(green, (word >> 24) & 0xFF, 10);
        DITHER(blue, (word >> 16) & 0xFF, 10);
        word = source[8];
        DITHER(red, word & 0xFF, 10);
        pixels = red << 10 | green << 5 | blue;
        DITHER(red, (word >> 24) & 0xFF, 11);
        DITHER(green, (word >> 16) & 0xFF, 11);
        DITHER(blue, (word >> 8) & 0xFF, 11);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[5] = pixels;
        word = source[9];
        DITHER(red, (word >> 16) & 0xFF, 12);
        DITHER(green, (word >> 8) & 0xFF, 12);
        DITHER(blue, word & 0xFF, 12);
        pixels = red << 10 | green << 5 | blue;
        DITHER(blue, (word >> 24) & 0xFF, 13);
        word = source[10];
        DITHER(red, (word >> 8) & 0xFF, 13);
        DITHER(green, word & 0xFF, 13);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[6] = pixels;
        DITHER(green, (word >> 24) & 0xFF, 14);
        DITHER(blue, (word >> 16) & 0xFF, 14);
        word = source[11];
        DITHER(red, word & 0xFF, 14);
        pixels = red << 10 | green << 5 | blue;
        DITHER(red, (word >> 24) & 0xFF, 15);
        DITHER(green, (word >> 16) & 0xFF, 15);
        DITHER(blue, (word >> 8) & 0xFF, 15);
        pixels |= (red << 10 | green << 5 | blue) << 16;
        destination[7] = pixels;
        destination += 8;
        source += 12;
        threshold += 16;
        if (threshold >= end) {
            threshold = D_8009FABC;
        }
    }
}

void func_80085074(void) {
    RECT rect;
    s32 n;

    if (D_8009F4C0 == 1 && D_8009F4C4 != 0) {
        rect.x = D_8009F4BC->unk1C.x * 2 / 3;
        rect.y = D_8009F4BC->unk1C.y;
        rect.w = D_8009F4BC->unk1C.w * 2 / 3;
        rect.h = D_8009F4BC->unk1C.h;
        func_800847E0(D_8009F4BC->unk24, D_8009F4BC->unk24, &rect);
        LoadImage(&rect, D_8009F4BC->unk24);
    } else {
        LoadImage((RECT *) &D_8009F4BC->unk1C, D_8009F4BC->unk24);
    }
    D_8009F4BC->unk1C.x += D_8009F4C8 * 8;
    if (D_8009F4BC->unk1C.x < D_8009F4BC->unk0[D_8009F4BC->unk10].x + D_8009F4BC->unk0[D_8009F4BC->unk10].w) {
        DecDCTout(D_8009F4BC->unk24, D_8009F4BC->unk1C.w * D_8009F4BC->unk1C.h / 2);
    } else {
        D_8009F4BC->unk11C = 1;
        D_8009F4BC->unk10 = D_8009F4BC->unk10 == 0;
        D_8009F4BC->unk1C.x = D_8009F4BC->unk0[D_8009F4BC->unk10].x;
        D_8009F4BC->unk1C.y = D_8009F4BC->unk0[D_8009F4BC->unk10].y;
    }
}

#ifdef NON_MATCHING
/* 12 differing words (us 12, eu 12, de 12): the registers of D_8009F4C8 and of the tag */
/* A frame, its slices loaded by func_80085074. */
void func_80085228(UnkStruct_800879DC *chunk, s32 x, s32 y) {
    UnkStruct_80085630 *picture;
    u32 tag;
    u32 w;
    u32 h;
    u32 *data;
    u32 size;
    u32 i;

    tag = SWAP32(chunk->unk0);
    picture = (UnkStruct_80085630 *) (chunk + 1);
    h = SWAP16(picture->unk2);
    w = SWAP16(picture->unk0);
    if (D_8009F4C0 == 1 && D_8009F4C4 != 0) {
        *(UnkStruct_800A3958 *) SCRATCHPAD = D_800A3958;
        D_8009FABC = (u8 *) SCRATCHPAD;
        *(UnkStruct_800A3A58 *) ((u8 *) SCRATCHPAD + sizeof(UnkStruct_800A3958)) = D_800A3A58;
        D_8009F9D8 = (u8 *) SCRATCHPAD + sizeof(UnkStruct_800A3958);
    }
    data = picture->unk8;
    size = DecDCTBufSize(data);
    if (D_8009F4D0 < size) {
        D_8009F4D0 = size;
    }
    if (D_8009F4BC->unk118 == 0) {
        D_8009F4BC->unk0[0].y = y;
        D_8009F4BC->unk0[0].h = h;
        D_8009F4BC->unk0[1].y = y + 0x100;
        D_8009F4BC->unk0[1].h = h;
        D_8009F4BC->unk1C.x = D_8009F4BC->unk0[1].x = D_8009F4BC->unk0[0].x = (u32) (x * D_8009F4C8) >> 1;
        D_8009F4BC->unk1C.y = y;
        D_8009F4BC->unk1C.w = D_8009F4C8 * 8;
        D_8009F4BC->unk1C.h = h;
        D_8009F4BC->unk10 = 0;
        D_8009F4BC->unk0[1].w = D_8009F4BC->unk0[0].w = w * D_8009F4C8 >> 1;
        if (tag == TAG_MDEC) {
            func_80089BBC((u16 *) data, (u16 *) D_8009F4BC->unk28[D_8009F4BC->unk30]);
        }
        D_8009F4BC->unk11C = 0;
    } else {
        D_8009F4BC->unk11C = 0;
        DecDCTin(D_8009F4BC->unk28[1 - D_8009F4BC->unk30], D_8009F4C0);
        DecDCTout(D_8009F4BC->unk24, D_8009F4BC->unk1C.w * D_8009F4BC->unk1C.h / 2);
        if (tag == TAG_MDEC) {
            func_80089BBC((u16 *) data, (u16 *) D_8009F4BC->unk28[D_8009F4BC->unk30]);
        }
        DecDCToutSync(0);
        for (i = 0; D_8009F4BC->unk11C == 0 && i <= 200000; i++) {
        }
    }
    DecDCTReset(1);
    D_8009F4BC->unk118++;
    D_8009F4BC->unk30 = 1 - D_8009F4BC->unk30;
}
#else
INCLUDE_ASM("asm/nonmatchings/74FE0", func_80085228);
#endif

/* A frame, decoded whole, then loaded. */
void func_80085630(UnkStruct_800879DC *chunk, s32 x, s32 y) {
    RECT rect;
    UnkStruct_80085630 *picture;
    u32 tag;
    u32 w;
    u32 h;
    u32 *data;
    u32 *pixels;
    u32 size;
    u32 i;

    tag = SWAP32(chunk->unk0);
    picture = (UnkStruct_80085630 *) (chunk + 1);
    h = SWAP16(picture->unk2);
    w = SWAP16(picture->unk0);
    if (D_8009F4BC->unk114 != 0) {
        rect.y = y + 0x100;
    } else {
        rect.y = y;
    }
    data = picture->unk8;
    rect.h = h;
    rect.w = D_8009F4C8 * 8;
    rect.x = (u32) (x * D_8009F4C8) >> 1;
    size = DecDCTBufSize(data);
    if (D_8009F4D0 < size) {
        D_8009F4D0 = size;
    }
    if (D_8009F4BC->unk118 == 0) {
        if (tag == TAG_MDEC) {
            func_80089BBC((u16 *) data, (u16 *) D_8009F4BC->unk28[D_8009F4BC->unk30]);
        }
        D_8009F4BC->unk11C = 0;
    } else {
        pixels = D_8009F4BC->unk24;
        DecDCTin(D_8009F4BC->unk28[1 - D_8009F4BC->unk30], D_8009F4C0);
        DecDCTout(pixels, (h * (D_8009F4C8 << 3) >> 1) * (w >> 4));
        if (tag == TAG_MDEC) {
            func_80089BBC((u16 *) data, (u16 *) D_8009F4BC->unk28[D_8009F4BC->unk30]);
        }
        DecDCToutSync(0);
        for (i = 0; i < w; i += 16) {
            LoadImage(&rect, pixels);
            pixels = (u32 *) ((u16 *) pixels + rect.w * rect.h);
            rect.x += D_8009F4C8 * 8;
        }
        D_8009F4BC->unk11C = 1;
    }
    DecDCTReset(1);
    D_8009F4BC->unk118++;
    D_8009F4BC->unk30 = 1 - D_8009F4BC->unk30;
}

void func_8008589C(UnkStruct_800879DC *chunk, s32 x, s32 y) {
    if (D_8009F4BC->unk12C != 0) {
        func_80085228(chunk, x, y);
    } else {
        func_80085630(chunk, x, y);
    }
}

s32 func_800858E0(void) {
    return D_8009F4BC->unk114;
}

void func_800858F4(s32 arg0) {
    D_8009F4BC->unk114 = arg0;
}

void func_80085900(s32 arg0) {
    D_8009F4BC->unk11C = arg0;
}

/* Shows the picture that is whole. */
void func_80085914(void) {
    if (D_8009F4BC->unk11C != 0) {
        DrawSync(0);
        VSync(0);
        PutDispEnv(&D_8009F4BC->unkEC[D_8009F4BC->unk114]);
        D_8009F4BC->unk114 = 1 - D_8009F4BC->unk114;
        PutDrawEnv(&D_8009F4BC->unk34[D_8009F4BC->unk114]);
    }
}

/* 24 bits a pixel. */
void func_800859B0(void) {
    D_8009F4C0 = 1;
    D_8009F4C8 = 3;
    D_8009F4CC = 3;
    D_8009F4C4 = 0;
    D_8009F508 = 1;
}

/* 15 bits a pixel, dithered or the MDEC's. */
void func_800859D8(u8 dither) {
    if (dither) {
        D_8009F4C0 = 1;
        D_8009F4C8 = 3;
        D_8009F4C4 = 1;
    } else {
        D_8009F4C0 = 2;
        D_8009F4C8 = 2;
        D_8009F4C4 = 0;
    }
    D_8009F4CC = 2;
}

s32 func_80085A1C(void) {
    return sizeof(UnkStruct_8009F4BC);
}

void func_80085A24(void) {
    if (D_8009F4BC != NULL) {
        DecDCTinSync(0);
        DecDCToutSync(0);
        DrawSync(0);
        SwEnterCriticalSection();
        DecDCToutCallback(D_8009F4BC->unk120);
        DecDCTinCallback(D_8009F4BC->unk124);
        DrawSyncCallback(D_8009F4BC->unk128);
        D_8009F4BC->unk120 = NULL;
        D_8009F4BC->unk124 = NULL;
        D_8009F4BC->unk128 = NULL;
        SwExitCriticalSection();
        DecDCTReset(1);
        D_8009F4BC = NULL;
    }
}

void func_80085AC4(u8 clear, u8 show) {
    RECT rect;

    D_8009F4BC->unk114 = 0;
    D_8009F4BC->unk118 = 0;
    while (D_8009FA3C != 0) {
    }
    DrawSync(0);
    DecDCTinSync(0);
    DecDCToutSync(0);
    if (clear) {
        rect.x = 0;
        rect.y = 0;
        rect.w = (u32) (D_8009F4C8 * 320) >> 1;
        rect.h = SCREEN_H;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
        rect.x = 0;
        rect.y = 0x100;
        rect.w = (u32) (D_8009F4C8 * 320) >> 1;
        rect.h = SCREEN_H;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
    }
    if (show) {
        VSync(0);
        PutDrawEnv(&D_8009F4BC->unk34[1 - D_8009F4BC->unk114]);
        PutDispEnv(&D_8009F4BC->unkEC[1 - D_8009F4BC->unk114]);
        SetDispMask(1);
    }
    DecDCTReset(0);
}

#if !VERSION_US
/* SetDefDispEnv for PAL. */
#define SET_DISPENV(env, top) \
    (env)->disp.x = 0; \
    (env)->disp.y = (top); \
    (env)->disp.w = 320; \
    (env)->disp.h = SCREEN_H; \
    (env)->screen.x = 0; \
    (env)->screen.y = SCREEN_TOP; \
    (env)->screen.w = 0; \
    (env)->screen.h = SCREEN_H; \
    (env)->pad0 = 0; \
    (env)->pad1 = 0
#endif

s32 func_80085C4C(UnkStruct_8009F4BC *movie, u32 *codes0, u32 *codes1, u32 *pixels, s32 slices, s32 clear, s32 show) {
    if (movie != NULL && codes0 != NULL && codes1 != NULL && pixels != NULL) {
        func_8001E4C0(movie, 0, sizeof(UnkStruct_8009F4BC));
        D_8009F4BC = movie;
        func_80085AC4(clear, 0);
#if VERSION_US
        SetDefDrawEnv(&D_8009F4BC->unk34[0], 0, 0, 320, 240);
        SetDefDispEnv(&D_8009F4BC->unkEC[0], 0, 0, 320, 240);
        SetDefDrawEnv(&D_8009F4BC->unk34[1], 0, 0x100, 320, 240);
        SetDefDispEnv(&D_8009F4BC->unkEC[1], 0, 0x100, 320, 240);
#else
        SetDefDrawEnv(&D_8009F4BC->unk34[0], 0, 0, 320, SCREEN_H);
        SetDefDrawEnv(&D_8009F4BC->unk34[1], 0, 0x100, 320, SCREEN_H);
        SET_DISPENV(&D_8009F4BC->unkEC[0], 0);
        SET_DISPENV(&D_8009F4BC->unkEC[1], 0x100);
#endif
        if (D_8009F4C0 == 1 && D_8009F4C4 == 0) {
            D_8009F4BC->unkEC[0].isrgb24 = 1;
            D_8009F4BC->unkEC[1].isrgb24 = 1;
        } else {
            D_8009F4BC->unkEC[0].isrgb24 = 0;
            D_8009F4BC->unkEC[1].isrgb24 = 0;
        }
        D_8009F4BC->unkEC[0].isinter = 0;
        D_8009F4BC->unkEC[1].isinter = 0;
        D_8009F4BC->unk114 = 0;
        D_8009F4BC->unkEC[0].screen.y = SCREEN_TOP;
        D_8009F4BC->unkEC[1].screen.y = SCREEN_TOP;
        if (show != 0) {
            VSync(0);
            PutDrawEnv(&D_8009F4BC->unk34[1 - D_8009F4BC->unk114]);
            PutDispEnv(&D_8009F4BC->unkEC[1 - D_8009F4BC->unk114]);
            SetDispMask(1);
        }
        D_8009F4BC->unk28[0] = codes0;
        D_8009F4BC->unk28[1] = codes1;
        D_8009F4BC->unk24 = pixels;
        DecDCTReset(0);
        SwEnterCriticalSection();
        D_8009F4BC->unk12C = slices;
        if (slices != 0) {
            D_8009F4BC->unk120 = DecDCToutCallback(func_80085074);
            D_8009F4BC->unk124 = DecDCTinCallback(NULL);
            D_8009F4BC->unk128 = DrawSyncCallback(NULL);
            if (D_8009F4C0 == 1) {
                D_8009F508 = 1;
            }
        } else {
            D_8009F4BC->unk120 = DecDCToutCallback(NULL);
            D_8009F4BC->unk124 = DecDCTinCallback(NULL);
            D_8009F4BC->unk128 = DrawSyncCallback(NULL);
            D_8009F508 = 0;
        }
        SwExitCriticalSection();
        func_80085F1C();
        return 1;
    }
    return 0;
}

/* The dither's thresholds, each 2 by 2 square of them the one half its
   size, and the 15-bit components. */
void func_80085F1C(void) {
    s32 row;
    s32 col;
    s32 y;
    s32 x;
    s32 i;

    if (D_8009F4D4 == 0) {
        s32 size = 1;
        s32 level = 1;
        s32 corners[4] = { 0, 3, 2, 1 };

        D_800A3958.unk0[0] = 0;
        for (; size < 16; size *= 2) {
            for (row = 1; row >= 0; row--) {
                for (col = 1; col >= 0; col--) {
                    for (y = 0; y < size; y++) {
                        for (x = 0; x < size; x++) {
                            D_800A3958.unk0[(row * size + y) * 16 + (col * size + x)] =
                                D_800A3958.unk0[y * 16 + x] + (corners[row * 2 + col] << (8 - level * 2));
                        }
                    }
                }
            }
            level++;
        }
        for (i = 0; i < 0x100; i++) {
            D_800A3958.unk0[i] >>= 5;
        }
        for (i = 0; i < 0x108; i++) {
            D_800A3A58.unk0[i] = i < 0x100 ? i >> 3 : 0x1F;
        }
        D_8009F4D4 = 1;
    }
}

void func_800860CC(void) {
    D_8009F948 = NULL;
    D_8009F94C = NULL;
    D_8009F950 = NULL;
    D_8009F954 = NULL;
    D_8009F948 = func_80017EBC(sizeof(UnkStruct_8009F51C), 2);
    D_8009F94C = func_80017EBC(sizeof(UnkStruct_8009F520), 2);
    D_8009F954 = func_80017EBC(0x2000, 2);
    D_8009F950 = func_80017EBC(0x600, 2);
}

void func_80086134(void) {
    func_80089A88(D_8009F948, D_8009F94C, NULL);
    func_80085F1C();
}

void func_80086164(void) {
    if (D_8009F948 != NULL) {
        func_800181D4(D_8009F948);
    }
    if (D_8009F94C != NULL) {
        func_800181D4(D_8009F94C);
    }
    if (D_8009F950 != NULL) {
        func_800181D4(D_8009F950);
    }
    if (D_8009F954 != NULL) {
        func_800181D4(D_8009F954);
    }
    D_8009F948 = NULL;
    D_8009F94C = NULL;
    D_8009F950 = NULL;
    D_8009F954 = NULL;
}

#ifdef NON_MATCHING
/* 55 differing words (us 55, eu 55, de 55): the registers of codes and codes2, done and y, the slice's size, the wait's */
/* Decodes a picture and loads it at (x, y); 0 if it can't. */
s32 func_800861E4(UnkStruct_800861E4 *picture, u8 dither, s32 x, s32 y) {
    UnkStruct_8009F51C *codes;
    UnkStruct_8009F520 *codes2 = NULL;
    s32 done = 0;
    u32 i;
    u32 left;
    u32 w;
    u32 h;

    DecDCTinSync(0);
    DecDCToutSync(0);
    DecDCTReset(0);
    if (dither) {
        func_800859D8(1);
    } else {
        func_800859D8(0);
    }
    if (D_8009F9C4 != 0) {
        codes = func_80017EBC(sizeof(UnkStruct_8009F51C), 2);
        if (codes == NULL) {
            goto end;
        }
        codes2 = func_80017EBC(sizeof(UnkStruct_8009F520), 2);
        if (codes2 == NULL) {
            goto end;
        }
        func_80089A88(codes, codes2, NULL);
    } else {
        codes = D_8009F948;
        codes2 = D_8009F94C;
    }
    D_8009F4BC = func_80017EBC(sizeof(UnkStruct_8009F4BC), D_8009F9C4 != 0 ? 2 : 3);
    if (D_8009F4BC == NULL) {
        goto end;
    }
    func_8001E4C0(D_8009F4BC, 0, sizeof(UnkStruct_8009F4BC));
    SwEnterCriticalSection();
    D_8009F4BC->unk12C = 1;
    D_8009F4BC->unk120 = DecDCToutCallback(func_80085074);
    D_8009F4BC->unk124 = DecDCTinCallback(NULL);
    D_8009F4BC->unk128 = DrawSyncCallback(NULL);
    if (D_8009F4C0 == 1) {
        D_8009F250 = 1;
    }
    SwExitCriticalSection();
    if (D_8009F9C4 != 0) {
        D_8009F4BC->unk28[0] = func_80017EBC(0x10000, 2);
        if (D_8009F4BC->unk28[0] == NULL) {
            goto end;
        }
        D_8009F4BC->unk24 = func_80017EBC(0x3000, 2);
        if (D_8009F4BC->unk24 == NULL) {
            goto end;
        }
        if (dither) {
            func_80085F1C();
            *(UnkStruct_800A3958 *) SCRATCHPAD = D_800A3958;
            D_8009FABC = (u8 *) SCRATCHPAD;
            *(UnkStruct_800A3A58 *) ((u8 *) SCRATCHPAD + sizeof(UnkStruct_800A3958)) = D_800A3A58;
            D_8009F9D8 = (u8 *) SCRATCHPAD + sizeof(UnkStruct_800A3958);
        }
    } else {
        D_8009F4BC->unk28[0] = D_8009F954;
        D_8009F4BC->unk24 = D_8009F950;
    }
    left = (u32) (x * D_8009F4C8) >> 1;
    w = (u32) (picture->unk0 * D_8009F4C8) >> 1;
    h = picture->unk2;
    D_8009F4BC->unk0[0].y = y;
    D_8009F4BC->unk0[0].h = h;
    D_8009F4BC->unk0[0].x = left;
    D_8009F4BC->unk0[0].w = w;
    D_8009F4BC->unk1C.x = left;
    D_8009F4BC->unk1C.y = y;
    D_8009F4BC->unk1C.w = D_8009F4C8 * 8;
    D_8009F4BC->unk1C.h = h;
    D_8009F4BC->unk10 = 0;
    D_8009F4BC->unk11C = 0;
    func_80089BBC((u16 *) picture->unk4, (u16 *) D_8009F4BC->unk28[D_8009F4BC->unk30]);
    DecDCTin(D_8009F4BC->unk28[D_8009F4BC->unk30], D_8009F4C0);
    DecDCTout(D_8009F4BC->unk24, D_8009F4BC->unk1C.w * D_8009F4BC->unk1C.h / 2);
    DecDCToutSync(0);
    i = 0;
    while (D_8009F4BC->unk11C == 0 && i <= 200000) {
        i++;
    }
    if (i != 200000) {
        done = 1;
    }

end:
    DecDCTinSync(0);
    DecDCToutSync(0);
    SwEnterCriticalSection();
    if (D_8009F4C0 == 1) {
        D_8009F250 = 0;
    }
    if (D_8009F4BC != NULL) {
        DecDCToutCallback(D_8009F4BC->unk120);
        DecDCTinCallback(D_8009F4BC->unk124);
        DrawSyncCallback(D_8009F4BC->unk128);
    }
    SwExitCriticalSection();
    DecDCTReset(1);
    if (D_8009F9C4 != 0) {
        if (codes != NULL) {
            func_800181D4(codes);
        }
        if (codes2 != NULL) {
            func_800181D4(codes2);
        }
        if (D_8009F4BC != NULL) {
            if (D_8009F4BC->unk28[0] != NULL) {
                func_800181D4(D_8009F4BC->unk28[0]);
            }
            if (D_8009F4BC->unk24 != NULL) {
                func_800181D4(D_8009F4BC->unk24);
            }
            func_800181D4(D_8009F4BC);
            D_8009F4BC = NULL;
        }
    } else if (D_8009F4BC != NULL) {
        func_800181D4(D_8009F4BC);
        D_8009F4BC = NULL;
    }
    return done;
}
#else
INCLUDE_ASM("asm/nonmatchings/74FE0", func_800861E4);
#endif

/* A position in the sound as a time, 256 to a vertical blank. */
s32 func_800867B0(u32 pos) {
    s32 time;

    time = 0;
    switch (D_8009F4D8->unk7B74) {
        case 1:
            time = (s64) pos * 0x40 / 0x3F;
            break;
        case 0:
            if (D_8009F4D8->unk7B7C == 0x800) {
                time = (s64) pos * 0x14D0 / 0x1117;
            } else {
                time = (s64) pos * 0x6D440 / 0x82BA3;
            }
            break;
    }
    return time;
}

/* 0x300 bytes of ADPCM into a part of the SPU's buffer of the channel. */
void func_8008684C(u8 *blocks, s32 pos, s32 channel) {
    u32 i;
    u32 addr;

    for (i = 0; i < 0x300; i += 16) {
        blocks[i + 1] = 2;
    }
    if ((D_8009F4D8->unk7B44 & 3) == 0) {
        blocks[1] = 6;
    } else if (((D_8009F4D8->unk7B44 + 1) & 3) == 0) {
        blocks[0x2F1] = 3;
    }
    D_8009F4D8->unk7B2C[D_8009F4D8->unk7B44 & 3] = pos;
    addr = D_8009F4D8->unk7B5C[channel] + (D_8009F4D8->unk7B44 & 3) * 0x300;
    if (channel == 1) {
        D_8009F4D8->unk7B44++;
    }
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(addr);
    func_80098E88(blocks, 0x300);
}

/* The SPU's transfers' callback. */
void func_80086950(void) {
    if (D_8009F4D8->unk7B48 == 1) {
        func_8008684C(D_8009F4D8->unk7B50, D_8009F4D8->unk7B54, 1);
        D_8009F4D8->unk7B48 = 2;
    } else if (D_8009F4D8->unk7B48 == 2) {
        D_8009F4D8->unk7B48 = 0;
        if (D_8009F4D8->unk7B4C != 0) {
            D_8009F4D8->unk0 += 0x300;
            D_8009F4D8->unk7B4C = 0;
        }
    }
}

u8 *func_800869D8(u32 size) {
    u8 *blocks;

    if (size < D_8009F4D8->unk4 - D_8009F4D8->unk0 && D_8009F4D8->unk7B78 == 0) {
        blocks = (u8 *) &D_8009F4D8->unk10[0][D_8009F4D8->unk0 % 0x3C00];
    } else {
        blocks = NULL;
    }
    return blocks;
}

u8 *func_80086A4C(u32 size) {
    u8 *blocks;

    if (size < D_8009F4D8->unk4 - D_8009F4D8->unk0 && D_8009F4D8->unk7B78 == 0) {
        blocks = (u8 *) &D_8009F4D8->unk10[1][D_8009F4D8->unk0 % 0x3C00];
    } else {
        blocks = NULL;
    }
    return blocks;
}

/* The SPU's interrupt's callback: the voices have played another half of
   a part. */
void func_80086AC0(void) {
    u8 *left;
    u8 *right;

    if (D_8009F4D8->unk8 == 0) {
        return;
    }
    SpuSetIRQ(0);
    SpuSetIRQCallback(NULL);
    if (D_8009F4D8->unk7B48 == 0 && D_8009F4D8->unk7B44 * 2 - D_8009F4D8->unk7B40 < 6) {
        left = func_800869D8(0x300);
        if (left != NULL) {
            right = func_80086A4C(0x300);
            D_8009F4D8->unk7B58 = 1;
            D_8009F4D8->unk7B4C = 1;
            D_8009F4D8->unk7B48 = 1;
            D_8009F4D8->unk7B50 = right;
            D_8009F4D8->unk7B54 = D_8009F4D8->unk7B3C;
            func_8008684C(left, D_8009F4D8->unk7B3C, 0);
            D_8009F4D8->unk7B3C += 0x300;
        } else {
            u8 *silence = D_8009F4D8->unk7810;

            D_8009F4D8->unk7B58 = 0;
            D_8009F4D8->unk7B4C = 0;
            D_8009F4D8->unk7B48 = 1;
            D_8009F4D8->unk7B50 = silence;
            D_8009F4D8->unk7B54 = 0;
            func_8008684C(silence, 0, 0);
        }
    }
    if ((D_8009F4D8->unk7B40 & 1) == 0) {
        s32 pos = D_8009F4D8->unk7B2C[(D_8009F4D8->unk7B40 >> 1) & 3];

        if (pos != 0) {
            D_8009F4D8->unk7B24 = func_800867B0(pos);
        }
    }
    D_8009F4D8->unk7B40++;
    SpuSetIRQAddr(D_8009F4D8->unk7B5C[0] + (D_8009F4D8->unk7B40 & 7) * 0x180);
    SpuSetIRQCallback(func_80086AC0);
    SpuSetIRQ(1);
}

/* A voice for a buffer. */
void func_80086C74(s32 voice, u32 addr, s32 pitch) {
    SpuVoiceAttr attr;
    SpuCommonAttr common;

    common.mask = 3;
    common.mvol.left = 0x3FFF;
    common.mvol.right = 0x3FFF;
    SpuSetCommonAttr(&common);
    attr.voice = voice;
    attr.mask = 0xFF93;
    attr.volume.left = voice == D_8009F4D8->unk7B64 ? func_800452C8() * 0x7F : 0;
    attr.volume.right = voice == D_8009F4D8->unk7B68 ? func_800452C8() * 0x7F : 0;
    attr.pitch = pitch;
    attr.addr = addr;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 0xF;
    SpuSetVoiceAttr(&attr);
}

/* The vertical blank's callback. */
void func_80086D74(void) {
    if (D_8009F4D8->unk7B20 != 0) {
        D_8009F4D8->unk7B24 += 0x100;
        D_8009F4D8->unk7B28++;
    }
}

/* Starts the sound: three parts, then the voices. */
void func_80086DB4(void) {
    u8 *left;
    u8 *right;
    u32 i;

    if (D_8009F4D8->unk8 == 0) {
        D_8009F4D8->unk7B3C = 0x300;
        for (i = 0; i < 3; i++) {
            left = func_800869D8(0x300);
            if (left != NULL) {
                right = func_80086A4C(0x300);
            } else {
                left = D_8009F4D8->unk7810;
                right = left;
            }
            D_8009F4D8->unk7B48 = 1;
            D_8009F4D8->unk7B4C = 1;
            D_8009F4D8->unk7B50 = right;
            D_8009F4D8->unk7B54 = 1;
            func_8008684C(left, D_8009F4D8->unk7B3C, 0);
            D_8009F4D8->unk7B3C += 0x300;
            while (D_8009F4D8->unk7B48 != 0) {
            }
        }
        D_8009F4D8->unk7B48 = 3;
        D_8009F4D8->unk8 = 1;
        func_80086AC0();
        D_8009F4D8->unk7B48 = 0;
    }
    D_8009F4D8->unk7B6C = SpuSetReverbVoice(0, D_8009F4D8->unk7B64);
    D_8009F4D8->unk7B70 = SpuSetReverbVoice(0, D_8009F4D8->unk7B68);
    SpuSetKey(1, D_8009F4D8->unk7B64 | D_8009F4D8->unk7B68);
}

void func_80086F08(s32 arg0) {
    D_8009F4D8->unk7B74 = arg0;
}

void func_80086F1C(void) {
    D_8009F4D8->unk7B20 = 1;
}

void func_80086F30(void) {
    D_8009F4D8->unk7B20 = 0;
}

s32 func_80086F44(void) {
    return D_8009F4D8->unk7B24;
}

/* When frame n shows, 256 to a vertical blank. */
s32 func_80086F58(u32 n) {
    if (D_8009F4D8->unk7B74 == 1) {
        return (s64) n * 0x271000 / 0xBB5;
    }
    return n << 10;
}

/* How many parts of the buffer aren't silence. */
u32 func_80086FA8(void) {
    u32 i;
    u32 n;

    n = 0;
    for (i = 0; i < 4; i++) {
        if (D_8009F4D8->unk7B2C[i] != 0) {
            n++;
        }
    }
    return n;
}

/* fake: &sound->unk10[channel][sound->unk4 % 0x3C00], added up in the
   order of the original */
#define RING_AT(sound, channel) \
    ((UnkStruct_8009F4D8 *) ((sound)->unk4 % 0x3C00 + (s32) (sound)))->unk10[channel]

/* A chunk of sound into the rings: a mono one into both. */
void func_80086FE4(UnkStruct_800879DC *chunk) {
    u32 tag;
    volatile UnkStruct_8009F4D8 *sound;
    s32 stereo;
    u32 size;
    u8 *left;
    u8 *right;
    u32 room;
    u32 ahead;

    tag = SWAP32(chunk->unk0);
    stereo = (tag & 0xFFFFFF00) == TAG_AD2;
    if ((tag & 0xFFFF0000) == TAG_AD) {
        left = (u8 *) (chunk + 2);
        size = SWAP32(chunk->unk4) - 0x10;
    } else {
        left = (u8 *) (chunk + 1) + 4;
        size = SWAP32(chunk->unk4) - 0xC;
    }
    right = left;
    if (stereo) {
        size >>= 1;
        right = left + size;
    }
    do {
        ahead = D_8009F4D8->unk4 - 0x3C00;
    } while (D_8009F4D8->unk0 - ahead < size);
    sound = D_8009F4D8;
    room = 0x3C00 - sound->unk4 % 0x3C00;
    if (room >= size) {
        memcpy(RING_AT(sound, 0), left, size);
        sound = D_8009F4D8;
        if (stereo) {
            memcpy(RING_AT(sound, 1), right, size);
        } else {
            memcpy(RING_AT(sound, 1), left, size);
        }
    } else {
        memcpy(RING_AT(sound, 0), left, room);
        memcpy((u8 *) D_8009F4D8->unk10[0], left + room, size - room);
        sound = D_8009F4D8;
        if (stereo) {
            memcpy(RING_AT(sound, 1), right, room);
            memcpy((u8 *) D_8009F4D8->unk10[1], right + room, size - room);
        } else {
            memcpy(RING_AT(sound, 1), left, room);
            memcpy((u8 *) D_8009F4D8->unk10[1], left + room, size - room);
        }
    }
    D_8009F4D8->unk4 += size;
}

/* ADPCM blocks from ones without their second byte (the flags). */
void func_8008731C(u8 *dst, u8 *src, u32 size) {
    u32 i;

    for (i = 0; i < size; i += 15) {
        *dst++ = *src++;
        *dst++ = 0;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
}

/* A chunk of sound in blocks of 15 bytes. */
void func_80087430(UnkStruct_800879DC *chunk) {
    u8 *left;
    u8 *right;
    u32 size;
    u32 blocks;
    u32 room;
    u32 ahead;

    size = (SWAP32(chunk->unk4) - 0x10) >> 1;
    size = size / 15 * 15;
    left = (u8 *) (chunk + 2);
    right = left + size;
    blocks = size / 15 * 16;
    do {
        ahead = D_8009F4D8->unk4 - 0x3C00;
    } while (D_8009F4D8->unk0 - ahead < blocks);
    room = (0x3C00 - D_8009F4D8->unk4 % 0x3C00) / 16 * 15;
    if (room >= size) {
        func_8008731C(&D_8009F4D8->unk10[0][D_8009F4D8->unk4 % 0x3C00], left, size);
        func_8008731C(&D_8009F4D8->unk10[1][D_8009F4D8->unk4 % 0x3C00], right, size);
    } else {
        func_8008731C(&D_8009F4D8->unk10[0][D_8009F4D8->unk4 % 0x3C00], left, room);
        func_8008731C(D_8009F4D8->unk10[0], left + room, size - room);
        func_8008731C(&D_8009F4D8->unk10[1][D_8009F4D8->unk4 % 0x3C00], right, room);
        func_8008731C(D_8009F4D8->unk10[1], right + room, size - room);
    }
    D_8009F4D8->unk4 += blocks;
}

void func_80087688(void) {
    u32 i;

    SwEnterCriticalSection();
    D_8009F4D8->unk0 = 0;
    D_8009F4D8->unk4 = 0;
    D_8009F4D8->unkC = 0;
    for (i = 0; i < 4; i++) {
        D_8009F4D8->unk7B2C[i] = 0;
    }
    D_8009F4D8->unk7B3C = 1;
    D_8009F4D8->unk7B24 = 0;
    SwExitCriticalSection();
}

void func_800876EC(void) {
    D_8009F4D8->unk8 = 0;
    SpuSetKey(0, D_8009F4D8->unk7B64 | D_8009F4D8->unk7B68);
    SpuSetReverbVoice(D_8009F4D8->unk7B6C, D_8009F4D8->unk7B64);
    SpuSetReverbVoice(D_8009F4D8->unk7B70, D_8009F4D8->unk7B68);
}

/* Ends the sound and puts the callbacks back. */
void func_80087750(void) {
    SwEnterCriticalSection();
    func_800876EC();
    SpuSetIRQ(0);
    SpuSetIRQCallback(D_8009F4D8->unk7B14);
    SwExitCriticalSection();
    while (D_8009F4D8->unk7B48 != 0) {
    }
    SwEnterCriticalSection();
    SpuSetTransferCallback(D_8009F4D8->unk7B18);
    D_8009F4D8->unk7B20 = 0;
    if (D_8009F4D8->unk7B1C != 0) {
        VSyncCallback(D_8009F4D8->unk7B10);
    }
    D_8009F4D8->unk7B24 = 0;
    SwExitCriticalSection();
    func_80087688();
}

/* The size of a channel's buffer in the SPU. */
s32 func_80087814(void) {
    return 4 * 0x300;
}

s32 func_8008781C(void) {
    return sizeof(UnkStruct_8009F4D8);
}

s32 func_80087824(UnkStruct_8009F4D8 *sound, s32 left, u32 leftAddr, s32 right, u32 rightAddr, s32 pitch, s32 vsync) {
    u32 i;

    if (sound != NULL && leftAddr != 0 && rightAddr != 0 && left != 0 && right != 0) {
        D_8009F4D8 = sound;
        func_8001E4C0(sound, 0, sizeof(UnkStruct_8009F4D8));
        for (i = 0; i < 0x300; i += 16) {
            D_8009F4D8->unk7810[i + 1] = 2;
        }
        D_8009F4D8->unk7B3C = 1;
        D_8009F4D8->unk7B58 = 0;
        D_8009F4D8->unk7B5C[0] = leftAddr;
        D_8009F4D8->unk7B5C[1] = rightAddr;
        D_8009F4D8->unk7B64 = left;
        D_8009F4D8->unk7B68 = right;
        D_8009F4D8->unk7B7C = pitch;
        func_80086C74(D_8009F4D8->unk7B64, D_8009F4D8->unk7B5C[0], pitch);
        func_80086C74(D_8009F4D8->unk7B68, D_8009F4D8->unk7B5C[1], pitch);
        SwEnterCriticalSection();
        D_8009F4D8->unk7B14 = SpuSetIRQCallback(NULL);
        D_8009F4D8->unk7B18 = SpuSetTransferCallback(func_80086950);
        D_8009F4D8->unk7B1C = vsync;
        if (vsync != 0) {
            D_8009F4D8->unk7B10 = VSyncCallback(func_80086D74);
        } else {
            D_8009F4D8->unk7B10 = NULL;
        }
        SwExitCriticalSection();
        return 1;
    }
    return 0;
}

void *func_8008799C(s32 size) {
    return func_80017EBC(size, 2);
}

void func_800879BC(void *block) {
    func_800181D4(block);
}

#ifdef NON_MATCHING
/* 1 differing words (us 1, eu 1, de 1): the frames' count from its copy */
/* Plays the file being read, from `size` bytes on, till its end (1) or a
   button (0). */
s32 func_800879DC(s32 x, s32 y, s32 first) {
    s32 size;
    u32 frames;
    s32 finished;
    UnkStruct_800879DC *chunk;
    u32 pad0;
    u32 pad1;
    u32 tag;
    u32 length;
    u32 frame;
    u32 time;

    size = first;
    func_80089404(&size);
    frames = 0;
    finished = 1;
    while (1) {
        pad0 = func_8001EF8C(0) & 0x40080000;
        pad1 = func_8001EF8C(1) & 0x40080000;
        if (((pad0 & ~D_8009F958) != 0 || (pad1 & ~D_8009F95C) != 0) && frames >= 4) {
            if ((pad0 & ~D_8009F958 & 0x80000) || (pad1 & ~D_8009F95C & 0x80000)) {
                D_8009F4E0 = 1;
            }
            finished = 0;
            break;
        }
        D_8009F958 = pad0;
        D_8009F95C = pad1;
        size = sizeof(UnkStruct_800879DC);
        chunk = func_80089404(&size);
        if (chunk == NULL || size == 0) {
            break;
        }
        tag = SWAP32(chunk->unk0);
        length = SWAP32(chunk->unk4);
        if (D_8009F4DC & 1) {
            if (length >= 0x424C) {
                size = 4;
                goto next;
            }
        } else if (length >= 0x4400) {
            goto bad;
        }
        size = length;
        chunk = func_80089404(&size);
        if (chunk == NULL || size == 0) {
            break;
        }
        switch (tag) {
            case TAG_VLC0:
                func_80089A40((u16 *) (chunk + 1));
                break;
            case TAG_AD10_UPPER:
            case TAG_AD11_UPPER:
            case TAG_AD10:
            case TAG_AD11:
            case TAG_AD20:
            case TAG_AD21:
                func_80086FE4(chunk);
                break;
            case TAG_AU00:
            case TAG_AU01:
                func_80087430(chunk);
                break;
            case TAG_MDEC:
            case TAG_MDC2:
                frame = frames;
                if (frame == 1) {
                    func_80086DB4();
                }
                func_80086F1C();
                frames = frame + 1;
                time = func_80086F58(frame);
                func_8008589C(chunk, x, y);
                while (func_80086F44() < time) {
                    VSync(0);
                }
                func_80085914();
                break;
            default:
            bad:
                size = 4;
                break;
        }
    next:
        func_80089304(size);
    }
    return finished;
}
#else
INCLUDE_ASM("asm/nonmatchings/74FE0", func_800879DC);
#endif

u8 func_80087D3C(void) {
    return D_8009F504;
}

/* Frees what func_80087EA0 allocated. */
void func_80087D48(void) {
    func_80085A24();
    if (!(D_8009F4DC & 0x20)) {
        func_80085AC4(1, 0);
        func_8001C088((u8) func_800858E0(), 0);
        VSync(0);
        func_8001BFE4();
    }
    if (D_8009F4F8 != 0) {
        SpuFree(D_8009F4F8);
    }
    if (D_8009F4F4 != 0) {
        SpuFree(D_8009F4F4);
    }
    if (D_8009F4F0 != NULL) {
        func_800879BC(D_8009F4F0);
    }
    if (!(D_8009F4DC & 1) && D_8009F4EC != NULL) {
        func_800879BC(D_8009F4EC);
    }
    if (D_8009F4E8 != NULL) {
        func_800879BC(D_8009F4E8);
    }
    if (D_8009F500 != NULL) {
        func_800879BC(D_8009F500);
    }
    if (D_8009F4FC != NULL) {
        func_800879BC(D_8009F4FC);
    }
    if (D_8009F4E4 != NULL) {
        func_800879BC(D_8009F4E4);
    }
    D_8009F4E4 = NULL;
    D_8009F4E8 = NULL;
    D_8009F4EC = NULL;
    D_8009F4F0 = NULL;
    D_8009F4F4 = 0;
    D_8009F4F8 = 0;
    D_8009F4FC = NULL;
    D_8009F500 = NULL;
    D_8009F504 = 0;
}

/* Allocates what the movies need: 1, 0 when something isn't there. */
u8 func_80087EA0(s32 flags) {
    s32 clear;
    s32 size;
    s32 codes;

    if (D_8009F504 != 0) {
        return 1;
    }
    D_8009F4E0 = 0;
    D_8009F958 = func_8001EF8C(0) & 0x40080000;
    D_8009F95C = func_8001EF8C(1) & 0x40080000;
    D_8009F960 = 0x400;
    D_8009F964 = 0x800;
    if (flags & 0x20) {
        clear = 0;
    } else {
        clear = 1;
    }
    D_8009F968 = !(flags & 1) ? 200 : 39;
    if (clear) {
        SetDispMask(0);
        SetVideoMode(VIDEO_MODE);
    }
    CD_initvol();
    if (flags & 1) {
        size = 0xF6C0;
        flags |= 0x10;
    } else {
        flags |= 4;
        size = 0x22D00;
    }
    D_8009F4DC = flags;
    D_8009F4E4 = func_8008799C(size);
    if (D_8009F4E4 == NULL) {
        goto fail;
    }
    D_8009F4FC = func_8008799C(sizeof(UnkStruct_8009F51C));
    if (D_8009F4FC == NULL) {
        goto fail;
    }
    D_8009F500 = func_8008799C(sizeof(UnkStruct_8009F520));
    if (D_8009F500 == NULL) {
        goto fail;
    }
    func_80089A88(D_8009F4FC, D_8009F500, NULL);
    if (flags & 8) {
        func_800859D8(0);
    } else if (flags & 0x10) {
        func_800859D8(1);
    } else if (flags & 4) {
        func_800859B0();
    }
    D_8009F4E8 = func_8008799C(func_80085A1C());
    if (D_8009F4E8 == NULL) {
        goto fail;
    }
    codes = 0x10000;
    if (D_8009F4DC & 1) {
        codes = 0x6DE0;
    }
    if (func_80085C4C(D_8009F4E8, (u32 *) D_8009F4E4, (u32 *) (D_8009F4E4 + codes), (u32 *) (D_8009F4E4 + codes * 2), 1, clear, 0) == 0) {
        goto fail;
    }
    if (!(flags & 1)) {
        D_8009F4EC = func_8008799C(func_800896D4(D_8009F968, 0x4400, 1));
        if (D_8009F4EC == NULL) {
            goto fail;
        }
    } else {
        D_8009F4EC = D_8009FA48;
        func_800896D4(D_8009F968, 0x424C, 1);
    }
    D_8009F4F0 = func_8008799C(func_8008781C());
    if (D_8009F4F0 == NULL) {
        goto fail;
    }
    D_8009F4F4 = SpuMalloc(func_80087814());
    if (D_8009F4F4 == 0) {
        goto fail;
    }
    D_8009F4F8 = SpuMalloc(func_80087814());
    if (D_8009F4F8 == 0) {
        goto fail;
    }
    D_8009F504 = 1;
    return 1;

fail:
    func_80087D48();
    return 0;
}

/* Plays a movie at (x, y): 1 when it played to its end. */
u8 func_80088120(char *name, s32 x, s32 y) {
    CdlFILE file;
    s32 index;
    s32 finished;
    s32 i;

    finished = 0;
    if (D_8009F504 == 0) {
        return 0;
    }
    index = func_8001D5E4(name, D_8009F238);
    if (index < 0) {
        SetDispMask(1);
        return 0;
    }
    file = D_800A6E20;
    if ((D_8009F4DC & 0x24) == 0x24) {
        /* The screen from 16 bits a pixel to 24, a line at a time. */
        RECT from;
        RECT to;
        s32 frame;
        s32 hole;
        u16 *line16;
        u8 *line24;
        s32 col;
        s32 n;
        u32 pixel;

        from.x = 0;
        from.w = 320;
        from.h = 1;
        to.x = 0;
        to.w = 480;
        to.h = 1;
        hole = D_8009F4DC & 2;
        frame = func_8001C034();
        if (frame == 0) {
            from.y = 0x100;
            to.y = 0;
        } else {
            from.y = 0;
            to.y = 0x100;
        }
        line16 = func_8008799C(320 * 2);
        if (line16 == NULL) {
            return 0;
        }
        line24 = func_8008799C(320 * 3);
        if (line24 == NULL) {
            func_800879BC(line16);
            return 0;
        }
        for (i = 0; i < 0x100; i++) {
            DrawSync(0);
            StoreImage(&from, (u32 *) line16);
            DrawSync(0);
            n = 0;
            for (col = 0; col < 320; col++) {
                if (hole != 0 && (col >= 0x20 && col < 0x120) && i > 0x30 && i <= 0xC0) {
                    line24[n++] = 0;
                    line24[n++] = 0;
                    line24[n++] = 0;
                } else {
                    pixel = line16[col];
                    line24[n++] = FROM_5(pixel & 0x1F);
                    line24[n++] = FROM_5((pixel >> 5) & 0x1F);
                    line24[n++] = FROM_5((pixel >> 10) & 0x1F);
                }
            }
            LoadImage(&to, (u32 *) line24);
            from.y++;
            to.y++;
        }
        DrawSync(0);
        func_800879BC(line24);
        func_800879BC(line16);
        func_800858F4(frame);
        func_80085900(1);
        VSync(0);
        func_80085914();
        from.x = 0;
        from.w = 480;
        from.h = 0x100;
        if (frame == 0) {
            from.y = 0;
            to.y = 0x100;
        } else {
            from.y = 0x100;
            to.y = 0;
        }
        DrawSync(0);
        MoveImage(&from, 0, to.y);
        DrawSync(0);
    }
    func_80085AC4(0, 1);
    if (func_80089700(D_8009F4EC, func_80086F30, &file, 1, 0x800) != 0) {
        if (func_80087824(D_8009F4F0, 0x400000, D_8009F4F4, 0x800000, D_8009F4F8, D_8009F964, 1) != 0) {
            func_80086F08(VIDEO_MODE);
            finished = func_800879DC(x, y, D_8009F968 * D_8009F960);
            for (i = 3; func_80086FA8() != 0 && i > 0; i--) {
                VSync(0);
            }
            func_80087750();
        }
        func_80089874();
    }
    func_8001D3A8(index);
    if ((D_8009F4DC & 0x24) == 0x24) {
        /* And back. */
        RECT from;
        RECT to;
        s32 frame;
        u16 *line16;
        u8 *line24;
        s32 row;
        s32 col;
        s32 n;
        s32 red;
        s32 green;
        s32 blue;

        from.x = 0;
        from.w = 480;
        from.h = 1;
        to.x = 0;
        to.w = 320;
        to.h = 1;
        frame = func_800858E0();
        if (frame == 0) {
            from.y = 0x100;
            to.y = 0;
        } else {
            from.y = 0;
            to.y = 0x100;
        }
        line24 = func_8008799C(320 * 3);
        if (line24 == NULL) {
            return 0;
        }
        line16 = func_8008799C(320 * 2);
        if (line16 == NULL) {
            func_800879BC(line24);
            return 0;
        }
        for (row = 0; row < 0x100; row++) {
            DrawSync(0);
            StoreImage(&from, (u32 *) line24);
            DrawSync(0);
            n = 0;
            for (col = 0; col < 320; col++) {
                red = line24[n++] >> 3;
                green = line24[n++] >> 3;
                blue = line24[n++] >> 3;
                line16[col] = (blue << 10) | (green << 5) | red;
            }
            LoadImage(&to, (u32 *) line16);
            from.y++;
            to.y++;
        }
        DrawSync(0);
        func_800879BC(line16);
        func_800879BC(line24);
        func_8001C088((u8) frame, 0);
        VSync(0);
        func_8001BFE4();
        from.x = 0;
        from.w = 320;
        from.h = 0x100;
        if (frame == 0) {
            from.y = 0;
            to.y = 0x100;
        } else {
            from.y = 0x100;
            to.y = 0;
        }
        DrawSync(0);
        MoveImage(&from, 0, to.y);
        DrawSync(0);
        VSync(0);
        func_8001C088((u8) (1 - frame), 0);
        VSync(0);
        func_8001BFE4();
    }
    return finished;
}

s32 func_800886C8(s32 a, s32 b) {
if (a < b) return a; return b;
}

/* 1 while the drive isn't ready (its lid, its motor). */
s32 func_800886E4(void) {
    u8 param[0x20];
    u8 result[0x20];

    func_8001E4C0(param, 0, sizeof(param));
    func_8001E4C0(result, 0, sizeof(result));
    if (CdControl(CdlNop, param, result) != 0) {
        if (result[0] == 0 || result[0] == 2) {
            return 0;
        }
        return 1;
    }
    CdControl(0xA, NULL, NULL); /* (CdlInit) */
    return 1;
}

/* Queues a command, and sends it when it is the only one. */
s32 func_80088770(u8 com, u8 *param, u8 *result) {
    SwEnterCriticalSection();
    D_8009F970->unk8[D_8009F970->unk40C++] = com;
    D_8009F970->unk8[D_8009F970->unk40C++] = (s32) param;
    D_8009F970->unk8[D_8009F970->unk40C++] = (s32) result;
    D_8009F970->unk40C %= 48;
    D_8009F970->unk410++;
    if (D_8009F970->unk410 == 1) {
        SwExitCriticalSection();
        while (CdControl(com, param, result) == 0) {
        }
    } else {
        SwExitCriticalSection();
    }
    return 1;
}

/* The same from a callback. */
s32 func_8008888C(u8 com, u8 *param, u8 *result) {
    D_8009F970->unk8[D_8009F970->unk40C++] = com;
    D_8009F970->unk8[D_8009F970->unk40C++] = (s32) param;
    D_8009F970->unk8[D_8009F970->unk40C++] = (s32) result;
    D_8009F970->unk40C %= 48;
    D_8009F970->unk410++;
    if (D_8009F970->unk410 == 1) {
        while (CdControlF(com, param) == 0) {
        }
    }
    return 1;
}

void func_80088974(u8 *dst, s32 sectors, CdlLOC *pos) {
    D_8009F970->unk450 = dst;
    D_8009F970->unk454 = sectors;
    func_80088770(CdlReadN, (u8 *) pos, NULL);
}

void func_800889A8(u8 *dst, s32 sectors, CdlLOC *pos) {
    D_8009F970->unk450 = dst;
    D_8009F970->unk454 = sectors;
    func_8008888C(CdlReadN, (u8 *) pos, NULL);
}

void func_800889DC(CdlLOC *start, CdlLOC *pos, s32 sectors) {
    CdIntToPos(CdPosToInt(start) + sectors, pos);
}

#ifdef NON_MATCHING
/* 147 differing words (us 147, eu 147, de 147): D_8009F508 by $gp, which only the object that defines it can (74FE0 is several objects: func_80085C4C reaches it by its address), and the file's register */
/* CdReadyCallback's: a sector. */
void func_80088A1C(u8 intr, u8 *result) {
    CdlLOC header[8]; /* (3 words of it used) */
    UnkStruct_8009F974 *file;
    s32 sector;
    s32 i;
    s32 sectors;
    s32 left;
    u32 end;

    if (intr != 1) {
        D_8009F970->unk424++;
        return;
    }
    if (D_8009F970->unk424 >= 2) {
        return;
    }
    D_8009F970->unk424 = 0;
    if (D_8009F970->unk414 != 2 || D_8009F970->unk0 == 0) {
        return;
    }
    if (D_8009F508 != 0) {
        i = 0;
        while (*D_8009F50C & 0x1000000) {
            i++;
            if (i == 0x10001) {
                break;
            }
        }
    }
    if (!((s32) D_8009F970->unk4 & 3)) {
        CdGetSector(header, 3);
        CdDataSync(0);
        sector = CdPosToInt(header);
        func_800889DC(&D_8009F970->unk430->unkC.pos, &D_8009F970->unk430->unk24, D_8009F970->unk430->unk8);
        if (CdPosToInt(&D_8009F970->unk430->unk24) != sector) {
            CdGetSector(D_8009F970->unk4, 0x200);
            CdDataSync(0);
            CdGetSector(D_8009F970->unk458, 0x46);
            CdDataSync(0);
            func_800889DC(&D_8009F970->unk430->unkC.pos, &D_8009F970->unk430->unk24, D_8009F970->unk430->unk8);
            D_8009F970->unk428++;
            D_8009F970->unk418 = 2;
            D_8009F970->unk414 = 1;
            func_8008888C(CdlSeekL, (u8 *) &D_8009F970->unk430->unk24, NULL);
            func_800889A8(D_8009F970->unk4, D_8009F970->unk0, &D_8009F970->unk430->unk24);
            return;
        }
        CdGetSector(D_8009F970->unk4, 0x200);
        CdDataSync(0);
        CdGetSector(D_8009F970->unk458, 0x46);
        CdDataSync(0);
        D_8009F970->unk4 += 0x800;
        D_8009F970->unk0--;
        D_8009F970->unk430->unk8++;
        D_8009F970->unk448++;
        if (D_8009F970->unk0 != 0) {
            return;
        }
        file = D_8009F970->unk430;
        sector = D_8009F970->unk0;
        left = file->unk0 - (file->unk8 + sector);
        end = D_8009F970->unk448 + sector;
        sectors = func_800886C8(func_800886C8(D_8009F970->unk440 + D_8009F980 - end, D_8009F980 - end % D_8009F980), left);
        if (sectors != 0) {
            if (D_8009F970->unk4 == D_8009F970->unk430->unk30 + D_8009F980 * 0x800) {
                D_8009F970->unk4 = D_8009F970->unk430->unk30;
            }
            D_8009F970->unk0 = sectors;
        } else {
            D_8009F970->unk0 = 0;
            D_8009F970->unk414 = 0;
        }
    } else {
        D_8009F970->unk414 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/74FE0", func_80088A1C);
#endif

/* CdSyncCallback's: a command is done; the next. */
void func_80088D74(u8 intr, u8 *unused) {
    u8 com;
    u8 *param;
    u8 *result;

    if (intr != 2) {
        D_8009F970->unk424++;
        return;
    }
    if (D_8009F970->unk424 >= 2) {
        return;
    }
    D_8009F970->unk424 = 0;
    if (D_8009F970->unk41C == 0 || D_8009F970->unk410 == 0) {
        return;
    }
    if (D_8009F970->unk418 != 0) {
        D_8009F970->unk418--;
        if (D_8009F970->unk418 == 0) {
            D_8009F970->unk4 = D_8009F970->unk450;
            D_8009F970->unk0 = D_8009F970->unk454;
            D_8009F970->unk414 = 2;
        }
    }
    D_8009F970->unk410--;
    D_8009F970->unk408 += 3;
    D_8009F970->unk408 %= 48;
    if (D_8009F970->unk410 != 0) {
        com = D_8009F970->unk8[D_8009F970->unk408];
        param = (u8 *) D_8009F970->unk8[D_8009F970->unk408 + 1];
        result = (u8 *) D_8009F970->unk8[D_8009F970->unk408 + 2];
        while (CdControlF(com, param) == 0) {
        }
    }
}

/* The next file: 0, or why not (unk43C). */
s32 func_80088F00(void) {
    s32 state;

    state = D_8009F970->unk43C;
    if (state != 0) {
        return state;
    }
    if (D_8009F970->unk434 < D_8009F970->unk438) {
        D_8009F970->unk430 = &D_8009F974[D_8009F970->unk434];
        if (D_8009F970->unk42C == NULL) {
            D_8009F970->unk42C = D_8009F970->unk430;
        }
        D_8009F970->unk430->unk0 = (D_8009F970->unk430->unkC.size + 0x7FF) >> 11;
        D_8009F970->unk430->unk4 = 0;
        D_8009F970->unk430->unk8 = 0;
        D_8009F970->unk430->unk28 = 0;
        if (D_8009F970->unk434 == 0) {
            D_8009F970->unk444 = 0;
            D_8009F970->unk440 = 0;
            D_8009F970->unk448 = 0;
            D_8009F970->unk44C = 0;
        }
        D_8009F970->unk434++;
        D_8009F970->unk430->unk34 = 0;
        D_8009F970->unk430->unk2C = D_8009F978;
        D_8009F970->unk430->unk30 = D_8009F97C;
        D_8009F970->unk43C = 0;
    } else {
        D_8009F970->unk43C = 2;
    }
    return D_8009F970->unk43C;
}

/* Reads on: again from where it was after errors, or into the space the
   ring has when idle. */
void func_80089018(void) {
    u8 mode;
    s32 left;
    s32 sectors;
    UnkStruct_8009F974 *file;
    u8 *dst;

    if (D_8009F970->unk424 >= 2) {
        if (D_8009F970->unk570 != NULL) {
            D_8009F970->unk570();
        }
        SwEnterCriticalSection();
        D_8009F970->unk410 = 0;
        D_8009F970->unk408 = 0;
        D_8009F970->unk40C = 0;
        D_8009F970->unk41C = 0;
        CdSyncCallback(NULL);
        CdReadyCallback(NULL);
        SwExitCriticalSection();
        CdControl(CdlStop, NULL, NULL);
        while (func_800886E4() != 0) {
        }
        mode = CdlModeSpeed | CdlModeSize1;
        CdControlB(CdlSetmode, &mode, NULL);
        SwEnterCriticalSection();
        CdSyncCallback(func_80088D74);
        CdReadyCallback(func_80088A1C);
        D_8009F970->unk41C = 1;
        D_8009F970->unk414 = 1;
        D_8009F970->unk424 = 0;
        SwExitCriticalSection();
        if (D_8009F970->unk414 != 0 && D_8009F970->unk0 != 0) {
            func_800889DC(&D_8009F970->unk430->unkC.pos, &D_8009F970->unk430->unk24, D_8009F970->unk430->unk8);
            D_8009F970->unk418 = 2;
            if (func_80088770(CdlSeekL, (u8 *) &D_8009F970->unk430->unk24, NULL) == 0) {
                D_8009F970->unk43C = 1;
                return;
            }
            sectors = D_8009F970->unk0;
            func_80088974(D_8009F970->unk4, sectors, &D_8009F970->unk430->unk24);
        } else {
            D_8009F970->unk414 = 0;
        }
    }
    if (D_8009F970->unk414 == 0) {
        left = D_8009F970->unk430->unk0 - D_8009F970->unk430->unk8;
        if (left == 0) {
            func_80088F00();
        }
        sectors = func_800886C8(func_800886C8(D_8009F970->unk440 + D_8009F980 - D_8009F970->unk448, D_8009F980 - D_8009F970->unk448 % D_8009F980), left);
        if (sectors != 0) {
            func_800889DC(&D_8009F970->unk430->unkC.pos, &D_8009F970->unk430->unk24, D_8009F970->unk430->unk8);
            D_8009F970->unk44C = D_8009F970->unk448 + sectors;
            D_8009F970->unk418 = 2;
            if (func_80088770(CdlSeekL, (u8 *) &D_8009F970->unk430->unk24, NULL) == 0) {
                D_8009F970->unk43C = 1;
                return;
            }
            file = D_8009F970->unk430;
            dst = file->unk30 + (D_8009F970->unk448 + file->unk34) % D_8009F980 * 0x800;
            D_8009F970->unk414 = 1;
            func_80088974(dst, sectors, &D_8009F970->unk430->unk24);
        }
    }
}

/* Done with the next `size` bytes. */
void func_80089304(s32 size) {
    UnkStruct_8009F974 *file;
    s32 used;
    u32 sectors;
    s32 left;

    file = D_8009F970->unk42C;
    used = D_8009F970->unk444;
    file->unk4 += size;
    left = 0x800 - used;
    if (size < left) {
        D_8009F970->unk444 += size;
    } else {
        size -= left;
        D_8009F970->unk444 = size & 0x7FF;
        sectors = ((u32) size >> 11) + 1;
        D_8009F970->unk440 += sectors;
    }
    func_80089018();
    if (D_8009F970->unk42C->unk4 == D_8009F970->unk42C->unkC.size && D_8009F970->unk430 != D_8009F970->unk42C) {
        if (D_8009F970->unk444 != 0) {
            D_8009F970->unk440++;
        }
        D_8009F970->unk44C = 0;
        D_8009F970->unk42C = D_8009F970->unk430;
        D_8009F970->unk444 = D_8009F970->unk42C->unk28;
    }
}

/* The next `*size` bytes of the file (fewer at its end: *size changes),
   once they have been read; NULL when they can't be. */
void *func_80089404(s32 *size) {
    u32 waits;
    u32 tries;
    s32 ready;
    u8 *data;
    s32 last;
    u32 left;

    waits = 0;
    *size = func_800886C8(D_8009F970->unk42C->unkC.size - D_8009F970->unk42C->unk4, *size);
    tries = 0;
    ready = D_8009F970->unk448 * 0x800 - (D_8009F970->unk440 * 0x800 + D_8009F970->unk444);
    while (1) {
        ready = D_8009F970->unk448 * 0x800 - (D_8009F970->unk440 * 0x800 + D_8009F970->unk444);
        if (ready < 0) {
            ready = 0;
        }
        if (ready >= *size) {
            break;
        }
        if (D_8009F970->unk43C != 0) {
            return NULL;
        }
        waits++;
        if (waits > 4000000) {
            D_8009F970->unk424 += 2;
        }
        if (D_8009F970->unk414 == 0 || D_8009F970->unk424 >= 2) {
            tries++;
            if (tries >= 3) {
                return NULL;
            }
            waits = 0;
            func_80089018();
        }
    }
    last = D_8009F980 - 1;
    left = (last - D_8009F970->unk440 % D_8009F980) * 0x800 + (0x800 - D_8009F970->unk444);
    data = D_8009F970->unk42C->unk30 + ((D_8009F970->unk440 + D_8009F970->unk42C->unk34) % D_8009F980 * 0x800 + D_8009F970->unk444);
    if (left < *size) {
        memcpy(data - D_8009F980 * 0x800, data, left);
        data -= D_8009F980 * 0x800;
    }
    return data;
}

/* The CD-ROM's callbacks: ours, or those before. */
void func_800895E4(s32 on) {
    u8 mode;

    if (on != 0) {
        CdSync(0, NULL);
        mode = CdlModeSpeed | CdlModeSize1;
        CdControlB(CdlSetmode, &mode, NULL);
        SwEnterCriticalSection();
        D_8009F970->unk410 = 0;
        D_8009F970->unk408 = 0;
        D_8009F970->unk40C = 0;
        D_8009F510 = CdSyncCallback(func_80088D74);
        D_8009F514 = CdReadyCallback(func_80088A1C);
        D_8009F970->unk420 = 1;
        D_8009F970->unk41C = 1;
    } else {
        SwEnterCriticalSection();
        D_8009F970->unk41C = 0;
        D_8009F970->unk410 = 0;
        D_8009F970->unk408 = 0;
        D_8009F970->unk40C = 0;
        if (D_8009F970->unk420 != 0) {
            CdSyncCallback(D_8009F510);
            CdReadyCallback(D_8009F514);
            D_8009F510 = NULL;
            D_8009F514 = NULL;
            D_8009F970->unk420 = 0;
        }
    }
    SwExitCriticalSection();
}

/* The size of a reader: `sectors` of ring, `spare` bytes before it, for
   `files` files. */
s32 func_800896D4(s32 sectors, s32 spare, s32 files) {
    s32 size;

    D_8009F980 = sectors;
    D_8009F984 = spare;
    D_8009F988 = files;
    size = sectors * 0x800 + sizeof(UnkStruct_8009F970);
    return spare + size + files * sizeof(UnkStruct_8009F974);
}

s32 func_80089700(UnkStruct_8009F970 *reader, void (*failed)(void), CdlFILE *files, u32 n, s32 arg4) {
    u32 i;
    s32 size;

    size = D_8009F980 * 0x800 + sizeof(UnkStruct_8009F970);
    func_8001E4C0(reader, 0, D_8009F984 + size + D_8009F988 * sizeof(UnkStruct_8009F974));
    D_8009F970 = reader;
    D_8009F974 = (UnkStruct_8009F974 *) (reader + 1);
    reader->unk570 = failed;
    reader->unk414 = 0;
    reader->unk418 = 0;
    reader->unk41C = 0;
    reader->unk43C = 0;
    reader->unk434 = 0;
    reader->unk430 = NULL;
    reader->unk42C = NULL;
    reader->unk440 = 0;
    reader->unk448 = 0;
    reader->unk44C = 0;
    D_8009F978 = (u8 *) (D_8009F974 + D_8009F988);
    D_8009F97C = D_8009F978 + D_8009F984;
    for (i = 0; i < n; i++) {
        D_8009F974[i].unkC = files[i];
    }
    D_8009F970->unk438 = n;
    D_8009F970->unk424 = 0;
    D_8009F970->unk428 = 0;
    D_8009F970->unk574 = CdDataCallback(NULL);
    D_8009F970->unk578 = CdReadCallback(NULL);
    func_80088F00();
    func_800895E4(1);
    return 1;
}

void func_80089874(void) {
    if (D_8009F970->unk420 != 0) {
        CdDataCallback(D_8009F970->unk574);
        CdReadCallback(D_8009F970->unk578);
        func_800895E4(0);
    }
}

void func_800898C8(void) {
    func_800898E8();
}

void func_800898E8(void) {
    if (D_8009F518 != NULL) {
        func_800181D4(D_8009F518);
        D_8009F518 = NULL;
    }
}

/* The text with the number `id`, NULL if there is none. */
char *func_80089914(u16 id) {
    char *text;
    UnkStruct_80089914 *texts;
    UnkStruct_800899A4 *entries;
    UnkStruct_800899A4 *entry;
    s32 first;
    s32 last;
    s32 mid;
    s32 diff;

    text = NULL;
    if (D_8009F518 != NULL) {
        first = 0;
        texts = (UnkStruct_80089914 *) D_8009F518->unk0;
        entries = texts->unk4;
        last = texts->unk2 - 1;
        while (1) {
            mid = (first + last) / 2;
            entry = &entries[mid];
            diff = id - entry->unk0;
            if (diff < 0) {
                last = mid - 1;
            } else {
                first = mid + 1;
            }
            if (diff == 0) {
                break;
            }
            if (last < first) {
                return text;
            }
        }
        text = (char *) entries + entry->unk2;
    }
    return text;
}

/* The loader of the chunks tagged 0x43747273 ("Ctrs"): the texts. */
void func_800899A4(UnkStruct_80019C38 *entry) {
    s32 failed;
#if VERSION_EU
    s32 language; /* 1 English, 3 French (de's is 2) */
#endif

    failed = 0;
#if VERSION_EU
    language = 3;
    if (D_800A0188_eu == 4) {
        language = 1;
    }
    if (entry->unk1C != language) {
#elif VERSION_DE
    if (entry->unk1C != 2) {
#else
    if (entry->unk1C != 1) {
#endif
        func_800181D4(entry);
        return;
    }
    if (D_8009F518 != NULL) {
        func_800181D4(D_8009F518);
    }
    D_8009F518 = entry;
    if (((UnkStruct_80089914 *) entry->unk0)->unk0 != 1) {
        failed = 1;
    }
    if (failed) {
        func_800181D4(entry);
        D_8009F518 = NULL;
    }
}

/* The run and level of each code from a "VLC0" chunk, or ours. */
void func_80089A40(u16 *values) {
    if (values != NULL) {
        func_80089A88(D_8009F51C, D_8009F520, values);
    } else {
        func_80089A88(D_8009F51C, D_8009F520, D_8009C560);
    }
}

/* Makes the codes' tables. */
s32 func_80089A88(UnkStruct_8009F51C *codes, UnkStruct_8009F520 *codes2, u16 *values) {
    s32 i;
    u8 *lengths;
    u16 *runs;

    D_8009F51C = codes;
    D_8009F520 = codes2;
    if (codes == NULL || codes2 == NULL) {
        return -1;
    }
    if (values == NULL) {
        values = D_8009C560;
    }
    lengths = codes->unk0;
    runs = codes->unk2000;
    for (i = 0; i < 96; i++) {
        s32 j;
        s32 n;
        s32 length;
        s32 code;
        u16 value;

        value = *values++;
        length = (u8) D_8009C1E0[i * 2];
        n = 1 << (13 - length);
        code = D_8009C1E0[i * 2 + 1] >> 3;
        for (j = 0; j < n; j++) {
            lengths[code | j] = length;
            runs[code | j] = value;
        }
    }
    lengths = codes2->unk0;
    runs = codes2->unk200;
    for (i = 0; i < 128; i++) {
        s32 j;
        s32 n;
        s32 length;
        s32 code;
        u16 value;

        value = *values++;
        length = (u8) D_8009C360[i * 2];
        n = 1 << (9 - length);
        code = D_8009C360[i * 2 + 1] >> 7;
        for (j = 0; j < n; j++) {
            lengths[code | j] = length;
            runs[code | j] = value;
        }
    }
    return 0;
}

/* Drops n bits: `count` of a halfword's have been used. */
#define SKIP_BITS(n, next) \
    bits <<= (n); \
    count += (n); \
    if (count & 16) { \
        count &= 15; \
        next = *in++; \
        next <<= count; \
        bits |= next; \
    } else { \
        count &= 15; \
    }

/* A picture's coded data to the MDEC's run-level codes. */
s32 func_80089BBC(u16 *in, u16 *out) {
    s32 count = 0;
    u8 *lengths = D_8009F51C->unk0;
    u8 *lengths2 = D_8009F520->unk0;
    u16 *runs = D_8009F51C->unk2000;
    u16 *runs2 = D_8009F520->unk200;
    u32 scale;
    u32 bits;
    u32 value;
    u32 run;
    u8 *length;

    *out++ = in[0];
    *out++ = in[1];
    scale = in[2] << 10;
    bits = in[4] << 16 | in[5];
    in += 6;

block:
    value = bits >> 22;
    if (value == 0x1FF) {
        goto end;
    }
    SKIP_BITS(10, run)
    value |= scale;
    *out++ = value;

next:
    value = bits >> 19;
    if (value < 0x20) {
        SKIP_BITS(8, value)
        value = bits >> 23;
        length = &lengths2[value];
        /* fake: the entry's address in `run`, which the original's register has */
        run = (u32) &runs2[value];
        run = *(u16 *) run;
    } else {
        length = &lengths[value];
        run = (u32) &runs[value];
        run = *(u16 *) run;
    }
    SKIP_BITS(*length, value)
    if (run == 0x7C1F) {
        goto escape;
    }
    *out++ = run;
    if (run != 0xFE00) {
        goto next;
    }
    goto block;

escape:
    value = bits >> 16;
    *out++ = value;
    value = *in++;
    bits <<= 16;
    value <<= count;
    bits |= value;
    goto next;

end:
    for (bits = 64; bits != 0; bits--) {
        *out++ = 0xFE00;
    }
    return 0;
}

void func_80089D44(char *name, s32 flags, s32 x, s32 y, s32 w, s32 h) {
    u8 opened;

    opened = 0;
    if (func_80087D3C() == 0) {
        if (func_80087EA0(flags) == 0) {
            return;
        }
        opened = 1;
    }
#if !VERSION_US
    if (!(flags & 0x20)) {
        y += 8;
    }
#endif
    func_80088120(name, x, y);
    if (opened) {
        func_80087D48();
    }
}
