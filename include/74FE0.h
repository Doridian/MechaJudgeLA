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

/* A file being read (D_8009F974). */
typedef struct UnkStruct_8009F974 {
    s32 unk0; /* its sectors */
    volatile s32 unk4; /* the bytes used */
    volatile s32 unk8; /* the sectors read */
    CdlFILE unkC;
    CdlLOC unk24; /* where to read next */
    s32 unk28;
    u8 *unk2C; /* the ring's spare (a chunk that wraps is copied there) */
    u8 *unk30; /* the ring */
    s32 unk34;
} UnkStruct_8009F974;
SIZE_CHECK(UnkStruct_8009F974, 0x38);

/* The files' reader (D_8009F970), D_8009F980 sectors of ring after it. */
typedef struct UnkStruct_8009F970 {
    volatile s32 unk0; /* how many sectors to read */
    u8 *volatile unk4; /* where to */
    volatile s32 unk8[0x100]; /* the queue of commands (48 words of it used): each is
                        the command, its parameter and its result's place */
    volatile u32 unk408; /* the queue's first */
    volatile u32 unk40C; /* its end */
    volatile s32 unk410; /* how many commands are in it */
    volatile s32 unk414; /* 0: idle, 1: starting, 2: reading */
    volatile s32 unk418; /* commands until it reads */
    volatile s32 unk41C; /* 1: the queue runs */
    s32 unk420; /* 1: the CD-ROM's callbacks are ours */
    volatile u32 unk424; /* errors in a row */
    volatile s32 unk428; /* reads begun again */
    UnkStruct_8009F974 *unk42C; /* the file used */
    UnkStruct_8009F974 *unk430; /* the file read */
    u32 unk434; /* the next file */
    u32 unk438; /* how many files */
    s32 unk43C; /* 1: failed, 2: no more files */
    volatile u32 unk440; /* sectors used */
    volatile s32 unk444; /* bytes used of the next */
    volatile u32 unk448; /* sectors read */
    volatile s32 unk44C;
    u8 *unk450; /* unk4 and unk0 of the read that is starting */
    s32 unk454;
    u8 unk458[0x118]; /* the rest of a raw sector */
    void (*unk570)(void); /* run when the reading fails */
    void (*unk574)(void); /* the callbacks before: CdDataCallback's, */
    CdlCB unk578; /* CdReadCallback's */
} UnkStruct_8009F970;
SIZE_CHECK(UnkStruct_8009F970, 0x57C);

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

/* The codes by their first 13 bits (those above 0x1F of them)... */
typedef struct UnkStruct_8009F51C {
    u8 unk0[0x2000]; /* the length */
    u16 unk2000[0x2000]; /* the run and level */
} UnkStruct_8009F51C;
SIZE_CHECK(UnkStruct_8009F51C, 0x6000);

/* ... and by the 9 bits after 8 zeros. */
typedef struct UnkStruct_8009F520 {
    u8 unk0[0x200];
    u16 unk200[0x200];
} UnkStruct_8009F520;
SIZE_CHECK(UnkStruct_8009F520, 0x600);

/* A text of an UnkStruct_80089914. */
typedef struct UnkStruct_800899A4 {
    u16 unk0; /* its number: they are sorted by it */
    u16 unk2; /* where it is, from the first UnkStruct_800899A4 */
} UnkStruct_800899A4;
SIZE_CHECK(UnkStruct_800899A4, 4);

/* The game's texts (a "Ctrs" chunk). */
typedef struct UnkStruct_80089914 {
    u16 unk0; /* 1 */
    u16 unk2; /* how many */
    UnkStruct_800899A4 unk4[1]; /* (unk2 of them) */
} UnkStruct_80089914;
SIZE_CHECK(UnkStruct_80089914, 8);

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
void func_800861E4(UnkStruct_800861E4 *picture, u8 dither, s32 x, s32 y);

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
s32 func_800886C8(s32 a, s32 b);
s32 func_800886E4(void);
s32 func_80088770(u8 com, u8 *param, u8 *result);
s32 func_8008888C(u8 com, u8 *param, u8 *result);
void func_80088974(u8 *dst, s32 sectors, CdlLOC *pos);
void func_800889A8(u8 *dst, s32 sectors, CdlLOC *pos);
void func_800889DC(CdlLOC *start, CdlLOC *pos, s32 sectors);
void func_80088A1C(u8 intr, u8 *result);
void func_80088D74(u8 intr, u8 *result);
s32 func_80088F00(void);
void func_80089018(void);
void func_80089304(s32 size);
void *func_80089404(s32 *size);
void func_800895E4(s32 on);
s32 func_800896D4(s32 sectors, s32 spare, s32 files);
s32 func_80089700(UnkStruct_8009F970 *reader, void (*failed)(void), CdlFILE *files, u32 n, s32 arg4);
void func_80089874(void);
void func_800898C8(void);
void func_800898E8(void);
char *func_80089914(u16 id);
void func_800899A4(UnkStruct_80019C38 *entry);
void func_80089A40(u16 *values);
s32 func_80089A88(UnkStruct_8009F51C *codes, UnkStruct_8009F520 *codes2, u16 *values);
s32 func_80089BBC(u32 *data, u32 *codes);
/* Plays a movie at (x, y); the size isn't used (670C4 gives it). */
void func_80089D44(char *name, s32 flags, s32 x, s32 y, s32 w, s32 h);

#endif /* OBJ_74FE0_H */
