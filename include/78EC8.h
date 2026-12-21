/* 78EC8: what the movies (74FE0) stand on: the reader of files off the
   disc, the pictures' variable-length codes, and the player's entry
   (func_80089D44); and the game's texts.  What other objects use of it
   (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_78EC8_H
#define OBJ_78EC8_H

#include "common.h"
#include "psyq/libcd.h"
#include "A16C.h"

/* A file being read (D_8009F974). */
typedef struct UnkStruct_8009F974 {
    volatile s32 unk0; /* its sectors */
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
    volatile intptr_t unk8[0x100]; /* the queue of commands (48 words of it used): each is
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

/* 1: func_80088A1C waits for the frames' DMA before it reads a sector
   (74FE0 sets it for 24 bits a pixel). */
extern s32 D_8009F508;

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
s32 func_80089BBC(u16 *in, u16 *out);
/* Plays a movie at (x, y); the size isn't used (670C4 gives it). */
void func_80089D44(char *name, s32 flags, s32 x, s32 y, s32 w, s32 h);

#endif /* OBJ_78EC8_H */
