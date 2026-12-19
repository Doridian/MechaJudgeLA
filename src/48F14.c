#include "common.h"
#include "psyq/libgpu.h"
#include "game/object.h"
#include "game/player.h"
#include "2B10C.h"
#include "356F8.h"
#include "39C00.h"
#include "4214.h"
#include "48F14.h"
#include "A16C.h"
#include "EB18.h"

/* Commons ($gp-relative, in the .sbss after 3D084's). */
UnkStruct_8005A654 **D_8009F7D8; /* the strips func_8005A414 loads */
s32 D_8009F7DC; /* how many */
s32 D_8009F7F8;
UnkStruct_80060E28 *D_8009F800;

/* A bar as it starts. */
extern UnkStruct_8005A0C4 D_8009AFA0;

INCLUDE_ASM("asm/nonmatchings/48F14", func_80058714);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800588D4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80058C3C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80058D78);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005908C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005920C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800592D0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800596C4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800597C0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80059ABC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80059BA0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80059BFC);

void func_80059DB0(void) {
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_80059DB8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80059E9C);

void func_8005A044(void) {
    s32 i;
    u8 *p;

    i = 1;
    p = &D_8009FA8C[1];
    do {
        *p-- = 0;
    } while (--i >= 0);
}

void func_8005A068(void) {
}

void func_8005A070(UnkStruct_800471C4 *player) {
    func_8001E318(&player->unk54[0], &D_8009AFA0, sizeof(UnkStruct_8005A0C4));
}

void func_8005A09C(UnkStruct_8005A0C4 *bar) {
    func_8001E318(bar, &D_8009AFA0, sizeof(UnkStruct_8005A0C4));
}

void func_8005A0C4(UnkStruct_8005A0C4 *bar, s32 value, s32 max) {
    if (value < 0) {
        value = 0;
    }
    bar->unk0 = max;
    bar->unk4 = value;
    bar->unk8 = 0x600000 / max;
    bar->unkC = max / 3;
    if (bar->unkC < value) {
        bar->unk10 = 2;
    } else if (value > 0) {
        bar->unk10 = 1;
    } else {
        bar->unk10 = 0;
    }
}

void func_8005A154(UnkStruct_800471C4 *player, UnkStruct_8005A0C4 *bar, s32 up) {
    func_80046C84(bar->unk13, D_8009FA58[player->unkC1]);
}

void func_8005A190(UnkStruct_800471C4 *player, s32 index, s32 value) {
    UnkStruct_8005A0C4 *bar;

    if (value < 0) {
        value = 0;
    }
    bar = &player->unk54[index];
    bar->unk4 = value;
    if (value >= bar->unkC) {
        bar->unk10 = 2;
    } else if (bar->unk10 == 2) {
        bar->unk10 = 1;
        func_8005A154(player, bar, 1);
    } else if (bar->unk10 == 1 && value <= 0) {
        bar->unk10 = 0;
        func_8005A154(player, bar, 0);
    }
}

void func_8005A220(void) {
    s32 i;

    if (D_8009F7D8 != NULL) {
        for (i = D_8009F7DC - 1; i >= 0; i--) {
            func_800181D4(D_8009F7D8[i]);
        }
        func_800181D4(D_8009F7D8);
        D_8009F7D8 = NULL;
    }
    D_8009F7DC = 0;
}

void func_8005A290(void) {
    func_8005A220();
}

void func_8005A2B0(void) {
    D_8009F7D8 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A2BC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A414);

s32 func_8005A654(s32 id) {
    s32 i;

    for (i = 0; i < D_8009F7DC; i++) {
        if (D_8009F7D8[i]->unk0 == id) {
            return i;
        }
    }
    return -1;
}

s32 func_8005A6A4(s32 arg0, UnkStruct_80049C38 *record, UnkStruct_800498F0 **out) {
    s32 i;
    s32 n;
    UnkStruct_800498F0 *block;

    i = func_8005A654(arg0);
    if (i < 0) {
        return 0;
    }
    record->unk15 = ~i;
    n = D_8009F7D8[i]->unk2 * (s16) record->unk28;
    block = func_80049C38(record, n);
    if (out != NULL) {
        *out = block;
    }
    return n;
}

void func_8005A738(void) {
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A740);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A828);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A934);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A9C4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005AB8C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B088);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B3D4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B5A0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B6A8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B934);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005BCD4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005BD20);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005BDE4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C048);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C0C0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C184);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C2C8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C344);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CA04);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CB80);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CBCC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CEA8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CED4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D060);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D3FC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D690);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D8F4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005DFF0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E074);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E0AC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E160);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E1BC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E22C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E2A0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E47C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E624);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E9E4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005EB74);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005ECB8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005EE04);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005F018);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005F6E8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005FF70);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005FFB8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800600E8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060238);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8006062C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060668);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800607B8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060838);

void func_800609F4(void) {
    D_8009F7F8 = 0;
}

void func_80060A00(void) {
    D_8009F7F8 = 0;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060A0C);

u32 func_80060DD8(u32 state) {
    u32 b17;
    u32 b16;
    s32 i;

    b17 = 0x20000;
    b16 = 0x10000;
    for (i = 9; i >= 0; i--) {
        state <<= 1;
        state ^= (state & 0x4000) >> 3;
        state ^= (state & 0x800) >> 5;
        state ^= (state & b17) >> 2;
        state ^= (state & b16) >> 16;
    }
    return state;
}

void func_80060E28(void) {
    UnkStruct_80060E28 *table;

    table = func_80017EBC(sizeof(UnkStruct_80060E28), 2);
    D_8009F800 = table;
    table->unk0 = 0;
}

void func_80060E50(void) {
    func_800181D4(D_8009F800);
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060E74);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80061020);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8006125C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800614BC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8006158C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80061600);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800616A0);
