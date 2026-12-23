/* 190BC: the mission file's stream: its chunks, read 0x6000 bytes at a time
   while the game runs, and the speech and music that come with them (what
   other objects use of it: docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_190BC_H
#define OBJ_190BC_H

#include "common.h"
#include "12C84.h"
#include "A16C.h"
#include "4214.h"
#include "game/object.h"

/* The chunks' tags (the four letters in the code), and the second one a
   SHOC chunk has. */
#define TAG_SWVR 0x53575652 /* "SWVR" */
#define TAG_SHOC 0x53484F43 /* "SHOC": a part of a file */
#define TAG_SHDR 0x53484452 /* "SHDR": its header */
#define TAG_SDAT 0x53444154 /* "SDAT": its data */
#define TAG_CTRL 0x4354524C /* "CTRL" */
#define TAG_VAGM 0x5641474D /* "VAGM": music */
#define TAG_VAGB 0x56414742 /* "VAGB": speech */
#define TAG_CANM 0x43414E4D /* "CANM": the pictures with it */
#define TAG_FILL 0x46494C4C /* "FILL": nothing to the buffer's end */

/* The files' kinds (their entries' unk18), as 14FA8's func_80024EC8 gives
   each to its loader. */
#define FILE_CSAC 0x43736163 /* "Csac" */
#define FILE_CBMP 0x43626D70 /* "Cbmp" */
#define FILE_CPYR 0x43707972 /* "Cpyr" */
#define FILE_CACT 0x43616374 /* "Cact" */

/* A buffer of the stream: this and 0x6000 bytes, the first of them its
   unk10. */
typedef struct UnkStruct_80028918 {
    struct UnkStruct_80028918 *unk0; /* the next */
    s32 unk4;                        /* where in the file it is from */
    s32 unk8;                        /* how far func_8002902C has gone through it */
    s32 unkC;                        /* how many of its chunks are in use (func_80029650) */
    union {
        u8 unk0[4];
        s32 unk1; /* the first chunk's tag */
    } unk10;
} UnkStruct_80028918;
SIZE_CHECK(UnkStruct_80028918, 0x14);

/* A chunk of the stream. */
typedef struct UnkStruct_80029650 {
    union {
        s32 unk0;                 /* its tag */
#ifdef TARGET_PC
        s32 unk1; /* (a chunk is 4 bytes aligned, its tag 4 bytes: how far it is into its buffer) */
#else
        UnkStruct_80028918 *unk1; /* while a VAGM or CANM chunk is in use: its buffer */
#endif
    } unk0;
    s32 unk4; /* its size, with this */
    union {
        struct {
            u8 unk0[8];
            s32 unk8;   /* TAG_SHDR or TAG_SDAT */
            u8 unkC[4]; /* the data (a SHDR: a file's entry from its unk14 on) */
        } shoc;
        struct {
            u8 unk0[4];
            s32 unk4;
            s32 unk8;
            u32 unkC;
        } ctrl;
        struct {
            u8 unk0[0xC];
            u16 unkC; /* how many there are */
            u16 unkE; /* which this is */
            u8 unk10[4]; /* the data (13B14's func_80023CA4) */
            u8 unk14[0x5F80]; /* a stream's (13B14's func_800246A8): the right channel's half, then the left's */
        } vag;
        struct {
            u8 unk0[0xE];
            u8 unkE; /* how many pictures */
            u8 unkF[3];
            u16 unk12; /* a picture's size */
            u8 unk14[0xC];
            u8 unk20[4]; /* the pictures */
        } canm;
    } unk8;
} UnkStruct_80029650;
SIZE_CHECK(UnkStruct_80029650, 0x5F9C); /* (the part known) */

/* The buffer a chunk in use is in. */
#ifdef TARGET_PC
#define CHUNK_BUFFER(chunk) ((UnkStruct_80028918 *) ((u8 *) (chunk) - (chunk)->unk0.unk1))
#define SET_CHUNK_BUFFER(chunk, buf) ((chunk)->unk0.unk1 = (u8 *) (chunk) - (u8 *) (buf))
#else
#define CHUNK_BUFFER(chunk) ((chunk)->unk0.unk1)
#define SET_CHUNK_BUFFER(chunk, buf) ((chunk)->unk0.unk1 = (buf))
#endif

void func_80029650(UnkStruct_80029650 *arg0);
void func_80029720(void);
s32 func_80029748(s32 *arg0);
/* (5A31C's func_80069D68: a sound by number.) */
void func_800298EC(s32 id);
void func_80029974(s32 id);
s32 func_80029A60(s32 id, UnkStruct_8002AD58 *actor, u8 now);
u8 func_80029BC0(void);
s32 func_80028FD4(void);
#ifdef TARGET_PC
void port_stream_fill(void);
#endif
UnkStruct_80019C38 *func_800295E8(u8 arg0);
s32 func_80029BE4(void);
void func_80029C34(void);
void func_80029DD8(void);
void func_80029E20(UnkStruct_80019C38 *entry);
void func_80029E64(void);
void func_80029EB8(void);
void func_80029F50(char *name);
void func_8002A16C(u8 arg0);
void func_8002A23C(UnkStruct_800A0968 *stream);
void func_8002A26C(void);
void func_8002A31C(UnkStruct_80029650 *arg0, s32 arg1);
UnkStruct_80029650 *func_8002A398(void);
void func_8002A408(void);
void func_8002A49C(void);
void func_8002A544(void);
u8 func_8002A58C(void);

#endif /* OBJ_190BC_H */
