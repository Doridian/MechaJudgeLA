#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libc.h"
#include "psyq/libcd.h"
#include "78EC8.h"
#include "4214.h"
#include "74FE0.h"
#include "3803C.h"
#include "A16C.h"
#include "CA7C.h"
#include "EB18.h"

s32 D_8009F508 = 0; /* 1: wait for the frames' DMA before reading a sector (func_80088A1C) */
volatile u32 *D_8009F50C = &DMA1_CHCR;
CdlCB D_8009F510 = NULL;
CdlCB D_8009F514 = NULL;
UnkStruct_80019C38 *D_8009F518 = NULL;
UnkStruct_8009F51C *D_8009F51C = NULL;
UnkStruct_8009F520 *D_8009F520 = NULL;

static UnkStruct_8009F970 *D_8009F970;
static UnkStruct_8009F974 *D_8009F974; /* the files */
static u8 *D_8009F978;
static u8 *D_8009F97C;
static s32 D_8009F980; /* the ring's sectors */
static s32 D_8009F984; /* the spare bytes before it */
static s32 D_8009F988; /* how many files */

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
    D_8009F970->unk8[D_8009F970->unk40C++] = (intptr_t) param;
    D_8009F970->unk8[D_8009F970->unk40C++] = (intptr_t) result;
    D_8009F970->unk40C %= 48;
    D_8009F970->unk410++;
    if (D_8009F970->unk410 == 1) {
        SwExitCriticalSection();
        while (CdControl(com, param, result) == 0) {
            port_idle_disc();
        }
    } else {
        SwExitCriticalSection();
    }
    return 1;
}

/* The same from a callback. */
s32 func_8008888C(u8 com, u8 *param, u8 *result) {
    D_8009F970->unk8[D_8009F970->unk40C++] = com;
    D_8009F970->unk8[D_8009F970->unk40C++] = (intptr_t) param;
    D_8009F970->unk8[D_8009F970->unk40C++] = (intptr_t) result;
    D_8009F970->unk40C %= 48;
    D_8009F970->unk410++;
    if (D_8009F970->unk410 == 1) {
        while (CdControlF(com, param) == 0) {
            port_idle_disc();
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

/* CdReadyCallback's: a sector. */
void func_80088A1C(u8 intr, u8 *result) {
    CdlLOC header[8]; /* (3 words of it used) */
    UnkStruct_8009F974 *file;
    s32 sector;
    s32 i;
    s32 sectors;
    s32 left;
    s32 done;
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
    if (!((intptr_t) D_8009F970->unk4 & 3)) {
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
        done = file->unk8;
        end = D_8009F970->unk448 + sector;
        left = file->unk0 - (done + sector);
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
            port_idle_disc();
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
            port_idle_disc();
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
        port_idle_disc();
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
#ifdef TARGET_PC
        run = runs2[value];
#else
        run = (u32) &runs2[value];
        run = *(u16 *) run;
#endif
    } else {
        length = &lengths[value];
#ifdef TARGET_PC
        run = runs[value];
#else
        run = (u32) &runs[value];
        run = *(u16 *) run;
#endif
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
