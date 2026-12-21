/* CA7C: files read from the CD a sector at a time, behind CdReady's
   callback (func_8001C808), and the game's own malloc (func_8001E240)
   (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_CA7C_H
#define OBJ_CA7C_H

#include "common.h"
#include "psyq/libcd.h"

/* The CD controller's registers: its index/status register and its
   fourth (interrupt flags with index 1), both cleared before CdlSetmode
   (func_8001C680, func_8001C718). */
#define CD_REG0 (*(u8 *) 0x1F801800)
#define CD_REG3 (*(u8 *) 0x1F801803)
/* DMA channel 1's (MDEC out) channel control (D_8009F254). */
#define DMA1_CHCR (*(volatile u32 *) 0x1F801098)

/* A position on the disc as CA7C keeps it: copied and cleared as a word
   (func_8001C27C, func_8001C470), counted a sector on in BCD
   (func_8001C288). */
typedef union UnkStruct_8001C27C {
    CdlLOC loc;
    s32 word;
} UnkStruct_8001C27C;

/* An open file: one of D_800A6D78's four (func_8001D424 opens one). */
typedef struct UnkStruct_800A6D78 {
    volatile s32 unk0; /* 0 free; else its low byte 1 open, 2 being read, 3; 0x100 at its end */
    s32 unk4;  /* where it starts on the disc, in bytes (func_8001C588) */
    volatile s32 unk8;  /* its size */
    volatile s32 unkC;  /* where the next read starts, in bytes */
    s32 unk10; /* how it is read: 1 or 0x11 (the low 4 bits; 0x10 while func_8001DB60 reads) */
    s32 unk14;
} UnkStruct_800A6D78;
SIZE_CHECK(UnkStruct_800A6D78, 0x18);

/* The read in progress (head's data, at the load address: docs/LAYOUT.md). */
typedef struct UnkStruct_80010000 {
    volatile s32 unk0; /* 0 none, 1 seeking, 2 reading (the callbacks change it) */
    volatile s32 unk4; /* how many bytes are left */
    volatile s32 unk8; /* how many are read */
    volatile s32 unkC; /* < 0: an error */
    s32 unk10; /* the file's index in D_800A6D78 */
    /* called once the read is done: what was read, the error */
    void (*unk14)(s32, s32);
    CdlCB unk18; /* CdReadyCallback's before func_8001C808 */
    CdlCB unk1C; /* CdSyncCallback's before func_8001C614 */
    u8 *unk20;   /* where the next bytes go */
    u8 unk24;
} UnkStruct_80010000;
SIZE_CHECK(UnkStruct_80010000, 0x28);

/* A list of where files are looked for: how each is read, its
   directory (func_8001D5E4 tries them in turn). */
typedef struct UnkStruct_8009AA78 {
    s32 unk0[8];
    char *unk20[8];
    s32 unk40; /* how many */
} UnkStruct_8009AA78;
SIZE_CHECK(UnkStruct_8009AA78, 0x44);

/* The lists (D_8009F240 points to one, D_8009AABC by default). */
typedef struct UnkStruct_8009AABC {
    UnkStruct_8009AA78 *unk0[8];
    s32 unk20; /* how many */
} UnkStruct_8009AABC;
SIZE_CHECK(UnkStruct_8009AABC, 0x24);

extern UnkStruct_80010000 D_80010000;
extern s32 D_80010028; /* how many bytes func_8001E240 has given out */
extern s32 D_8001002C; /* the most at once */

extern UnkStruct_8009AA78 D_8009AA78;
extern UnkStruct_8009AABC D_8009AABC;
extern s32 D_8009F228;
extern s32 (*D_8009F22C)(void *);
extern void *(*D_8009F230)(s32, s32);
extern u8 D_8009F234;
extern s32 D_8009F238; /* (48F14's func_80059BA0 passes it to func_8001E110) */
extern char D_8009F23C[];
extern UnkStruct_8009AABC *D_8009F240;
extern s32 D_8009F244;
extern u8 D_8009F248;
extern s32 D_8009F24C;
extern s32 D_8009F250;
extern volatile u32 *D_8009F254;
extern char D_8009F258[];
extern volatile u8 D_8009FA68;
extern u8 D_800A0798[];              /* CdControl's result */
extern UnkStruct_800A6D78 D_800A6D78[4];
extern char D_800A6DD8[];
extern CdlFILE D_800A6E20;
extern u8 D_800A85C0[];              /* a sector */
extern s32 D_800A8E68[4];

void func_8001C27C(UnkStruct_8001C27C *dst, UnkStruct_8001C27C *src);
void func_8001C288(UnkStruct_8001C27C *pos);
s32 func_8001C3F8(UnkStruct_8001C27C *a, UnkStruct_8001C27C *b);
void func_8001C470(UnkStruct_8001C27C *pos);
s32 func_8001C478(s32 mode);
s32 func_8001C494(UnkStruct_8001C27C *pos, u32 offset);
s32 func_8001C588(CdlLOC *pos);
void func_8001C60C(s32 arg0, s32 arg1);
void func_8001C614(u8 intr, u8 *result);
void func_8001C680(void);
void func_8001C718(void);
void func_8001C808(u8 intr, u8 *result);
void func_8001CC6C(void);
void *func_8001CDD0(s32 size, s32 arg1);
s32 func_8001CDF0(void *block);
s32 func_8001CE10(void);
s32 func_8001CE54(s32 index, u8 *dst, s32 size, void (*done)(s32, s32));
s32 func_8001D0A0(s32 index);
s32 func_8001D130(s32 mode);
s32 func_8001D248(void *(*alloc)(s32, s32), s32 (*release)(void *), UnkStruct_8009AABC *dirs);
s32 func_8001D3A8(u32 index);
s32 func_8001D424(char *name, s32 mode, char *dir);
s32 func_8001D5E4(char *name, s32 list);
s32 func_8001D6D0(u32 index, s32 offset, s32 whence);
s32 func_8001D90C(u32 index, u8 *dst, s32 size, void (*done)(s32, s32));
s32 func_8001DB60(s32 index, u8 *dst, s32 size, void (*done)(s32, s32));
s32 func_8001DC48(s32 mode, char *name, char *dir, char *out);
void func_8001DFF0(s32 size, s32 err);
s32 func_8001E004(u32 index, u8 *dst, s32 *size);
/* (48F14's func_80059BA0: loads the file `name` into a block of its own,
   *data, NULL if none; above 0 if it did) */
s32 func_8001E110(char *name, s32 list, void **data, s32 *size, s32 arg4);
/* A block of `size` bytes from Psy-Q's malloc3 (with a word before it for
   its size), NULL if there is none; func_8001E2C0 gives it back. */
void *func_8001E240(s32 size, s32 arg1);
void func_8001E2C0(void *block);
s32 func_8001E304(void *block);

#endif /* OBJ_CA7C_H */
