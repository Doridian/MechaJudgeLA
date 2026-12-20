#include "common.h"
#include "41EA0.h"
#include "game/model.h"
#include "game/object.h"
#include "game/player.h"
#include "4214.h"
#include "A874.h"
#include "text0.h"

/* .sbss, as commons: the asm's .sbss piece places them */
s32 D_8009FA64; /* how far apart the two players are (func_80053730) */

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800516A0);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800518A8);

void func_80051AC8(UnkStruct_80047088 *obj, s32 arg1) {
    UnkStruct_800175F8 *frame;
    s32 c;

    c = 0x126;
    frame = &obj->unkAC->unk2DC->unk8[0];
    if (arg1 != 0) {
        c = 0xCC;
    }
    frame->unk0.vy = c + 0x19;
    frame->unk8 = c - 0x19;
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80051AF8);

void func_80051C50(UnkStruct_80047088 *obj, s32 rx, UnkStruct_80044610 *pos, UnkStruct_800188D0 *m) {
    if (obj->unkF0 == 0) {
        m->unk0[2] = *pos;
        m->unk0[1].unk0 = 0;
        m->unk0[1].unk4 = 0x10000;
        m->unk0[1].unk8 = 0;
        func_80010974(&m->unk0[1], &m->unk0[2], &m->unk0[0]);
    } else {
        func_800188D0(rx, 0, obj->unkF0, m);
    }
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80051CC4);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80051EB8);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052098);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_8005220C);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052410);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052550);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052708);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052960);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052D7C);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052E28);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052F54);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80053188);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80053514);

void func_800536B4(s32 *arg0, s32 *arg1) {
    s32 d;

    d = D_8009FA64;
    *arg0 = (d << 8) / 608;
    if (d >= 0x1A000) {
        *arg1 = ((d - 0x1A000) << 8) / 192;
    } else {
        *arg1 = 0;
    }
}

void func_80053730(UnkStruct_80047088 *obj) {
    s32 d[2];
    UnkStruct_80047088 *other;

    if (D_8009FA0C == 2 && D_8009FA94->unk5C == 0) {
        other = D_8009FA58[1 - obj->unkAC->unkC1];
        d[0] = other->unk0.unk28.unk4.unk24.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
        d[1] = other->unk0.unk28.unk4.unk24.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
        D_8009FA64 = func_8001A074(d);
    }
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800537D0);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800538C8);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80053A74);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80054590);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800549F0);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80055988);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80055E10);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80055EE8);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_8005605C);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_8005612C);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800564A8);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80056530);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80056634);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_8005678C);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80056870);

void func_80056924(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_800A2290[0][i] = (func_80019668() & 7) + 7;
        D_800A2290[1][i] = (func_80019668() & 7) + 7;
    }
}

u8 func_80056994(UnkStruct_800471C4 *arg0, s32 dt) {
    arg0->unk2FE -= dt;
    if (arg0->unk2FE < 0) {
        arg0->unk2FE = 3000;
        arg0->unk313++;
    }
    return D_800A2290[arg0->unkC1][arg0->unk313];
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800569EC);

void func_80057358(UnkStruct_80047088 *obj, s32 arg1) {
    UnkStruct_800471C4 *p;
    s32 v;

    p = obj->unkAC;
    v = p->unkD0;
    if (v < 0x100) {
        arg1 /= 4;
        if (arg1 >= 0x100) {
            arg1 = 0xFF;
        }
        v += arg1;
        p->unkD0 = v;
    }
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800573A4);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800576A8);

void func_8005780C(u32 buttons, UnkStruct_8005780C *action) {
    if (buttons & action->unk0) {
        if (action->unk4 == 2) {
            action->unk4 = 0;
        } else {
            action->unk4 = 3;
        }
    } else if (action->unk4 == 3) {
        action->unk4 = 1;
    } else if (action->unk4 != 2) {
        action->unk4 = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80057864);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800578B4);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800578E4);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80057914);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800579D4);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80057E40);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80058210);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80058378);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800584BC);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800585B8);
