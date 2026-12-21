/* 74FE0: the movies (MDEC frames, their sound through the SPU, their file
   off the disc) and the pictures decoded with the same (func_800861E4);
   what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_74FE0_H
#define OBJ_74FE0_H

#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "A16C.h"

/* A picture for the MDEC: its size, then the coded data (func_80089BBC). */
typedef struct UnkStruct_800861E4 {
    u16 unk0; /* w */
    u16 unk2; /* h */
    u32 unk4[1]; /* (and on) */
} UnkStruct_800861E4;
SIZE_CHECK(UnkStruct_800861E4, 8);

/* A chunk of a movie, its numbers big-endian: a tag, its size with this
   header, and what follows (func_800879DC passes each to its reader). */
typedef struct UnkStruct_800879DC {
    u32 unk0; /* the tag */
    u32 unk4; /* the size */
} UnkStruct_800879DC;
SIZE_CHECK(UnkStruct_800879DC, 8);

/* What a frame's chunk ("MDEC", "MDC2") has after its header. */
typedef struct UnkStruct_80085630 {
    u16 unk0; /* w, big-endian */
    u16 unk2; /* h */
    u32 unk4;
    u32 unk8[1]; /* the coded data (and on) */
} UnkStruct_80085630;
SIZE_CHECK(UnkStruct_80085630, 0xC);

/* The pictures' state (D_8009F4BC). */
typedef struct UnkStruct_8009F4BC {
    RECT unk0[2]; /* where each buffer's picture goes */
    volatile s32 unk10; /* which one is being filled */
    u8 unk14[8];
    volatile RECT unk1C; /* the slice being loaded */
    u32 *unk24; /* a slice's pixels */
    u32 *unk28[2]; /* the run-level codes of two frames */
    s32 unk30; /* which of them is being filled */
    DRAWENV unk34[2];
    DISPENV unkEC[2];
    s32 unk114; /* the buffer shown */
    s32 unk118; /* how many frames so far */
    volatile s32 unk11C; /* 1: a picture is whole */
    void (*unk120)(void); /* the callbacks before: DecDCTout's, */
    void (*unk124)(void); /* DecDCTin's, */
    void (*unk128)(void); /* DrawSync's */
    s32 unk12C; /* 1: func_80085074 loads the slices */
} UnkStruct_8009F4BC;
SIZE_CHECK(UnkStruct_8009F4BC, 0x130);

/* The sound's state (D_8009F4D8): two rings of ADPCM blocks, given to the
   SPU half a buffer (0x300 bytes) at a time. */
typedef struct UnkStruct_8009F4D8 {
    u32 unk0; /* how much was given to the SPU */
    u32 unk4; /* how much was read */
    s32 unk8; /* 1: it plays */
    s32 unkC;
    u8 unk10[2][0x3C00]; /* left and right */
    u8 unk7810[0x300]; /* silence */
    void (*unk7B10)(void); /* the callbacks before: VSync's, */
    void (*unk7B14)(void); /* the SPU's interrupt's, */
    void (*unk7B18)(void); /* its transfers' */
    s32 unk7B1C; /* 1: func_80086D74 is VSync's */
    s32 unk7B20; /* 1: the time runs */
    s32 unk7B24; /* the time, 256 to a vertical blank */
    s32 unk7B28; /* vertical blanks */
    s32 unk7B2C[4]; /* the position in each part of the SPU's buffer, 0 for silence */
    s32 unk7B3C; /* the next position */
    s32 unk7B40; /* interrupts so far */
    s32 unk7B44; /* parts given so far */
    s32 unk7B48; /* 1: the left is on its way, 2: the right */
    s32 unk7B4C; /* 1: what is on its way counts (unk0) */
    u8 *unk7B50; /* the right's */
    s32 unk7B54; /* its position */
    s32 unk7B58;
    u32 unk7B5C[2]; /* the SPU's two buffers */
    s32 unk7B64; /* the two voices, a bit each */
    s32 unk7B68;
    s32 unk7B6C; /* their reverb before */
    s32 unk7B70;
    s32 unk7B74; /* 1: 0xBB5 (30.03 frames a second?) */
    s32 unk7B78; /* not 0: nothing more to play */
    s32 unk7B7C; /* the pitch, 0x800 or not */
} UnkStruct_8009F4D8;
SIZE_CHECK(UnkStruct_8009F4D8, 0x7B80);

/* The dither's thresholds, 16 by 16 (func_80085F1C). */
typedef struct UnkStruct_800A3958 {
    u8 unk0[0x100];
} UnkStruct_800A3958;
SIZE_CHECK(UnkStruct_800A3958, 0x100);

/* 8-bit components' 5-bit ones, up to 7 more than 255. */
typedef struct UnkStruct_800A3A58 {
    u8 unk0[0x108];
} UnkStruct_800A3A58;
SIZE_CHECK(UnkStruct_800A3A58, 0x108);

/* 1: the movie was ended with a pad's 0x80000 (670C4 skips the rest). */
extern u8 D_8009F4E0;

void func_800847E0(u32 *source, u32 *destination, RECT *rect);
void func_80085074(void);
void func_80085228(UnkStruct_800879DC *chunk, s32 x, s32 y);
void func_80085630(UnkStruct_800879DC *chunk, s32 x, s32 y);
void func_8008589C(UnkStruct_800879DC *chunk, s32 x, s32 y);
s32 func_800858E0(void);
void func_800858F4(s32 arg0);
void func_80085900(s32 arg0);
void func_80085914(void);
void func_800859B0(void);
void func_800859D8(u8 dither);
s32 func_80085A1C(void);
void func_80085A24(void);
void func_80085AC4(u8 clear, u8 show);
s32 func_80085C4C(UnkStruct_8009F4BC *movie, u32 *codes0, u32 *codes1, u32 *pixels, s32 slices, s32 clear, s32 show);
void func_80085F1C(void);
void func_800860CC(void);
void func_80086134(void);
void func_80086164(void);
/* A picture, decoded and loaded at (x, y); `deep` in 15-bit colour,
   dithered. */
s32 func_800861E4(UnkStruct_800861E4 *picture, u8 dither, s32 x, s32 y);

s32 func_800867B0(u32 pos);
void func_8008684C(u8 *blocks, s32 pos, s32 channel);
void func_80086950(void);
u8 *func_800869D8(u32 size);
u8 *func_80086A4C(u32 size);
void func_80086AC0(void);
void func_80086C74(s32 voice, u32 addr, s32 pitch);
void func_80086D74(void);
void func_80086DB4(void);
void func_80086F08(s32 arg0);
void func_80086F1C(void);
void func_80086F30(void);
s32 func_80086F44(void);
s32 func_80086F58(u32 n);
u32 func_80086FA8(void);
void func_80086FE4(UnkStruct_800879DC *chunk);
void func_8008731C(u8 *dst, u8 *src, u32 size);
void func_80087430(UnkStruct_800879DC *chunk);
void func_80087688(void);
void func_800876EC(void);
void func_80087750(void);
s32 func_80087814(void);
s32 func_8008781C(void);
s32 func_80087824(UnkStruct_8009F4D8 *sound, s32 left, u32 leftAddr, s32 right, u32 rightAddr, s32 pitch, s32 vsync);
void *func_8008799C(s32 size);
void func_800879BC(void *block);
s32 func_800879DC(s32 x, s32 y, s32 size);
u8 func_80087D3C(void);
void func_80087D48(void);
u8 func_80087EA0(s32 flags);
u8 func_80088120(char *name, s32 x, s32 y);

#endif /* OBJ_74FE0_H */
