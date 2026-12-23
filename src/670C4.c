/* 670C4 (0x800768C4): main, what it starts and ends, and the screen of
   registers a crash shows. */
#include "670C4.h"
#include "13B14.h"
#include "A16C.h"
#include "14FA8.h"
#include "190BC.h"
#include "4214.h"
#include "67EB8.h"
#include "78EC8.h"
#include "A874.h"
#include "CA7C.h"
#include "EB18.h"
#include "356F8.h"
#include "psyq/libapi.h"
#include "psyq/libc.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#ifdef TARGET_PC
#include "port_controls.h"
#endif

/* The exceptions' vector: kernel RAM. */
#define EXCEPTION_VECTOR (( u32 *) 0x80)

/* The heap Psy-Q's crt0 leaves (libsn's snmain). */
extern u32 *D_8009EA04;
extern u32 D_8009EA08;
extern u8 D_8009F4E0; /* 74FE0's */
extern u32 D_80076A0C[8]; /* in .text, after func_800768C4 */

/* .sdata: what Psy-Q's crt0 reads (libsn's snmain) */
u32 _ramsize = 0x200000;
u32 _stacksize = 0x4000;
#if VERSION_EU
s8 D_800A0188_eu = 4; /* the language: 4 English, 3 French; an entry of D_8009C09C_eu while it is chosen */
#endif

/* .data */

/* Where files are looked for, as CA7C's D_8009AA78: the disc's root, then
   the PC's directory. */
UnkStruct_8009AA78 D_8009B298 = {
    { 1, 2, 0, 0, 0, 0, 0, 0 },
    { "\\", "", NULL, NULL, NULL, NULL, NULL, NULL },
    2,
};
UnkStruct_8009AABC D_8009B2DC = {
    { &D_8009B298, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    1,
};
char D_8009B300[20] = "m3A";
#if VERSION_EU
/* The languages, chosen from when the game starts: where each one's flag
   is, for func_80083280, and what D_800A0188_eu is for it. */
u8 D_8009C09C_eu[2][5] = {
    { 160, 75, 124, 20, 4 },
    { 160, 162, 144, 20, 3 },
};
#endif
/* The segments (func_800770A8) of 0 to F. */
u8 D_8009B314[16] = {
    0x3F, 0x18, 0x76, 0x7C, 0x59, 0x6D, 0x6F, 0x38, 0x7F, 0x7D, 0x7B, 0x4F, 0x27, 0x5E, 0x67, 0x63,
};

/* .sbss: the options, kept over a mission (main) */
static s32 D_8009F850;
static s32 D_8009F854;
static s32 D_8009F858;
static s32 D_8009F85C;
static s32 D_8009F860;
static s32 D_8009F864;
static s8 D_8009F868;
static s8 D_8009F869;

/* Commons */
s32 D_800A6E38[8];
s32 D_800A6E58[32]; /* (but libspu's .bss begins 0x48 bytes on: what the handler saves overwrites it) */
s32 D_8009F9A8; /* D_8009FA94's unk10 after a mission: 0 or 3 */

/* The exceptions' handler, which the vector jumps to (func_80077340), and
   the vector as it was: handwritten asm in the original.  It saves the
   registers in D_800A6E38 and D_800A6E58, and any exception but an
   interrupt, a syscall or a break shows them (func_800773D8). */
#ifndef TARGET_PC
INCLUDE_ASM("asm/nonmatchings/670C4", func_800768C4);

INCLUDE_ASM("asm/nonmatchings/670C4", D_80076A0C);
#endif

#if VERSION_EU
/* What of a UnkStruct_80019C38 the data follows here. */
#ifdef TARGET_PC
#define HEADER_SIZE sizeof(UnkStruct_80019C38)
#else
#define HEADER_SIZE ((u32) &((UnkStruct_80019C38 *) 0)->unk30)
#endif

/* A file of sounds, as a chunk; NULL if there is none. */
UnkStruct_80019C38 *func_80077110_eu(char *name, u32 tag) {
    char path[40];
    void *data = NULL;
    s32 size;
    UnkStruct_80019C38 *chunk;

    sprintf(path, "%s%s", D_8009F3D8, name);
    func_8001E110(path, D_8009F238, &data, &size, 0);
    chunk = NULL;
    if (data != NULL) {
        chunk = ALLOC_SIZES(size + HEADER_SIZE, size + 0x30, 2);
        if (chunk != NULL) {
#ifdef TARGET_PC
            chunk->unk0 = (UnkStruct_80019CA0 *) (chunk + 1);
            chunk->host = NULL;
#else
            chunk->unk0 = (UnkStruct_80019CA0 *) &chunk->unk30;
#endif
            chunk->unk18 = tag;
            chunk->unk1C = 1;
#ifdef TARGET_PC
            func_8001E318(chunk->unk0, data, size);
#else
            func_8001E318(&chunk->unk30, data, size);
#endif
        }
        func_800181D4(data);
    }
    return chunk;
}

/* The buttons that choose a language: up, down, and two that take it. */
#define BUTTONS 0x40580000
#endif

#if defined(TARGET_PC) && VERSION_EU
/* (the mouse over a language: English above the picture's middle, French below) */
static PORT_UNCOUNTED void language_mouse(void) {
    s32 player, y;

    for (player = 0; player < 2; player++) {
        if (port_controls_over(player, &y) && D_800A0188_eu != (y >= 128)) {
            D_800A0188_eu = y >= 128;
            func_80046C84(0x46, NULL);
        }
    }
}
#endif

s32 main(void) {
#if VERSION_EU
    u32 held[2];
#endif
    char movie[40];
    char movie2[40];
    char *credits;
    char *name;
    s32 end;
#if VERSION_EU
    UnkStruct_80019C38 *chunk;
    u32 now0;
    u32 now1;
    u32 pressed;
    s32 until;
#endif
    u8 first = 1;

    if (func_80076EB0() != 0) {
        D_8009FA94->unk28[0] = 0;
        D_8009FA94->unk28[1] = 0x10;
        D_8009FA94->unk28[2] = 0x20;
        D_8009FA94->unk28[3] = 0;
        D_8009FA94->unk28[4] = 0x10;
        D_8009FA94->unk28[5] = 0x20;
        D_8009FA94->unk8C = 0;
        D_8009FA94->unk90 = 0;
        D_8009FA94->unk94 = 0;
        D_8009FA94->unk8 = 1;
        D_8009FA94->unk98 = 1;
        D_8009FA94->unk4C = 0;
        func_8007BFCC(0, 0);
        func_8007BFCC(1, 0);
        D_8009F9A8 = D_8009FA94->unk10 = 3;
        func_80077050();
        func_8001B2C8(200, 0x200);
        D_8009F3E5 = 0;
#if VERSION_EU
        D_800A0188_eu = 1;
#endif
        D_8009F3F0 = 0x14;
        func_80025370();
        func_8007F9CC();
        func_8007F8BC();
        func_8007FA88();
        func_8007F8E0();
        end = D_8009FA2C + 1500;
        while (D_8009FA2C < end || func_8007F8CC() == 0) {
#ifdef TARGET_PC
            /* (the memory cards are looked at meanwhile; a button that skips a
               movie skips the rest) */
            if (port_fast_loads && ((func_8001EF8C(0) | func_8001EF8C(1)) & 0x40080000)) {
                end = 0;
            }
#endif
            func_80080B08();
            port_idle();
        }
        func_8007FACC();
        func_8007FA48();
        func_80089D44("Ea_logo.fsv", 4, 0, 0, 320, 240);
#if VERSION_EU
        if (D_800A0188_eu != 3 && D_800A0188_eu != 4) {
            held[0] = func_8001EF8C(0) & BUTTONS;
            held[1] = func_8001EF8C(1) & BUTTONS;
            chunk = func_80077110_eu("xlatbank.spx", 0x43736864);
            if (chunk != NULL) {
                func_80023930(chunk);
            }
            chunk = func_80077110_eu("xlatbank.vkh", 0x43766B68);
            if (chunk != NULL) {
                func_80023930(chunk);
            }
            chunk = func_80077110_eu("xlatbank.vkb", 0x43766B62);
            if (chunk != NULL) {
                func_80023930(chunk);
            }
            D_8009F3F0 = 0x13;
            func_80025370();
            while (D_8009FA3C != 0) {
                port_idle();
            }
            while (func_8002385C() == 0) {
            }
            func_80047690(1);
            D_800A0188_eu = 0;
            for (;;) {
                now0 = func_8001EF8C(0) & BUTTONS;
                now1 = func_8001EF8C(1) & BUTTONS;
                pressed = (now0 & ~held[0]) | (now1 & ~held[1]);
                held[0] = now0;
                held[1] = now1;
#ifdef TARGET_PC
                language_mouse();
#endif
                if (pressed & 0x40080000) {
                    D_800A0188_eu = D_8009C09C_eu[D_800A0188_eu][4];
                    func_80046C84(0x48, NULL);
                    break;
                }
                if (pressed & 0x100000) {
                    if (--D_800A0188_eu < 0) {
                        D_800A0188_eu = 1;
                    }
                    func_80046C84(0x46, NULL);
                }
                if (pressed & 0x400000) {
                    if (++D_800A0188_eu > 1) {
                        D_800A0188_eu = 0;
                    }
                    func_80046C84(0x46, NULL);
                }
                func_800462D0();
                func_8002549C(0xFFFF);
                func_80083280(D_8009C09C_eu[D_800A0188_eu][0], D_8009C09C_eu[D_800A0188_eu][1],
                              D_8009C09C_eu[D_800A0188_eu][2], D_8009C09C_eu[D_800A0188_eu][3]);
                func_8001B4A8(1);
            }
            while (D_8009FA3C != 0) {
                port_idle();
            }
            until = D_8009FA2C + 50;
            while (D_8009FA2C < until) {
                port_idle();
            }
            func_80047690(0);
            func_80023BF8();
        }
        if (D_800A0188_eu == 3) {
            D_8009F3D0 = "MoviesF\\";
            D_8009F3D8 = "CWF\\";
            D_8009F3E0 = "PAF\\";
        }
#endif
        sprintf(movie, "%s%s", D_8009F3D0, "Intro.wve");
        func_80089D44(movie, 4, 0, 24, 320, 192);
        func_8001B448();
        func_80077088();
#if VERSION_EU
        func_800780C0(D_800A0188_eu);
#elif VERSION_DE
        func_800780C0(1);
#else
        func_800780C0(0);
#endif
        for (;;) {
            if (first) {
                func_800287F4("FE.mis", 1);
                strcat(D_8009B300, ".mis");
                first = 0;
            } else {
                D_8009F850 = D_8009FA94->unk28[0];
                D_8009F854 = D_8009FA94->unk28[1];
                D_8009F858 = D_8009FA94->unk28[2];
                D_8009F85C = D_8009FA94->unk28[3];
                D_8009F860 = D_8009FA94->unk28[4];
                D_8009F864 = D_8009FA94->unk28[5];
                D_8009F868 = D_8009FA94->unk8;
                D_8009F869 = D_8009FA94->unk98;
                func_800287F4(D_8009B300, 0);
                D_8009FA94->unk28[0] = D_8009F850;
                D_8009FA94->unk28[1] = D_8009F854;
                D_8009FA94->unk28[2] = D_8009F858;
                D_8009FA94->unk28[3] = D_8009F85C;
                D_8009FA94->unk28[4] = D_8009F860;
                D_8009FA94->unk28[5] = D_8009F864;
                D_8009FA94->unk8 = D_8009F868;
                D_8009FA94->unk98 = D_8009F869;
                if (D_8009FA94->unk4C == 10 && D_8009FA94->unk5C == 1 && D_8009FA94->unkC == 1) {
                    D_8009FA94->unk10 = 0;
                }
                D_8009F9A8 = D_8009FA94->unk10;
                switch (D_8009FA94->unk10) {
                case 0:
                    if (D_8009F3EC != NULL) {
                        strcpy(D_8009B300, D_8009F3EC);
                        strcat(D_8009B300, ".mis");
                        D_8009F9A8 = 3;
                        D_8009F3EC = NULL;
                        D_8009F3F0 = 5;
                    } else {
                        D_8009F3F0 = 1;
                        first = 1;
                    }
                    break;
                case 3:
                    D_8009F3F0 = 1;
                    first = 1;
                    break;
                }
                if (D_8009F9A8 == 0) {
                    name = func_80083130(&credits);
                    if (name != NULL || credits != NULL) {
                        func_80077050();
                        if (name != NULL) {
                            sprintf(movie2, "%s%s", D_8009F3D0, name);
                            func_80089D44(movie2, 4, 0, 24, 320, 192);
                        }
                        if (D_8009F4E0 == 0 && credits != NULL) {
                            sprintf(movie2, "%s%s", D_8009F3D0, credits);
                            func_80089D44(movie2, 4, 0, 24, 320, 192);
                        }
                        func_80077088();
                    }
                }
            }
        }
    }
    func_80076FE0();
    return 0;
}

/* Starts everything; 1 if it could. */
u8 func_80076EB0(void) {
    s32 i;
    u8 ok = 0;

    InitHeap3(D_8009EA04, D_8009EA08 / 8 * 8);
    D_8009FA94 = ALLOC_MALLOC(UnkStruct_8009FA94, 3);
    for (i = 56; i >= 0; i--) {
        ((s32 *) D_8009FA94)[i] = 0;
    }
    D_8009FAD4 = func_8001E240(100 * sizeof(s32), 3);
    D_8009F9A4 = func_8001E240(32 * sizeof(s32), 3);
    D_8009F9F8 = func_8001E240(32 * sizeof(s32), 3);
    func_80017BE8();
    CdInit();
    if (func_8001E4E4() == 0 && func_8001BF78() == 0) {
        func_8001C088(1, 1);
        func_8001C040(0);
        func_8001C088(0, 1);
        func_8001C040(0);
        func_8001BFE4();
        func_8001D248(NULL, NULL, &D_8009B2DC);
        func_8001F0B8();
        func_8002333C();
        ok = 1;
    }
    return ok;
}

void func_80076FE0(void) {
    func_80023478();
    func_8001E2C0(D_8009FA94);
    func_8001E2C0(D_8009FAD4);
    func_8001E2C0(D_8009F9A4);
    func_8001E2C0(D_8009F9F8);
    func_8001E540();
    func_80017BA0();
}

void func_80077050(void) {
    func_80017C68(8, 0, 8, 0, 8, 0);
}

void func_80077088(void) {
    func_80017D20();
}

/* One of a digit's segments, a line. */
#define SEGMENT(bit, xa, ya, xb, yb)  \
    if (bits & (bit)) {               \
        setXY2(&line, xa, ya, xb, yb); \
        DrawPrim(&line);              \
        DrawSync(0);                  \
    }

/* A digit, 0 to F, in seven segments. */
void func_800770A8(s32 x, s32 y, s32 digit) {
    LINE_F2 line;
    u8 bits;

    bits = D_8009B314[digit];
    setLineF2(&line);
    setRGB0(&line, 0x80, 0x80, 0x80);
    DrawSync(0);
    SEGMENT(1, x, y + 1, x, y + 5);
    SEGMENT(2, x, y + 7, x, y + 12);
    SEGMENT(4, x + 1, y + 13, x + 4, y + 13);
    SEGMENT(8, x + 5, y + 7, x + 5, y + 12);
    SEGMENT(0x10, x + 5, y + 1, x + 5, y + 5);
    SEGMENT(0x20, x + 1, y, x + 4, y);
    SEGMENT(0x40, x + 1, y + 6, x + 4, y + 6);
}

/* A word, eight digits. */
void func_80077278(s32 x, s32 y, s32 value) {
    s32 shift;

    for (shift = 28; shift >= 0; shift -= 4) {
        func_800770A8(x, y, ((u32) value >> shift) & 0xF);
        x += 7;
    }
}

#ifdef TARGET_PC
/* (the port's exceptions are the host's) */
void func_800772E0(void) {
}

void func_80077340(void) {
}
#else
/* Puts the exceptions' vector back. */
void func_800772E0(void) {
    s32 i;
    u32 *src = D_80076A0C;
    u32 *dst = EXCEPTION_VECTOR;

    SwEnterCriticalSection();
    for (i = 0; i < 8; i++) {
        *dst++ = *src++;
    }
    SwExitCriticalSection();
}

/* Keeps the exceptions' vector and sets it to jump to func_800768C4. */
void func_80077340(void) {
    u32 handler;
    u32 op;
    s32 i;
    u32 *src = EXCEPTION_VECTOR;
    u32 *dst = D_80076A0C;

    SwEnterCriticalSection();
    for (i = 0; i < 8; i++) {
        *dst++ = *src++;
    }
    handler = (u32) func_800768C4;
    op = (handler >> 16) | 0x3C1A0000; /* lui $k0, %hi(handler) */
    EXCEPTION_VECTOR[0] = op;
    op = (handler & 0xFFFF) | 0x375A0000; /* ori $k0, $k0, %lo(handler) */
    EXCEPTION_VECTOR[1] = op;
    EXCEPTION_VECTOR[2] = 0x03400008; /* jr $k0 */
    EXCEPTION_VECTOR[3] = 0;
    SwExitCriticalSection();
}
#endif

/* Shows the registers func_800768C4 saved, for good. */
void func_800773D8(void) {
    DRAWENV draw[2];
    DISPENV disp[2];
    RECT rect = { 0, 0, 320, 240 };
    s32 i;
    s32 j;

    ResetCallback();
    VSyncCallback(NULL);
    ResetGraph(0);
    ClearImage(&rect, 0, 0, 0);
    SetDefDrawEnv(&draw[0], 0, 0, 320, 240);
    SetDefDispEnv(&disp[0], 0, 0, 320, 240);
    PutDispEnv(&disp[0]);
    PutDrawEnv(&draw[0]);
    SetDispMask(1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            func_80077278(i * 64 + 16, j * 16 + 16, D_800A6E58[i * 8 + j]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            func_80077278(j * 64 + 16, i * 16 + 160, D_800A6E38[i * 4 + j]);
        }
    }
    for (;;) {
    }
}

/* Shows four words and stops in the debugger. */
void func_8007757C(s32 a, s32 b, s32 c, s32 d) {
    DRAWENV draw[2];
    DISPENV disp[2];
    RECT rect = { 0, 0, 320, 240 };

    ResetCallback();
    VSyncCallback(NULL);
    ResetGraph(0);
    ClearImage(&rect, 0, 0, 0);
    SetDefDrawEnv(&draw[0], 0, 0, 320, 240);
    SetDefDispEnv(&disp[0], 0, 0, 320, 240);
    PutDispEnv(&disp[0]);
    PutDrawEnv(&draw[0]);
    SetDispMask(1);
    func_80077278(32, 32, a);
    func_80077278(32, 64, b);
    func_80077278(32, 96, c);
    func_80077278(32, 128, d);
#ifdef TARGET_PC
    __builtin_trap();
#else
    __asm__("break\t1031");
#endif
}
