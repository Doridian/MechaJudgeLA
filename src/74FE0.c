#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libc.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "psyq/libsnd.h"
#include "74FE0.h"
#include "78EC8.h"
#include "356F8.h"
#include "3803C.h"
#include "4214.h"
#include "A16C.h"
#include "A874.h"
#include "CA7C.h"
#include "EB18.h"

/* The buttons that leave a movie out: START (and those after it) or X. */
#ifdef TARGET_PC
#include "port_controls.h"
#define SKIP_BUTTONS(port) ((func_8001EF8C(port) | port_controls_skip(port)) & 0x40080000)
#else
#define SKIP_BUTTONS(port) (func_8001EF8C(port) & 0x40080000)
#endif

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

UnkStruct_8009F4BC *D_8009F4BC = NULL;
s32 D_8009F4C0 = 1; /* DecDCTin's mode: 1 for 24 bits a pixel, 2 for 16 */
s32 D_8009F4C4 = 0; /* 1: 24 bits dithered to 15 as they are loaded */
s32 D_8009F4C8 = 3; /* halfwords to two pixels: 3 or 2 */
s32 D_8009F4CC = 2;
u32 D_8009F4D0 = 0; /* the largest frame's codes */
u8 D_8009F4D4 = 0; /* 1: func_80085F1C has made its tables */
volatile UnkStruct_8009F4D8 *D_8009F4D8 = NULL;
s32 D_8009F4DC = 0; /* func_80087EA0's flags: 1 small, 2 a hole, 4 24-bit, 8 the MDEC's 15-bit, 0x10 dithered, 0x20 keep the screen */
u8 D_8009F4E0 = 0; /* 1: the movie was ended with 0x80000 (skip the rest) */
u8 *D_8009F4E4 = NULL; /* the codes and pixels: func_80085C4C's */
UnkStruct_8009F4BC *D_8009F4E8 = NULL;
UnkStruct_8009F970 *D_8009F4EC = NULL;
UnkStruct_8009F4D8 *D_8009F4F0 = NULL;
u32 D_8009F4F4 = 0; /* the SPU's buffers */
u32 D_8009F4F8 = 0;
UnkStruct_8009F51C *D_8009F4FC = NULL;
UnkStruct_8009F520 *D_8009F500 = NULL;
u8 D_8009F504 = 0; /* 1: func_80087EA0 has allocated them */

static UnkStruct_8009F51C *D_8009F948; /* the coefficients' codes (func_80089A88) */
static UnkStruct_8009F520 *D_8009F94C;
static u32 *D_8009F950; /* a slice */
static u32 *D_8009F954; /* a frame's codes */
static u32 D_8009F958; /* the two pads' buttons that end a movie */
static u32 D_8009F95C;
static s32 D_8009F960; /* bytes to read at first of each sector of ring */
static s32 D_8009F964; /* the sound's pitch */
static s32 D_8009F968; /* the ring's sectors */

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

/* A frame, its slices loaded by func_80085074. */
void func_80085228(UnkStruct_800879DC *chunk, s32 x, s32 y) {
    UnkStruct_80085630 *picture;
    u32 tag;
    u32 w;
    u32 h;
    u32 *data;
    u32 size;
    u32 i;
    u32 left;
    u32 wide;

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
        left = (u32) (x * D_8009F4C8) >> 1;
        wide = (u32) (w * D_8009F4C8) >> 1;
        D_8009F4BC->unk0[0].x = left;
        D_8009F4BC->unk0[0].y = y;
        D_8009F4BC->unk0[0].w = wide;
        D_8009F4BC->unk0[0].h = h;
        D_8009F4BC->unk0[1].x = left;
        D_8009F4BC->unk0[1].y = y + 0x100;
        D_8009F4BC->unk0[1].w = wide;
        D_8009F4BC->unk0[1].h = h;
        D_8009F4BC->unk1C.x = left;
        D_8009F4BC->unk1C.y = y;
        D_8009F4BC->unk1C.w = D_8009F4C8 * 8;
        D_8009F4BC->unk1C.h = h;
        D_8009F4BC->unk10 = 0;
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
    return SIZES_OF(UnkStruct_8009F4BC);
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
        port_idle();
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
    D_8009F948 = ALLOC(UnkStruct_8009F51C, 2);
    D_8009F94C = ALLOC(UnkStruct_8009F520, 2);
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
    do {
        if (dither) {
            func_800859D8(1);
        } else {
            func_800859D8(0);
        }
        if (D_8009F9C4 != 0) {
            codes = ALLOC(UnkStruct_8009F51C, 2);
            if (codes == NULL) {
                break;
            }
            codes2 = ALLOC(UnkStruct_8009F520, 2);
            if (codes2 == NULL) {
                break;
            }
            func_80089A88(codes, codes2, NULL);
        } else {
            codes = D_8009F948;
            codes2 = D_8009F94C;
        }
        D_8009F4BC = ALLOC(UnkStruct_8009F4BC, D_8009F9C4 != 0 ? 2 : 3);
        if (D_8009F4BC == NULL) {
            break;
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
                break;
            }
            D_8009F4BC->unk24 = func_80017EBC(0x3000, 2);
            if (D_8009F4BC->unk24 == NULL) {
                break;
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
        left = (u32) (x * D_8009F4C8) / 2;
        w = (u32) (picture->unk0 * D_8009F4C8) / 2;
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
            port_idle();
            i++;
        }
        if (i != 200000) {
            done = 1;
        }
    } while (0);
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
    attr.volume.left = voice == D_8009F4D8->unk7B64 ? port_movie_volume(func_800452C8()) * 0x7F : 0;
    attr.volume.right = voice == D_8009F4D8->unk7B68 ? port_movie_volume(func_800452C8()) * 0x7F : 0;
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
                port_idle();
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
    ((UnkStruct_8009F4D8 *) ((sound)->unk4 % 0x3C00 + (uintptr_t) (sound)))->unk10[channel]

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
#ifdef TARGET_PC
    while (D_8009F4D8->unk0 - (D_8009F4D8->unk4 - 0x3C00) < size) {
        port_idle();
    }
#endif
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
#ifdef TARGET_PC
    while (D_8009F4D8->unk0 - (D_8009F4D8->unk4 - 0x3C00) < blocks) {
        port_idle();
    }
#endif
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
        port_idle();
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
    return SIZES_OF(UnkStruct_8009F4D8);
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

/* (for SIZES_OF's) */
#ifdef TARGET_PC
#define ALLOC_READER(sizes) port_alloc_sizes(sizes, 2)
#else
#define ALLOC_READER(sizes) func_8008799C(sizes)
#endif

void func_800879BC(void *block) {
    func_800181D4(block);
}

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
        pad0 = SKIP_BUTTONS(0);
        pad1 = SKIP_BUTTONS(1);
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
                    func_80086F1C();
                } else {
                    func_80086F1C();
                }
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

u8 func_80087D3C(void) {
    return D_8009F504;
}

/* Frees what func_80087EA0 allocated. */
void func_80087D48(void) {
#ifdef TARGET_PC
    static UnkStruct_8009F4BC none;
#endif

    func_80085A24();
    if (!(D_8009F4DC & 0x20)) {
#ifdef TARGET_PC
        /* (func_80085A24 has just made it NULL: the original writes to and
           reads from the kernel's RAM at 0) */
        D_8009F4BC = &none;
#endif
        func_80085AC4(1, 0);
        func_8001C088((u8) func_800858E0(), 0);
#ifdef TARGET_PC
        D_8009F4BC = NULL;
#endif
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
    D_8009F958 = SKIP_BUTTONS(0);
    D_8009F95C = SKIP_BUTTONS(1);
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
    D_8009F4E8 = ALLOC_READER(func_80085A1C());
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
#ifdef TARGET_PC
        D_8009F4EC = port_alloc(func_800896D4(D_8009F968, 0x4400, 1),
                                0x4400 + D_8009F968 * 0x800 + PSX_SIZEOF(UnkStruct_8009F970) + PSX_SIZEOF(UnkStruct_8009F974), 2);
#else
        D_8009F4EC = func_8008799C(func_800896D4(D_8009F968, 0x4400, 1));
#endif
        if (D_8009F4EC == NULL) {
            goto fail;
        }
    } else {
        D_8009F4EC = D_8009FA48;
        func_800896D4(D_8009F968, 0x424C, 1);
    }
    D_8009F4F0 = ALLOC_READER(func_8008781C());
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
