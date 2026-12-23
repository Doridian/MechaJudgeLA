#include "common.h"
#include "EB18.h"
#include "4214.h"
#include "A874.h"
#include "game/player.h"
#include "psyq/libapi.h"
#include "psyq/libc.h"
#include "psyq/libcard.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libpad.h"
#ifdef TARGET_PC
#include "port_controls.h"
#endif

/* .data */

/* 3803C's colours (nothing here uses them: CA7C's data is before them). */
u16 D_8009AAE0[0x14] = {
    0x0000, 0x7E10, 0x2BEA, 0x421F, 0x4210, 0x7C00, 0x03E0, 0x211F, 0x7FFF, 0x7FE0,
    0x7C1F, 0x03FF, 0x6200, 0x5014, 0x0294, 0x3638, 0x331F, 0x7FFF, 0x7FFF, 0x7FFF,
};

/* The memory card's (func_80020820). */
/* fake: an array under the pointer's name.  GCC puts a pointer in .sdata,
   and the original has this in .data, where of what is 8 bytes or less only
   an array goes whose size isn't written; but the code isn't an array's.
   (It may be another file's, but no object's C there would do better.) */
#if defined(TARGET_PC) || defined(M2CTX) || defined(PERMUTER)
UnkStruct_8009AB08 *D_8009AB08 = NULL;
#else
UnkStruct_8009AB08 *D_8009AB08_array[] __asm__("D_8009AB08") = { NULL };
#endif

/* func_800210D0's Shift-JIS: the digits and the letters, then the
   others, from the space to '/', ':' to '@', '[' to '`' and '{' to '~' */
UnkStruct_8009AB0C D_8009AB0C[3] = {
    { 0x824F, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' },
};
u16 D_8009AB18[33] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166,
    0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C, 0x8144, 0x815E,
    0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197,
    0x816D, 0x818F, 0x816E, 0x814F, 0x8151, 0x8165,
    0x816F, 0x8162, 0x8170, 0x8150,
};

/* Commons */
UnkStruct_800A6FF8 D_800A6FF8[2];
UnkStruct_800A78F0 D_800A78F0[2];
UnkStruct_800AAC50 D_800AAC50[2];
void (*D_8009F99C)(void); /* called each vertical blank (func_8001EFF8) */
s32 D_8009F9CC; /* 0 and 1 in turn, each vertical blank */
u8 D_8009FA20; /* 1 while func_8001EFF8 is the VSync callback */
s32 D_8009FAD8;

/* Copies `count` bytes, by words when all three are multiples of 4, by
   halves when of 2, else by bytes. */
void *func_8001E318(void *dst, void *src, u32 count) {
    if (!((uintptr_t) dst & 3) && !((uintptr_t) src & 3) && !(count & 3)) {
        s32 *d = dst;
        s32 *s = src;
        s32 a, b, c, e;

        count >>= 2;
        while (count >= 8) {
            a = s[0];
            b = s[1];
            c = s[2];
            e = s[3];
            d[0] = a;
            d[1] = b;
            d[2] = c;
            d[3] = e;
            a = s[4];
            b = s[5];
            c = s[6];
            e = s[7];
            d[4] = a;
            d[5] = b;
            d[6] = c;
            d[7] = e;
            d += 8;
            s += 8;
            count -= 8;
        }
        while (count != 0) {
            *d++ = *s++;
            count--;
        }
        return dst;
    }
    if (!((uintptr_t) dst & 1) && !((uintptr_t) src & 1) && !(count & 1)) {
        s16 *d = dst;
        s16 *s = src;

        count >>= 1;
        while (count != 0) {
            *d++ = *s++;
            count--;
        }
    } else {
        u8 *d = dst;
        u8 *s = src;

        while (count != 0) {
            *d++ = *s++;
            count--;
        }
    }
    return dst;
}

/* Copies `count` bytes, from the end when the two overlap that way. */
u8 *func_8001E44C(u8 *dst, u8 *src, s32 count) {
    u8 *to;
    u8 *from;

    to = dst;
    if (src < dst && dst < src + count) {
        to = dst + count;
        from = src + count;
        while (count != 0) {
            *--to = *--from;
            count--;
        }
        return dst;
    }
    while (count != 0) {
        *to++ = *src++;
        count--;
    }
    return dst;
}

/* Fills `count` bytes with `value`. */
void *func_8001E4C0(void *dst, s32 value, u32 count) {
    u8 *d = dst;

    while (count != 0) {
        *d++ = value;
        count--;
    }
    return dst;
}

s32 func_8001E4E4(void) {
    u32 port;

    ResetCallback();
    InitGeom();
    func_800200A8();
    D_8009FAD8 = 0;
    func_8001E87C();
    D_8009FA20 = 0;
    for (port = 0; port < 2; port++) {
        func_8001E588(port);
    }
    return 0;
}

s32 func_8001E540(void) {
    func_800200F0();
    func_8001E910();
    if (D_8009FA20 != 0) {
        func_8001F158();
    }
    StopCallback();
    return 0;
}

void func_8001E588(u32 port) {
    UnkStruct_800AAC50 *map;

    if (port < 2) {
        map = &D_800AAC50[port];
        map->unk0[0] = 0x100000;
        map->unk0[1] = 0x400000;
        map->unk0[2] = 0x800000;
        map->unk0[3] = 0x200000;
        map->unk0[4] = 0x80000000;
        map->unk0[5] = 0x40000000;
        map->unk0[6] = 0x20000000;
        map->unk0[7] = 0x10000000;
        map->unk0[8] = 0x8000000;
        map->unk0[9] = 0x4000000;
        map->unk0[10] = 0x1000000;
        map->unk0[11] = 0x2000000;
        map->unk0[12] = 0x10000;
        map->unk0[13] = 0x80000;
    }
}

u32 func_8001E620(u32 port) {
    u32 pressed;
    u32 result;
    UnkStruct_800AAC50 *map;

    pressed = func_8001EF8C(port);
    result = 0;
    if (port < 2) {
        map = &D_800AAC50[port];
        result = ((pressed & map->unk0[0]) != 0) << 30;
        if (pressed & map->unk0[1]) {
            result |= 0x80000000;
        }
        if (pressed & map->unk0[2]) {
            result |= 0x10000000;
        }
        if (pressed & map->unk0[3]) {
            result |= 0x20000000;
        }
        if (pressed & map->unk0[4]) {
            result |= 0x08000000;
        }
        if (pressed & map->unk0[6]) {
            result |= 0x02000000;
        }
        if (pressed & map->unk0[5]) {
            result |= 0x04000000;
        }
        if (pressed & map->unk0[7]) {
            result |= 0x01000000;
        }
        if (pressed & map->unk0[13]) {
            result |= 0x00080000;
        }
        if (pressed & map->unk0[12]) {
            result |= 0x00040000;
        }
        if (pressed & map->unk0[8]) {
            result |= 0x00800000;
        }
        if (pressed & map->unk0[9]) {
            result |= 0x00400000;
        }
        if (pressed & map->unk0[11]) {
            result |= 0x00200000;
        }
        if (pressed & map->unk0[10]) {
            result |= 0x00100000;
        }
    }
    return result;
}

/* An analog controller's stick (`stick` 1: the right one): 0 if the
   controller isn't one (func_8001EF34). */
s32 func_8001E7B8(s32 *x, s32 *y, s32 port, s32 stick) {
    if (func_8001EF34(port) != 7) {
        return 0;
    }
    if (stick == 1) {
        *x = D_800A78F0[port].unk4;
        *y = D_800A78F0[port].unk5;
    } else {
        *x = D_800A78F0[port].unk6;
        *y = D_800A78F0[port].unk7;
    }
    return 1;
}

void func_8001E87C(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        D_800A6FF8[i].unk0 = i << 4;
        D_800A6FF8[i].unk1 = 0;
        D_800A6FF8[i].unk16 = 0;
        D_800A6FF8[i].unk17 = 1;
        for (j = 0; j < 2; j++) {
            D_800A6FF8[i].unk2[j] = 0;
        }
        for (j = 0; j < 2; j++) {
            D_800A6FF8[i].unk8[j] = 0;
        }
    }
    PadInitDirect((u8 *) &D_800A78F0[0], (u8 *) &D_800A78F0[1]);
    func_80089E00();
}


void func_8001E910(void) {
    func_80089E20();
}

void func_8001E930(UnkStruct_80047088 *player, s32 on) {
    func_8001E9AC(player != NULL ? player->unkAC->unkC1 : 0, on);
}

void func_8001E96C(s32 port, s32 on) {
    s32 clamped;

    if (port >= 0) {
        if (port < 2) {
            clamped = port;
        } else {
            clamped = 1;
        }
    } else {
        clamped = 0;
    }
    func_8001E9AC(clamped, on);
}

void func_8001E9AC(s32 port, s32 on) {
    UnkStruct_800A6FF8 *act;
    s32 motor;

    act = &D_800A6FF8[port];
    if (!act->unk17 || (motor = act->unk4[0]) == 0xFF) {
        return;
    }
    if (on) {
        act->unk2[motor] = 1;
        act->unk8[0] = D_8009FA2C + 300;
    } else {
        act->unk2[motor] = 0;
        act->unk8[0] = 0;
    }
}

void func_8001EA20(UnkStruct_80047088 *player, s32 level) {
    func_8001EA5C(player != NULL ? player->unkAC->unkC1 : 0, level);
}

void func_8001EA5C(s32 port, s32 level) {
    UnkStruct_800A6FF8 *act;
    s32 motor;
    s32 v;

    act = &D_800A6FF8[port];
    if (!act->unk17 || (motor = act->unk4[1]) == 0xFF) {
        return;
    }
    if (level >= 0) {
        v = 0xFF;
        if (level < 0x100) {
            v = level;
        }
    } else {
        v = 0;
    }
    level = v;
    if (level != 0) {
        act->unk2[motor] = level;
        act->unk8[1] = D_8009FA2C + 300;
    } else {
        act->unk2[motor] = 0;
        act->unk8[1] = 0;
    }
}

u8 func_8001EAEC(s32 port) {
    return D_800A6FF8[port >= 0 ? (port > 1 ? 1 : port) : 0].unk16;
}

u8 func_8001EB2C(s32 port) {
    return D_800A6FF8[port >= 0 ? (port > 1 ? 1 : port) : 0].unk17;
}

void func_8001EB6C(void) {
    s32 port;

    for (port = 0; port < 2; port++) {
        func_8001EBA8(port);
    }
}

void func_8001EBA8(s32 port) {
    s32 clamped;

    if (port >= 0) {
        if (port < 2) {
            clamped = port;
        } else {
            clamped = 1;
        }
    } else {
        clamped = 0;
    }
    port = clamped;
    func_8001E9AC(port, 0);
    func_8001EA5C(port, 0);
}

void func_8001EC04(s32 port, s32 on) {
    s32 clamped;

    if (port >= 0) {
        if (port < 2) {
            clamped = port;
        } else {
            clamped = 1;
        }
    } else {
        clamped = 0;
    }
    port = clamped;
    if (on) {
        D_800A6FF8[port].unk17 = 1;
    } else {
        func_8001EBA8(port);
        D_800A6FF8[port].unk17 = 0;
    }
}

void func_8001EC94(u32 port) {
    UnkStruct_800A6FF8 *act;
    s32 pad;
    s32 i;
    s32 state;
    s32 count;
    s32 n;
    u8 motor;
    s32 kind;

    if (port >= 2) {
        return;
    }
    act = &D_800A6FF8[port];
    pad = act->unk0;
    for (i = 0; i < 2; i++) {
        if (act->unk8[i] != 0 && act->unk8[i] < D_8009FA2C) {
            motor = act->unk4[i];
            if (motor != 0xFF) {
                act->unk2[motor] = 0;
            }
            act->unk8[i] = 0;
        }
    }
    state = PadGetState(pad);
    if (state == PadStateDiscon) {
        return;
    }
    if (state == PadStateFindPad) {
        act->unk1 = 0;
        act->unk16 = 0;
        for (i = 0; i < 2; i++) {
            act->unk2[i] = 0;
        }
        for (i = 0; i < 2; i++) {
            act->unk8[i] = 0;
        }
    }
    if (act->unk1 == 0) {
        PadSetAct(pad, act->unk2, 2);
        if (state == PadStateFindCTP1) {
            act->unk1 = 1;
        } else if (state == PadStateStable) {
            n = 0;
            for (i = 0; i < 6; i++) {
                act->unk10[i] = 0xFF;
            }
            for (i = 0; i < 2; i++) {
                act->unk4[i] = 0xFF;
            }
            count = PadInfoAct(pad, -1, 0);
            if (count >= 3) {
                count = 2;
            }
            for (i = 0; i < count; i++) {
                kind = PadInfoAct(pad & 0xFF, i, 3);
                if (kind == 0) {
                    if (act->unk4[0] == 0xFF) {
                        act->unk10[i] = n;
                        act->unk4[0] = n;
                        n++;
                        act->unk16 = 1;
                    }
                } else if (kind == 1 && act->unk4[1] == 0xFF) {
                    act->unk10[i] = n;
                    act->unk4[1] = n;
                    n++;
                    act->unk16 = kind;
                }
            }
            if (PadSetActAlign(pad, act->unk10) != 0) {
                act->unk1 = 1;
            }
        }
    } else if (PadInfoMode(pad, 2, 0) == 0) {
        if (act->unk8[0] != 0) {
            act->unk2[0] = 0x40;
            act->unk2[1] = 1;
        } else {
            act->unk2[0] = 0x40;
            act->unk2[1] = 0;
        }
    }
}


/* The controller's kind (4: digital, 7: analog), 0 if none answers. */
u32 func_8001EF34(s32 port) {
    UnkStruct_800A78F0 *buf;
    u32 kind;

    buf = &D_800A78F0[port];
    if (buf->unk0.unk1[0] != 0 || ((kind = buf->unk0.unk1[1] >> 4) != 4 && kind != 7)) {
        kind = 0;
    }
    return kind;
}

#ifdef TARGET_PC
/* (port_fast_loads) The buttons that were held when a load was over, START,
   SELECT and the four on the right: there was no time to let go of the one that
   chose the mission, which would stop it or fire.  Each counts once it has been
   let go. */
#define LOAD_BUTTONS 0xF0090000
static u32 load_held[2];

void port_load_held(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        load_held[i] = ~D_800A78F0[i].unk0.unk0 & LOAD_BUTTONS;
    }
    port_controls_loaded();
}
#endif

/* The buttons held, a bit each (the controller's bits are 0 when held). */
u32 func_8001EF8C(u32 port) {
    if (port < 2 && func_8001EF34(port) != 0) {
        func_8001EC94(port);
        port_step();
#ifdef TARGET_PC
        load_held[port] &= ~D_800A78F0[port].unk0.unk0;
        return ~D_800A78F0[port].unk0.unk0 & ~load_held[port];
#else
        return ~D_800A78F0[port].unk0.unk0;
#endif
    }
    return 0;
}

/* Each vertical blank's step of the two counters: 300 a second, at 60 Hz
   (us) and 50 Hz (eu, de). */
#if VERSION_US
#define VBLANK_STEP 5
#else
#define VBLANK_STEP 6
#endif

/* The VSync callback (func_8001F0B8). */
void func_8001EFF8(void) {
    if (D_8009F99C != NULL) {
        D_8009F99C();
    }
    if (D_8009FA00 == 4 || D_8009FA00 == 0xD) {
        D_8009FA60 += VBLANK_STEP;
    }
    D_8009FA2C += VBLANK_STEP;
    if (D_8009FA3C != 0 && DrawSync(1) == 0) {
        D_8009FA3C = 0;
        func_8001BFE4();
        func_8001BFA8();
    }
    D_8009F9CC = 1 - D_8009F9CC;
}

void func_8001F0B8(void) {
    D_8009FA60 = 0;
    D_8009FA2C = 0;
    D_8009F9CC = 0;
    D_8009F99C = NULL;
    VSyncCallback(func_8001EFF8);
    D_8009FA20 = 1;
}

s32 func_8001F0FC(void (*func)(void)) {
    if (D_8009FA20 == 0) {
        return 3;
    }
    if (D_8009F99C != NULL) {
        return 3;
    }
    D_8009F99C = func;
    return 0;
}

s32 func_8001F12C(void (*func)(void)) {
    if (D_8009F99C == NULL) {
        return 3;
    }
    if (func == D_8009F99C) {
        D_8009F99C = NULL;
        return 0;
    }
    return 3;
}

void func_8001F158(void) {
    VSyncCallback(NULL);
    D_8009F99C = NULL;
    D_8009FA20 = 0;
}

/* 1 while the card is busy. */
s32 func_8001F180(void) {
    if (D_8009AB08->unk8F4 == 0 && D_8009AB08->unk8F8 == 0) {
        return 0;
    }
    return 1;
}

void func_8001F1B8(s32 frame, s32 count, u8 *buf, s32 summed) {
    if (func_8001F180() == 0) {
        D_8009AB08->unk998 = frame;
        D_8009AB08->unk99C = count;
        D_8009AB08->unk910 = buf;
        D_8009AB08->unk90C = summed;
        D_8009AB08->unk994 = 0;
        D_8009AB08->unk9A4 = 0;
        D_8009AB08->unk8F8 = 2;
    } else {
        D_8009AB08->unk9A4 = 1;
    }
}

void func_8001F24C(s32 frame, s32 count, u8 *buf, s32 summed) {
    if (func_8001F180() == 0) {
        D_8009AB08->unk998 = frame;
        D_8009AB08->unk99C = count;
        D_8009AB08->unk910 = buf;
        D_8009AB08->unk90C = summed;
        D_8009AB08->unk994 = 0;
        D_8009AB08->unk9A4 = 0;
        D_8009AB08->unk8F8 = 3;
    } else {
        D_8009AB08->unk9A4 = 1;
    }
}

void func_8001F2E0(u32 frame, s32 count, u8 *buf, s32 summed) {
    if (func_8001F180() == 0) {
        D_8009AB08->unk998 = frame;
        D_8009AB08->unk99C = count;
        D_8009AB08->unk910 = buf;
        D_8009AB08->unk90C = summed;
        D_8009AB08->unk994 = 0;
        D_8009AB08->unk9A4 = 0;
        D_8009AB08->unk1BB4 = frame >> 6;
        D_8009AB08->unk8F8 = 6;
    } else {
        D_8009AB08->unk9A4 = 1;
    }
}


s32 func_8001F37C(void) {
    return D_8009AB08->unk9A4;
}

s32 func_8001F394(void) {
    s32 sum;
    s32 sum2;
    u32 i;

    D_8009AB08->unk1BB0 = 0;
    D_8009AB08->unk9A8 = 1;
    switch (D_8009AB08->unk8F4) {
        case 1:
            return 0;
        case 2:
            D_8009AB08->unk994++;
            if (D_8009AB08->unk994 == 1) {
                return 0;
            }
            sum = 0;
            for (i = 2; i < 32; i++) {
                sum += (D_8009AB08->unk914[i] ^ D_8009AB08->unk914[32 - i]) + i;
            }
            if (D_8009AB08->unk90C != 0
                && (D_8009AB08->unk914[0] != D_8009AB08->unk998 || D_8009AB08->unk914[1] != sum)) {
                if (D_8009AB08->unk9A0 > 0) {
                    D_8009AB08->unk9A0--;
                    _card_read(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
                    goto out;
                }
                D_8009AB08->unk9A4 = 1;
                D_8009AB08->unk8F4 = 0;
                _card_info(D_8009AB08->unk8FC);
                return 0;
            }
            if (D_8009AB08->unk90C != 0) {
                func_8001E318(D_8009AB08->unk910, &D_8009AB08->unk914[2], 0x78);
                D_8009AB08->unk910 += 0x78;
            } else {
                func_8001E318(D_8009AB08->unk910, D_8009AB08->unk914, 0x80);
                D_8009AB08->unk910 += 0x80;
            }
            D_8009AB08->unk9A0 = 3;
            D_8009AB08->unk998++;
            D_8009AB08->unk99C--;
            if (D_8009AB08->unk99C <= 0) {
                if (D_8009AB08->unk8F8 == 1) {
                    D_8009AB08->unk8F8 = 0;
                }
                D_8009AB08->unk900 = D_8009AB08->unk8FC;
                D_8009AB08->unk8F4 = 0;
                _card_info(D_8009AB08->unk8FC);
            } else {
                _card_read(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
            }
            return 0;
        case 3:
        case 6:
            sum2 = 0;
            D_8009AB08->unk994++;
            if (D_8009AB08->unk994 == 1) {
                return 0;
            }
            D_8009AB08->unk99C--;
            if (D_8009AB08->unk99C <= 0) {
                if (D_8009AB08->unk8F4 == 6) {
                    D_8009AB08->unk998 = D_8009AB08->unk1BB4;
                    D_8009AB08->unk99C = 1;
                    D_8009AB08->unk910 = D_8009AB08->unk9B0[D_8009AB08->unk1BB4].unk0;
                    D_8009AB08->unk90C = 0;
                    D_8009AB08->unk994 = 0;
                    D_8009AB08->unk9A4 = 0;
                    D_8009AB08->unk8F8 = 3;
                } else {
                    D_8009AB08->unk900 = D_8009AB08->unk8FC;
                }
                break;
            }
            D_8009AB08->unk9A0 = 3;
            D_8009AB08->unk998++;
            if (D_8009AB08->unk90C != 0) {
                D_8009AB08->unk910 += 0x78;
                func_8001E318(&D_8009AB08->unk914[2], D_8009AB08->unk910, 0x78);
                for (i = 2; i < 32; i++) {
                    sum2 += (D_8009AB08->unk914[i] ^ D_8009AB08->unk914[32 - i]) + i;
                }
                D_8009AB08->unk914[0] = D_8009AB08->unk998;
                D_8009AB08->unk914[1] = sum2;
            } else {
                D_8009AB08->unk910 += 0x80;
                func_8001E318(D_8009AB08->unk914, D_8009AB08->unk910, 0x80);
            }
            _card_write(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
            return 0;
    }
    D_8009AB08->unk8F4 = 0;
    _card_info(D_8009AB08->unk8FC);
out:
    return 0;
}


/* HwCARD's EvSpNEW. */
s32 func_8001F784(void) {
    D_8009AB08->unk1BB0 = 0;
    D_8009AB08->unk9A8 = 1;
    switch (D_8009AB08->unk8F4) {
        case 2:
        case 3:
        case 6:
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk904 = 0;
            D_8009AB08->unk9A4 = 1;
            _card_info(D_8009AB08->unk8FC);
            break;
        default:
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
    }
    return 0;
}

/* HwCARD's EvSpTIMOUT: the frame again, three times, then the card fails. */
s32 func_8001F818(void) {
    D_8009AB08->unk1BB0 = 0;
    switch (D_8009AB08->unk8F4) {
        case 2:
            if (D_8009AB08->unk9A0 > 0) {
                D_8009AB08->unk9A0--;
                _card_read(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
            } else {
                D_8009AB08->unk9A4 = 1;
                D_8009AB08->unk8F8 = 0;
                D_8009AB08->unk8F4 = 0;
                D_8009AB08->unk904 = 0;
                D_8009AB08->unk900 = -3;
                _card_info(D_8009AB08->unk8FC);
            }
            break;
        case 3:
        case 6:
            if (D_8009AB08->unk9A0 != 0) {
                D_8009AB08->unk9A0--;
                _card_write(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
            } else {
                D_8009AB08->unk9A4 = 1;
                D_8009AB08->unk8F8 = 0;
                D_8009AB08->unk8F4 = 0;
                D_8009AB08->unk904 = 0;
                D_8009AB08->unk900 = -3;
                _card_info(D_8009AB08->unk8FC);
            }
            break;
        default:
            D_8009AB08->unk9A4 = 1;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
    }
    return 0;
}

/* HwCARD's EvSpERROR: the frame again, three times, then the card fails. */
s32 func_8001F968(void) {
    D_8009AB08->unk1BB0 = 0;
    switch (D_8009AB08->unk8F4) {
        case 2:
            if (D_8009AB08->unk9A0 > 0) {
                D_8009AB08->unk9A0--;
                _card_read(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
            } else {
                D_8009AB08->unk9A4 = 1;
                D_8009AB08->unk8F8 = 0;
                D_8009AB08->unk8F4 = 0;
                D_8009AB08->unk904 = 0;
                D_8009AB08->unk900 = -3;
                _card_info(D_8009AB08->unk8FC);
            }
            break;
        case 3:
        case 6:
            if (D_8009AB08->unk9A0 > 0) {
                D_8009AB08->unk9A0--;
                _card_write(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
            } else {
                D_8009AB08->unk9A4 = 1;
                D_8009AB08->unk8F8 = 0;
                D_8009AB08->unk8F4 = 0;
                D_8009AB08->unk904 = 0;
                D_8009AB08->unk900 = -3;
                _card_info(D_8009AB08->unk8FC);
            }
            break;
        default:
            D_8009AB08->unk9A4 = 1;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
    }
    return 0;
}

s32 func_8001FAB8(void) {
    s32 sum;
    u32 i; /* the state first (one local for both: its register) */

    D_8009AB08->unk1BB0 = 0;
    D_8009AB08->unk9A8 = 1;
    if ((i = D_8009AB08->unk8F4) == 1) {
        D_8009AB08->unk904 = i;
        if (D_8009AB08->unk8F8 != 0) {
            D_8009AB08->unk900 = -3;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            _card_info(D_8009AB08->unk8FC);
            return 0;
        }
        D_8009AB08->unk998 = 0;
        D_8009AB08->unk99C = 16;
        D_8009AB08->unk90C = 0;
        D_8009AB08->unk994 = 0;
        D_8009AB08->unk9A4 = 0;
        D_8009AB08->unk9A0 = 3;
        D_8009AB08->unk8F4 = 2;
        D_8009AB08->unk8F8 = i;
        D_8009AB08->unk910 = D_8009AB08->unk9B0[0].unk0;
        _card_read(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
        return 0;
    }
    sum = 0;
    if (D_8009AB08->unk908 != 0 && D_8009AB08->unk904 == 0) {
        D_8009AB08->unk908 = 1;
        D_8009AB08->unk8F4 = 1;
        _card_load(D_8009AB08->unk8FC);
        return 0;
    }
    if (D_8009AB08->unk8F8 == 5) {
        D_8009AB08->unk904 = 1;
        D_8009AB08->unk8F8 = 6;
    }
    if (D_8009AB08->unk8F8 == 2) {
        D_8009AB08->unk9A0 = 3;
        D_8009AB08->unk8F4 = 2;
        D_8009AB08->unk8F8 = 0;
        D_8009AB08->unk900 = -4;
        _card_read(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
        return 0;
    }
    if (D_8009AB08->unk8F8 == 3 || D_8009AB08->unk8F8 == 6) {
        D_8009AB08->unk9A0 = 3;
        D_8009AB08->unk8F4 = D_8009AB08->unk8F8;
        D_8009AB08->unk8F8 = 0;
        if (D_8009AB08->unk90C != 0) {
            func_8001E318(&D_8009AB08->unk914[2], D_8009AB08->unk910, 0x78);
            for (i = 2; i < 32; i++) {
                sum += (D_8009AB08->unk914[i] ^ D_8009AB08->unk914[32 - i]) + i;
            }
            D_8009AB08->unk914[0] = D_8009AB08->unk998;
            D_8009AB08->unk914[1] = sum;
        } else {
            func_8001E318(D_8009AB08->unk914, D_8009AB08->unk910, 0x80);
        }
        D_8009AB08->unk900 = -5;
        _card_write(D_8009AB08->unk8FC, D_8009AB08->unk998, (u8 *) D_8009AB08->unk914);
        return 0;
    }
    D_8009AB08->unk8F4 = 0;
    _card_info(D_8009AB08->unk8FC);
    return 0;
}


/* SwCARD's EvSpNEW: a new card (or none). */
s32 func_8001FD28(void) {
    D_8009AB08->unk1BB0 = 0;
    D_8009AB08->unk9A8 = 1;
    switch (D_8009AB08->unk8F4) {
        case 2:
        case 3:
        case 6:
            D_8009AB08->unk900 = -3;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            D_8009AB08->unk9A4 = 1;
            _card_info(D_8009AB08->unk8FC);
            break;
        case 1:
            D_8009AB08->unk900 = -1;
            if (D_8009AB08->unk8F8 == 5) {
                D_8009AB08->unk904 = 1;
                D_8009AB08->unk8F8 = 6;
            } else {
                D_8009AB08->unk8F8 = 0;
            }
        case 4:
            D_8009AB08->unk8F4 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
        case 5:
        default:
            D_8009AB08->unk900 = -2;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 4;
            D_8009AB08->unk904 = 0;
            _card_clear(D_8009AB08->unk8FC);
            break;
    }
    return 0;
}

/* SwCARD's EvSpTIMOUT. */
s32 func_8001FE40(void) {
    D_8009AB08->unk1BB0 = 0;
    D_8009AB08->unk9A4 = 1;
    switch (D_8009AB08->unk8F4) {
        case 2:
        case 3:
        case 6:
            D_8009AB08->unk900 = -3;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
        case 0:
            if (D_8009AB08->unk9A8 > 0) {
                D_8009AB08->unk9A8--;
            } else {
                D_8009AB08->unk900 = -3;
                D_8009AB08->unk8F8 = 0;
                D_8009AB08->unk8F4 = 0;
                D_8009AB08->unk904 = 0;
                D_8009AB08->unk9A8 = 1;
            }
            _card_info(D_8009AB08->unk8FC);
            break;
        case 4:
        case 5:
        default:
            D_8009AB08->unk900 = -3;
        case 1:
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
    }
    return 0;
}

/* SwCARD's EvSpERROR. */
s32 func_8001FF44(void) {
    D_8009AB08->unk1BB0 = 0;
    D_8009AB08->unk9A4 = 1;
    switch (D_8009AB08->unk8F4) {
        case 0:
            if (D_8009AB08->unk9A8 > 0) {
                D_8009AB08->unk9A8--;
            } else {
                D_8009AB08->unk900 = -3;
                D_8009AB08->unk8F8 = 0;
                D_8009AB08->unk8F4 = 0;
                D_8009AB08->unk904 = 0;
                D_8009AB08->unk9A8 = 1;
            }
            _card_info(D_8009AB08->unk8FC);
            break;
        case 1:
            D_8009AB08->unk900 = -3;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
        case 2:
        case 3:
        case 6:
            D_8009AB08->unk900 = -3;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
        case 4:
        case 5:
        default:
            D_8009AB08->unk900 = -3;
            D_8009AB08->unk8F8 = 0;
            D_8009AB08->unk8F4 = 0;
            D_8009AB08->unk904 = 0;
            _card_info(D_8009AB08->unk8FC);
            break;
    }
    return 0;
}

void func_80020024(void) {
    if (D_8009AB08->unk1BB0++ >= 61) {
        D_8009AB08->unk1BB0 = 0;
        D_8009AB08->unk8F8 = 0;
        D_8009AB08->unk8F4 = 0;
        D_8009AB08->unk904 = 0;
        D_8009AB08->unk900 = -3;
        D_8009AB08->unk9A4 = 1;
        _card_info(D_8009AB08->unk8FC);
    }
    D_8009AB08->unk8CC();
}

void func_800200A8(void) {
    SwEnterCriticalSection();
    InitCARD(0);
    _card_auto(0);
    StartCARD();
    _bu_init();
    SwExitCriticalSection();
}

void func_800200F0(void) {
    SwEnterCriticalSection();
    StopCARD();
    SwEnterCriticalSection();
}

void func_80020120(void) {
    if (D_8009AB08->unk8C8 == 0) {
        SwEnterCriticalSection();
        D_8009AB08->unk8D4[0] = OpenEvent(SwCARD, EvSpIOE, EvMdINTR, func_8001FAB8);
        D_8009AB08->unk8D4[1] = OpenEvent(SwCARD, EvSpERROR, EvMdINTR, func_8001FF44);
        D_8009AB08->unk8D4[2] = OpenEvent(SwCARD, EvSpTIMOUT, EvMdINTR, func_8001FE40);
        D_8009AB08->unk8D4[3] = OpenEvent(SwCARD, EvSpNEW, EvMdINTR, func_8001FD28);
        D_8009AB08->unk8D4[4] = OpenEvent(HwCARD, EvSpIOE, EvMdINTR, func_8001F394);
        D_8009AB08->unk8D4[5] = OpenEvent(HwCARD, EvSpERROR, EvMdINTR, func_8001F968);
        D_8009AB08->unk8D4[6] = OpenEvent(HwCARD, EvSpTIMOUT, EvMdINTR, func_8001F818);
        D_8009AB08->unk8D4[7] = OpenEvent(HwCARD, EvSpNEW, EvMdINTR, func_8001F784);
        EnableEvent(D_8009AB08->unk8D4[0]);
        EnableEvent(D_8009AB08->unk8D4[1]);
        EnableEvent(D_8009AB08->unk8D4[2]);
        EnableEvent(D_8009AB08->unk8D4[3]);
        EnableEvent(D_8009AB08->unk8D4[4]);
        EnableEvent(D_8009AB08->unk8D4[5]);
        EnableEvent(D_8009AB08->unk8D4[6]);
        EnableEvent(D_8009AB08->unk8D4[7]);
        SwExitCriticalSection();
    }
    D_8009AB08->unk8C8++;
}

void func_8002036C(void) {
    if (--D_8009AB08->unk8C8 == 0) {
        SwEnterCriticalSection();
        DisableEvent(D_8009AB08->unk8D4[0]);
        DisableEvent(D_8009AB08->unk8D4[1]);
        DisableEvent(D_8009AB08->unk8D4[2]);
        DisableEvent(D_8009AB08->unk8D4[3]);
        DisableEvent(D_8009AB08->unk8D4[4]);
        DisableEvent(D_8009AB08->unk8D4[5]);
        DisableEvent(D_8009AB08->unk8D4[6]);
        DisableEvent(D_8009AB08->unk8D4[7]);
        CloseEvent(D_8009AB08->unk8D4[0]);
        CloseEvent(D_8009AB08->unk8D4[1]);
        CloseEvent(D_8009AB08->unk8D4[2]);
        CloseEvent(D_8009AB08->unk8D4[3]);
        CloseEvent(D_8009AB08->unk8D4[4]);
        CloseEvent(D_8009AB08->unk8D4[5]);
        CloseEvent(D_8009AB08->unk8D4[6]);
        CloseEvent(D_8009AB08->unk8D4[7]);
        SwExitCriticalSection();
    }
}

void func_80020530(void) {
    if (D_8009AB08->unk8C4 == 0) {
        SwEnterCriticalSection();
        D_8009AB08->unk8CC = VSyncCallback(func_80020024);
        SwExitCriticalSection();
    }
    D_8009AB08->unk8C4++;
}

void func_8002059C(void) {
    if (--D_8009AB08->unk8C4 == 0) {
        SwEnterCriticalSection();
        VSyncCallback(D_8009AB08->unk8CC);
        D_8009AB08->unk8CC = NULL;
        SwExitCriticalSection();
    }
}

void func_80020600(void) {
    D_8009AB08 = NULL;
}

s32 func_80020610(void) {
    return sizeof(UnkStruct_8009AB08);
}

UnkStruct_8009AB08 *func_80020618(u32 port, UnkStruct_8009AB08 *buf) {
    u32 i;

    if (D_8009AB08 == NULL) {
        if (port < 2) {
            D_8009AB08 = buf;
            func_8001E4C0(D_8009AB08, 0, func_80020610());
            for (i = 0; i < 16; i++) {
                D_8009AB08->unk44[i] = ((char (*)[0x40]) D_8009AB08->unkC4)[i * 2];
                D_8009AB08->unk84[i] = ((char (*)[0x40]) D_8009AB08->unkC4)[i * 2 + 1];
            }
            D_8009AB08->unk0 = port << 4;
            return D_8009AB08;
        }
        return NULL;
    }
    return NULL;
}


void func_800206D0(void) {
    D_8009AB08->unk8F4 = 0;
    D_8009AB08->unk8F8 = 0;
    D_8009AB08->unk910 = NULL;
    D_8009AB08->unk8FC = D_8009AB08->unk0;
    D_8009AB08->unk900 = -2;
    D_8009AB08->unk904 = 0;
    D_8009AB08->unk908 = 1;
    D_8009AB08->unk90C = 0;
    D_8009AB08->unk994 = 0;
    D_8009AB08->unk998 = 0;
    D_8009AB08->unk9A0 = 3;
    D_8009AB08->unk9AC = 3;
    D_8009AB08->unk9A8 = 1;
    D_8009AB08->unk9A4 = 0;
    D_8009AB08->unk1BB0 = 0;
    func_8001E4C0(D_8009AB08->unk914, 0, sizeof(D_8009AB08->unk914));
    func_8001E4C0(D_8009AB08->unk9B0, 0, sizeof(D_8009AB08->unk9B0));
    func_80020530();
    func_80020120();
    _card_info(D_8009AB08->unk8FC);
}

void func_8002078C(void) {
    func_8002036C();
    func_8002059C();
}

s32 func_800207B4(s32 arg0) {
    return D_8009AB08->unk900;
}

void func_800207CC(void) {
    UnkStruct_80020B28 *frame;
    u32 i;
    u32 j;
    u8 sum;
    u8 *p;

    D_8009AB08->unk4[0] = 1;
    /* the frames as read, not volatile here (func_80020B64's are) */
    frame = (UnkStruct_80020B28 *) &D_8009AB08->unk9B0[1];
    strcpy(D_8009AB08->unk44[0], "UNKNOWNA");
    strcpy(D_8009AB08->unk84[0], "UNKNOWNA");
    for (i = 1; i < 16; frame++, i++) {
        p = frame->unk0;
        sum = 0;
        for (j = 0; j < 0x7F; j++) {
            sum ^= *p++;
        }
        if (*p != sum) {
            frame->unk1.unk0[0] = 0x53;
        }
        switch (frame->unk1.unk0[0]) {
            case 0xA0:
            case 0xA1:
            case 0xA3:
                D_8009AB08->unk4[i] = 2;
                strcpy(D_8009AB08->unk44[i], "Empty");
                strcpy(D_8009AB08->unk84[i], "Empty");
                break;
            case 0x51:
                D_8009AB08->unk4[i] = 1;
                func_8001E318(D_8009AB08->unk44[i], frame->unk1.unkA, sizeof(frame->unk1.unkA));
                strcpy(D_8009AB08->unk84[i], "UNKNOWNB");
                break;
            default:
                D_8009AB08->unk4[i] = 1;
                strcpy(D_8009AB08->unk44[i], "UNKNOWNC");
                strcpy(D_8009AB08->unk84[i], "UNKNOWNC");
                break;
        }
    }
}

/* 1 unless the card's outcome is a channel (func_800207B4 >= 0), asking
   twice while it is -3. */
u32 func_80020A9C(s32 arg0) {
    s32 r;

    r = func_800207B4(arg0);
    if (r == -2) {
        return 1;
    }
    if (r == -3) {
        r = func_800207B4(arg0);
        if (r == -2) {
            return 1;
        }
        if (r == -1) {
            return 1;
        }
        if (r < 0) {
            return 0;
        }
        return 1;
    }
    if (r == -1) {
        return 1;
    }
    return r >= 0;
}


void func_80020B28(UnkStruct_80020B28 *frames) {
    u32 i;

    for (i = 16; i < 36; i++) {
        frames[i].unk1.unk0[0] = 0xFF;
        frames[i].unk1.unk0[1] = 0xFF;
        frames[i].unk1.unk0[2] = 0xFF;
        frames[i].unk1.unk0[3] = 0xFF;
        frames[i].unk1.unk8 = 0xFFFF;
    }
}

s32 func_80020B64(void) {
    volatile UnkStruct_80020B28 *frames;
    u32 i;
    u32 j;
    u8 sum;
    volatile u8 *p;

    frames = D_8009AB08->unk9B0;
    func_8001E4C0(frames, 0, sizeof(D_8009AB08->unk9B0));
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            D_8009AB08->unk9B0[0].unk0[0] = 'M';
            D_8009AB08->unk9B0[0].unk0[1] = 'C';
        } else {
            frames[i].unk1.unk0[0] = 0xA0;
            frames[i].unk1.unk8 = 0xFFFF;
        }
        sum = 0;
        p = frames[i].unk0;
        for (j = 0; j < 0x7F; j++) {
            sum ^= *p++;
        }
        *p = sum;
    }
    func_80020B28(frames);
    if (func_8001F180() != 0) {
        return 1;
    }
    D_8009AB08->unk998 = 1;
    D_8009AB08->unk99C = 35;
    D_8009AB08->unk910 = D_8009AB08->unk9B0[1].unk0;
    D_8009AB08->unk90C = 0;
    D_8009AB08->unk994 = 0;
    D_8009AB08->unk9A4 = 0;
    D_8009AB08->unk1BB4 = 0;
    D_8009AB08->unk8F8 = 5;
    return 0;
}

/* The directory entry of the save `name`, 0 if there is none. */
u32 func_80020C90(char *name) {
    u32 found;
    u32 i;

    found = 0;
    if (func_80020A9C(1) != 0) {
        func_800207CC();
        for (i = 0; i < 16; i++) {
            if (D_8009AB08->unk4[i] == 1 && strcmp(name, D_8009AB08->unk44[i]) == 0) {
                found = i;
                break;
            }
        }
    }
    return found;
}

/* Reads the save `name` into `buf`: how many frames, 0 if it fails. */
u32 func_80020D3C(char *name, u8 *buf, u32 size) {
    char path[0x100];
    u32 result;
    u32 entry;
    u32 frames;

    result = 0;
    if (size != 0 && (entry = func_80020C90(name)) != 0) {
        sprintf(path, "bu0%1ld:%s", D_8009AB08->unk0 >> 4, name);
        frames = (size + 0x7F) >> 7;
        func_8001F1B8(entry << 6, frames, buf, 0);
        if (func_8001F37C() == 0) {
            result = frames;
        }
    }
    return result;
}

s32 func_80020DF8(u32 entry) {
    if (entry < 16) {
        if (D_8009AB08->unk4[entry] == 0) {
            func_800207CC();
        }
        return D_8009AB08->unk4[entry];
    }
    return -1;
}

/* The first of enough free directory entries in a row for `size` bytes
   (blocks of 0x2000), 0 if there are none. */
u32 func_80020E68(u32 size) {
    u32 found;
    u32 start;
    u32 count;
    u32 i;

    found = 0;
    func_800207CC();
    count = (size + 0x1FFF) >> 13;
    for (start = 0; start <= 16 - count; start++) {
        for (i = start; i < start + count; i++) {
            if (func_80020DF8(i) != 2) {
                break;
            }
        }
        if (i == start + count) {
            found = start;
            break;
        }
    }
    return found;
}

void func_80020F34(char *name, s32 entry) {
    UnkStruct_80020B28 *frame;
    u8 *p;
    u32 i;
    u8 sum;

    frame = D_8009AB08->unk9B0;
    frame += entry;
    func_8001E4C0(frame, 0, sizeof(*frame));
    frame->unk1.unk0[0] = 0x51;
    frame->unk1.unk4 = 0x2000;
    frame->unk1.unk8 = 0xFFFF;
    func_8001E318(frame->unk1.unkA, name, strlen(name));
    sum = 0;
    p = frame->unk0;
    for (i = 0; i < 0x7F; i++) {
        sum ^= *p++;
    }
    *p = sum;
}

/* Writes `buf` as the save `name`, a new one if there is none: 0x2000,
   0 if it fails. */
s32 func_80020FDC(char *name, u8 *buf, u32 size, s32 arg3) {
    char path[0x100];
    s32 result;
    u32 frames;
    s32 entry;

    result = 0;
    sprintf(path, "bu0%1ld:%s", D_8009AB08->unk0 >> 4, name);
    frames = (size + 0x7F) >> 7;
    if ((entry = func_80020C90(name)) != 0) {
        func_8001F24C(entry << 6, frames, buf, 0);
        result = (func_8001F37C() == 0) << 13;
    } else if ((entry = func_80020E68(size)) != 0) {
        func_80020F34(name, entry);
        func_8001F2E0(entry << 6, frames, buf, 0);
        result = (func_8001F37C() == 0) << 13;
    }
    return result;
}

/* The Shift-JIS character of an ASCII one (D_8009AB0C's ranges, else
   D_8009AB18), its bytes swapped; 0 if there is none. */
u16 func_800210D0(u8 c) {
    union {
        u16 unk0;
        u8 unk1[2];
    } code;
    u32 value;
    u8 range;
    u8 base;
    u8 unused[2]; /* fake: only for the frame (8 bytes nothing uses: a leftover of the original's?) */

    base = range = 0;
    if (c >= 0x20 && c <= 0x2F) {
        base = 1;
    } else if (c >= 0x30 && c <= 0x39) {
    } else if (c >= 0x3A && c <= 0x40) {
        base = 0xB;
    } else if (c >= 0x41 && c <= 0x5A) {
        range = 1;
    } else if (c >= 0x5B && c <= 0x60) {
        base = 0x25;
    } else if (c >= 0x61 && c <= 0x7A) {
        range = 2;
    } else if (c >= 0x7B && c <= 0x7E) {
        base = 0x3F;
    } else {
        return 0;
    }
    if (base != 0) {
        value = D_8009AB18[c - 0x20 - (base - 1)];
    } else {
        value = D_8009AB0C[range].unk0 + c - D_8009AB0C[range].unk2;
    }
    code.unk0 = value;
    code.unk0 = code.unk1[1] | (code.unk1[0] << 8);
    return code.unk0;
}

