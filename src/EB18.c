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

/* .sbss in the asm's piece (4214's), declared as commons so that they are
   reached through $gp, as the original does. */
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
    UnkStruct_800A6FF8 *act;

    for (i = 0, act = D_800A6FF8; i < 2; i++, act++) {
        act->unk0 = i << 4;
        act->unk17 = 1;
        act->unk1 = 0;
        act->unk16 = 0;
        for (j = 1; j >= 0; j--) {
            act->unk2[j] = 0;
        }
        for (j = 1; j >= 0; j--) {
            act->unk8[j] = 0;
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
    s32 kind;

    if (port >= 2) {
        return;
    }
    act = &D_800A6FF8[port];
    pad = act->unk0;
    for (i = 0; i < 2; i++) {
        if (act->unk8[i] != 0 && act->unk8[i] < D_8009FA2C) {
            if (act->unk4[i] != 0xFF) {
                act->unk2[act->unk4[i]] = 0;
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
        for (i = 1; i >= 0; i--) {
            act->unk2[i] = 0;
        }
        for (i = 1; i >= 0; i--) {
            act->unk8[i] = 0;
        }
    }
    if (act->unk1 == 0) {
        PadSetAct(pad, act->unk2, 2);
        if (state == PadStateFindCTP1) {
            act->unk1 = 1;
        } else if (state == PadStateStable) {
            n = 0;
            for (i = 5; i >= 0; i--) {
                act->unk10[i] = 0xFF;
            }
            for (i = 1; i >= 0; i--) {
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

/* The buttons held, a bit each (the controller's bits are 0 when held). */
u32 func_8001EF8C(u32 port) {
    if (port < 2 && func_8001EF34(port) != 0) {
        func_8001EC94(port);
        return ~D_800A78F0[port].unk0.unk0;
    }
    return 0;
}

/* The VSync callback (func_8001F0B8). */
void func_8001EFF8(void) {
    if (D_8009F99C != NULL) {
        D_8009F99C();
    }
    if (D_8009FA00 == 4 || D_8009FA00 == 0xD) {
        D_8009FA60 += 5;
    }
    D_8009FA2C += 5;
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

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F180);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F1B8);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F24C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F2E0);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F37C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F394);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F784);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F818);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001F968);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001FAB8);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001FD28);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001FE40);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8001FF44);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020024);

INCLUDE_ASM("asm/nonmatchings/EB18", func_800200A8);

INCLUDE_ASM("asm/nonmatchings/EB18", func_800200F0);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020120);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8002036C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020530);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8002059C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020600);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020610);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020618);

INCLUDE_ASM("asm/nonmatchings/EB18", func_800206D0);

INCLUDE_ASM("asm/nonmatchings/EB18", func_8002078C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_800207B4);

INCLUDE_ASM("asm/nonmatchings/EB18", func_800207CC);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020A9C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020B28);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020B64);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020C90);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020D3C);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020DF8);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020E68);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020F34);

INCLUDE_ASM("asm/nonmatchings/EB18", func_80020FDC);

INCLUDE_ASM("asm/nonmatchings/EB18", func_800210D0);
