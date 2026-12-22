/* 12C84: what other objects use of it (docs/DECOMPILING.md, "Headers").
   A stream (D_800A0968): sound played as it comes, through 119FC. */
#ifndef OBJ_12C84_H
#define OBJ_12C84_H

#include "common.h"
#include "356F8.h"

/* A channel of the stream, 0x24 bytes (D_800A0968's unk24). */
typedef struct UnkStruct_800A098C {
    s32 unk0; /* its voice (func_800220C4), -1 for none */
    UnkStruct_800AACC8 *unk4; /* 356F8's voice for it */
    s32 unk8; /* the volume */
    s32 unkC; /* the side, 0x40 the middle */
    u8 *unk10; /* the data to send next (func_80022D84), NULL for none */
    u32 unk14; /* its size */
    u8 unk18; /* 1: the last (func_80022B28) */
    u8 unk19[3];
    u32 unk1C; /* where the last ends in the buffers, -1 at the start */
    s32 unk20; /* where its buffers are in the SPU's memory */
} UnkStruct_800A098C;
SIZE_CHECK(UnkStruct_800A098C, 0x24);

/* D_800A0968: the stream (func_80022484 sets it up), 0x98 bytes. */
typedef struct UnkStruct_800A0968 {
    u8 unk0; /* 1 once set up */
    u8 unk1[3];
    s32 unk4; /* 1 while it plays */
    s32 unk8; /* 1 once ready to play (func_80022710) */
    s32 unkC; /* 1: to stop (func_80022654) */
    u16 unk10; /* a serial (D_8009F268), 0 when stopped */
    u8 unk12[2];
    s32 unk14; /* how many channels (key 10) */
    s32 unk18; /* the pitch: the rate against 44100 Hz, 0x1000 the same */
    u32 unk1C; /* the rate (key 1), 44100 by default */
    u32 unk20; /* the channel to send to next */
    UnkStruct_800A098C unk24[2];
    u32 unk6C; /* a buffer's size (key 2), 0x400 by default */
    u32 unk70; /* how many buffers (key 3), 5 by default */
    u32 unk74; /* how many buffers are free */
    u32 unk78; /* where the next is sent, in the buffers */
    u32 unk7C; /* where the SPU plays, in the buffers (its interrupt's address) */
    volatile s32 unk80; /* set from the SPU's interrupt */
    s32 unk84;
    s32 unk88; /* when it times out (D_8009FA2C), -1 once it has */
    s32 unk8C; /* how long it waits for, in D_8009FA2C's steps: 3.5 buffers and 10 */
    s32 unk90;
    s32 unk94;
} UnkStruct_800A0968;
SIZE_CHECK(UnkStruct_800A0968, 0x98);

s32 func_80022484(s32 first, ...);
void func_80022654(void);
u8 func_800226C8(void);
void func_800226D8(void);
void func_80022700(void);
s32 func_80022710(void);
void func_800227BC(s32 index, s32 volume, s32 side);
void func_8002283C(s32 index, s32 volume, s32 side);
s32 func_800228F4(void);
void func_80022B28(u8 *data, u32 size, s32 index, u8 last);
s32 func_80022B74(void);
void func_80022CA8(void);

#ifdef TARGET_PC
u8 *port_silence(s32 size); /* (port/psyq/libetc.c) */
#endif

#endif /* OBJ_12C84_H */
