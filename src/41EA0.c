#include "common.h"
#include "41EA0.h"
#include "game/model.h"
#include "game/object.h"
#include "game/player.h"
#include "game/fixed.h"
#include "1ADB4.h"
#include "2B10C.h"
#include "2FD70.h"
#include "356F8.h"
#include "3D084.h"
#include "4214.h"
#include "48F14.h"
#include "550BC.h"
#include "5CCC4.h"
#include "5A31C.h"
#include "A874.h"
#include "EB18.h"
#include "text0.h"

/* .sbss, as commons: the asm's .sbss piece places them */
/* The buttons per player (48F14 has them in the .sbss as two s32s: see its
   func_80059DB8). */
extern s32 D_8009F7C0[2];

s32 D_8009FA64; /* how far apart the two players are (func_80053730) */

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800516A0);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800518A8);

void func_80051AC8(UnkStruct_80047088 *obj, s32 arg1) {
    UnkStruct_800175F8 *frame;
    s32 c;

    c = 0x126;
    frame = &obj->unkAC->unk2A8.unk34->unk8[0];
    if (arg1 != 0) {
        c = 0xCC;
    }
    frame->unk0.vy = c + 0x19;
    frame->unk8 = c - 0x19;
}

void func_80051AF8(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p;

    p = obj->unkAC;
    obj->unkBA = 0;
    p->unkEC.unk64.unk0 = 0;
    p->unkEC.unk64.unk4 = 0;
    p->unkEC.unk64.unk8 = 0;
    p->unkEC.unk7C.unk0 = 0;
    p->unkEC.unk7C.unk4 = 0x10000;
    p->unkEC.unk7C.unk8 = 0;
    obj->unkB8 = 0;
    obj->unkB9 = 1;
    obj->unkBB = 0;
    obj->unkC2 = 0;
    obj->unkF0 = 0;
    p->unk318 = 0;
    p->unkDC = 0;
    p->unkC2 = 0;
    obj->unkC3 = 0;
    func_800516A0(obj);
    if (p->unkAD == 1) {
        obj->unkF2 = 0x1000;
        p->unkBC = 0x10000;
        func_800448D8(&obj->unkC8, 0xD, 1, 0);
    } else {
        obj->unkF2 = 0;
        p->unkBC = 0;
        func_800448D8(&obj->unkC8, 0, 1, 0);
    }
    func_800448D8(&obj->unkDC->unkA0, p->unkAD == 1, 1, 0);
    func_800175F8(&obj->unkDC->unk0.unk28, obj->unkDC->unkA0.unkC);
    func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
    func_800518A8(&obj->unk0.unk28, &p->unkEC, p->unkBC, obj);
    p->unkE0.unk8 = 0;
    p->unkE0.unk4 = 0;
    p->unkE0.unk0 = 0;
    p->unkEC.unk70.unk0 = 0;
    p->unkEC.unk70.unk4 = 0;
    p->unkEC.unk70.unk8 = 0;
    p->unkDE = 0;
    p->unkEC.unk5B = 0;
    p->unkEC.unk5A = 0;
    p->unk324 = 0;
    p->unk326 = 0;
    p->unkD0 = 0;
    p->unkA2 = 0;
}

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

/* Where its corners are and what is in the way of each, and between them:
   three bits each of func_800684AC's. */
s32 func_80052410(UnkStruct_80047088 *obj, UnkStruct_80044610 *corners, UnkStruct_80044610 *out) {
    UnkStruct_800518A8 *box;
    s32 hits;
    s32 i;

    box = &obj->unkAC->unkEC;
    func_80051C50(obj, obj->unkB0, &obj->unkA0, &obj->unk0.unk28.unk4.unk0);
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(box->unk0, corners, 4);
    hits = 0;
    for (i = 0; i < 4; i++) {
        hits <<= 3;
        hits |= func_800684AC(&box->unk20[i], &corners[i], &out[i], 0, 0) & 7;
    }
    for (i = 0; i < 4; i++) {
        hits <<= 3;
        hits |= func_800684AC(&corners[i], &corners[(i + 1) & 3], &out[i + 4], 0, 0) & 7;
    }
    return hits;
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052550);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052708);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80052960);

void func_80052D7C(UnkStruct_80052D7C *obj) {
    UnkStruct_800471C4 *p;

    p = obj->unkB4->unkAC;
    func_80052960(&obj->unk0.unk28, &p->unk178[0].unk4, &p->unk178[1].unk4);
    func_80010750(&p->unk178[0].unk4);
    func_80010234(&p->unk178[0].unk0->unk34->unk8[p->unk178[0].unk48].unk0, &p->unk178[0].unk34, 1);
    func_80010750(&p->unk178[1].unk4);
    func_80010234(&p->unk178[1].unk0->unk34->unk8[p->unk178[1].unk48].unk0, &p->unk178[1].unk34, 1);
}

/* Turns it along the side it hit. */
void func_80052E28(UnkStruct_80047088 *obj) {
    s32 to;
    s32 d;
    s32 max;

    to = 0;
    switch (obj->unkB8 & 7) {
        case 1:
            if (obj->unkB0 >= 0x400) {
                to = 0x800;
                if (obj->unkB0 > 0xC00) {
                    to = 0x1000;
                }
            }
            break;
        case 2:
            if (obj->unkB0 < 0x800) {
                to = 0x400;
            } else {
                to = 0xC00;
            }
            break;
        case 3:
            if (obj->unkB0 > 0xA00) {
                to = 0xE00;
            } else if (obj->unkB0 < 0x200) {
                to = -1;
            } else {
                to = 0x600;
            }
            break;
        case 4:
            if (obj->unkB0 < 0x600) {
                to = 0x200;
            } else {
                to = 0xA00;
                if (obj->unkB0 > 0xE00) {
                    to = 0x1000;
                }
            }
            break;
    }
    d = to - obj->unkB0;
    max = 8;
    if (d > 0 && d > max) {
        d = max;
    }
    if (d < 0 && -d > max) {
        d = -max;
    }
    obj->unkB0 += d;
}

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

void func_80053730(UnkStruct_80047088 *obj, UnkStruct_80044610 *arg1) {
    s32 d[2];
    UnkStruct_80047088 *other;

    if (D_8009FA0C == 2 && D_8009FA94->unk5C == 0) {
        other = D_8009FA58[1 - obj->unkAC->unkC1];
        d[0] = other->unk0.unk28.unk4.unk24.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
        d[1] = other->unk0.unk28.unk4.unk24.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
        D_8009FA64 = func_8001A074(d);
    }
}

void func_800537D0(UnkStruct_80047088 *obj, s32 speed, s32 side, UnkStruct_80044610 *out, s32 diag) {
    s32 x;
    s32 z;
    s32 t;
    s32 speed2;
    s32 neg;

    if (speed != 0) {
        x = obj->unkA0.unk0;
        z = obj->unkA0.unk8;
        speed2 = speed;
        if (side == 0) {
            if (diag != 0) {
                speed *= 181;
                neg = speed; /* speed / 256 */
                if (neg < 0) {
                    neg += 255;
                }
                speed = neg >> 8;
                speed2 = speed;
                neg = speed <= 0;
                side = neg ^ 1;
                if (diag == 1 ? neg : side) {
                    t = x;
                    x -= z;
                    z += t;
                } else {
                    t = x;
                    x += z;
                    z -= t;
                }
            }
        } else {
            t = x;
            x = z;
            z = -t;
        }
        out->unk0 = MUL_FIXED16(speed2, x);
        out->unk8 = MUL_FIXED16(speed, z);
    } else {
        out->unk0 = 0;
        out->unk8 = 0;
    }
    func_80053730(obj, out);
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800538C8);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80053A74);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80054590);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800549F0);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80055988);

void func_80055E10(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p;
    u32 buttons;

    p = obj->unkAC;
    if (p->unk310 != 0) {
        return;
    }
    buttons = p->unk30;
    func_8005780C(buttons, &p->unk3C);
    func_8005780C(p->unk30, &p->unk34);
    func_8005780C(p->unk30, &p->unk4C);
    if (p->unk34.unk4 == 0) {
        func_8006C34C(obj, 0);
    }
    if (buttons & 0x4000000) {
        func_8006BA50(obj, 0);
    }
    if (buttons & 0x400000) {
        func_8006BA50(obj, 1);
    }
    if (p->unk4C.unk4 == p->unkA5) {
        func_8006BA50(obj, 2);
    }
}

#ifdef NON_MATCHING
/* 75 differing words (us 75, eu 75, de 75): the middle point through a pointer to the first */
s32 func_80055EE8(UnkStruct_80044610 *from, UnkStruct_80044610 *to) {
    UnkStruct_80044610 a;
    UnkStruct_80044610 b;
    UnkStruct_80044610 c;
    UnkStruct_80044610 mid;
    s32 r;

    a = *from;
    b = *to;
    mid.unk0 = (a.unk0 + b.unk0) >> 1;
    mid.unk4 = (a.unk4 + b.unk4) >> 1;
    mid.unk8 = (a.unk8 + b.unk8) >> 1;
    if (a.unk4 < 0x8000 && mid.unk4 > 0x8000) {
        do {
            b = mid;
            mid.unk0 = (a.unk0 + b.unk0) >> 1;
            mid.unk4 = (a.unk4 + b.unk4) >> 1;
            mid.unk8 = (a.unk8 + b.unk8) >> 1;
        } while (mid.unk4 > 0x8000);
    }
    r = func_800684AC(&b, &a, &c, 0, 1);
    if (r & 0x8000) {
        r = func_800684AC(&a, &c, NULL, 0, 1);
        if (r & 0x8000) {
            return 0;
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/41EA0", func_80055EE8);
#endif

s32 func_8005605C(s32 from, s32 to, s32 n) {
    s32 d;
    s32 start;
    s32 i;

    from &= 0xFFF;
    if (from >= 0x800) {
        from -= 0x1000;
    }
    to &= 0xFFF;
    if (to >= 0x800) {
        to -= 0x1000;
    }
    d = to - from;
    if ((((d >> 31) + d) ^ (d >> 31)) >= 0x800) {
        if (d > 0) {
            from += 0x1000;
        } else {
            from -= 0x1000;
        }
    }
    start = from;
    for (i = n; i > 0; i--) {
        from = (from * 31 + to) / 32;
    }
    if (from == start && from != to) {
        if (d < 0) {
            if (-d < n) {
                n = -d;
            }
            from -= n;
        } else {
            if (d < n) {
                n = d;
            }
            from += n;
        }
    }
    return from;
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_8005612C);

#ifdef NON_MATCHING
/* 3 differing words (us 3, eu 3, de 3): the last product's registers */
s32 func_800564A8(s16 angle) {
    s32 t;
    s32 v;

    angle -= 330;
    t = 0x10000 - (angle << 16) / 600;
    v = 0x10000 - MUL_FIXED16(t, t);
    v = MUL_FIXED16(0x20000, v);
    v += 0xD800;
    if (v < 0x9000) {
        v = 0x9000;
    }
    return v;
}
#else
INCLUDE_ASM("asm/nonmatchings/41EA0", func_800564A8);
#endif

s32 func_80056530(UnkStruct_80047088 *obj, s32 dt, s32 n) {
    UnkStruct_800471C4 *p;
    s32 y;
    s32 d;
    s32 a;
    s32 step;

    p = obj->unkAC;
    y = obj->unk0.unk28.unk4.unk24.unk4;
    d = y - p->unkD4;
    if (d != 0) {
        a = d * 8;
        step = MUL_FIXED16(a, a);
        a = MUL_FIXED16(step, a);
        a /= 8;
        if ((a ^ p->unkD8) < 0) {
            p->unkD8 = 0;
        }
        for (; n > 0; n--) {
            p->unkD8 += a;
        }
        step = (p->unkD8 >> 14) * dt;
        if ((((step >> 31) + step) ^ (step >> 31)) < 0x100) {
            step = 0;
        }
        if ((((step >> 31) + step) ^ (step >> 31)) > (((d >> 31) + d) ^ (d >> 31))) {
            step = d;
        }
        y = p->unkD4 + step;
    } else {
        p->unkD8 = 0;
    }
    p->unkD4 = y;
    return y;
}

/* The views, when they follow D_8009F9A0. */
void func_80056634(void) {
    UnkStruct_80044610 pos;
    UnkStruct_8009AD08 *e;
    s32 heading;
    s32 i;

    heading = ((UnkStruct_80056634 *) D_8009F9A0)->unkEE;
    e = &D_8009AD08[((UnkStruct_80056634 *) D_8009F9A0)->unk11E - 1];
    for (i = 0; i < 2; i++) {
        if (D_8009FA58[i] != NULL) {
            func_8005612C(&D_8009F9A0->unk28.unk4.unk24, heading, heading + e->unk0, e->unk2, e->unk4, &e->unk8, &pos,
                          D_8009FA58[i]->unkAC->unkA8, D_8009FA58[i]->unkAC->unkBC);
            func_80017B60(D_8009FA58[i]->unkAC->unkAC);
            func_800177AC(&pos);
            func_80017860(heading, e->unk2, 0);
            D_8009FA58[i]->unkAC->unkA6 = D_8009FA58[i]->unkAC->unkA7 = 1;
            D_8009FA58[i]->unkAC->unkAA = 0;
        }
    }
}

void func_8005678C(UnkStruct_80047088 *obj, s32 index, UnkStruct_80044610 *out, s32 arg3) {
    UnkStruct_80044610 pos;
    UnkStruct_8009AD08 *e;
    s32 heading;

    heading = obj->unkB0;
    pos = obj->unk0.unk28.unk34;
    e = &D_8009AD08[index];
    func_8005612C(&pos, heading, heading + e->unk0, e->unk2, e->unk4, &e->unk8, out, obj->unkAC->unkA8,
                  obj->unkAC->unkBC);
    if (arg3 != 0) {
        func_80017860(obj->unkB0 + e->unk0, e->unk2, 0);
        func_800177AC(out);
    }
}

s32 func_80056870(UnkStruct_80047088 *obj) {
    UnkStruct_80044610 out;
    UnkStruct_80044610 pos;
    u32 index;
    s32 n;
    s32 r;

    index = (func_80019668() & 7) + 9;
    pos = obj->unk0.unk28.unk34;
    for (n = 8; n > 0; n--) {
        func_8005678C(obj, index, &out, 0);
        r = func_80055EE8(&pos, &out);
        if (r == 0) {
            break;
        }
        index++;
        if (index >= 0x11) {
            index = 9;
        }
    }
    if (r != 0) {
        return -1;
    }
    return index;
}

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

void func_80057864(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_8009F7C0[i] = func_8001E620(i);
    }
}

s32 func_800578B4(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 5:
            return func_8005908C(msg, actor, arg2, arg3);
    }
    return 0;
}

s32 func_800578E4(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 5:
            return func_8002AD58(msg, actor, arg2, arg3);
        default:
            return 0;
    }
}

UnkStruct_80052D7C *func_80057914(UnkStruct_80047088 *obj) {
    UnkStruct_8004D444 def;
    UnkStruct_80057914 rec;

    def.unk0 = func_80059ABC;
    def.unk8 = &rec.unk0;
    def.unk4 = NULL;
    def.unkC = NULL;
    rec.unk0.unk4 = 0x12;
    rec.unk0.unk0.unk1 = obj->unk0.unk14;
    rec.unk0.unk1D = obj->unk0.unk17;
    rec.unk0.unk1C = obj->unk0.unk18;
    rec.unk0.unk14 = obj->unk0.unk24;
    rec.unk0.unk18 = obj->unk0.unk1C;
    rec.unk0.unk1A = obj->unk0.unk1A;
    func_80017668(&obj->unk0.unk28, 0, &rec.unk0.unk8);
    rec.unk24 = obj;
    rec.unk0.unk20 = 0;
    rec.unk0.unk21 = 0;
    rec.unk0.unk1F = 0;
    rec.unk0.unk22 = obj->unk0.unk92;
    rec.unk0.unk23 = obj->unk0.unk93;
    return (UnkStruct_80052D7C *) func_8004D444(&def);
}

INCLUDE_ASM("asm/nonmatchings/41EA0", func_800579D4);

INCLUDE_ASM("asm/nonmatchings/41EA0", func_80057E40);

void func_80058210(UnkStruct_80047088 *obj, s32 damage) {
    s16 health;
    s32 old;
    s32 v;
    s32 shake;

    health = obj->unk0.unk1C;
    old = obj->unk0.unk1C;
    if (damage > 0 && D_8009FA8C[obj->unkAC->unkC1] == 0 && obj->unkAC->unk326 <= 0) {
        health -= damage;
        obj->unk0.unk1C = health;
        obj->unkDC->unk0.unk1C = health;
        v = obj->unkAC->unkA2 + damage * 0x1400 / obj->unk0.unk1E;
        if (v >= 0) {
            if (v <= 0x1C2) {
                obj->unkAC->unkA2 = v;
            } else {
                obj->unkAC->unkA2 = 0x1C2;
            }
        } else {
            obj->unkAC->unkA2 = 0;
        }
        if (v >= 0) {
            shake = 0x200;
            if (v <= 0x200) {
                shake = v;
            }
        } else {
            shake = 0;
        }
        if (D_8009FA94->unk5C != 0) {
            shake /= 2;
        }
        func_80057358(obj, shake);
        if (obj->unk0.unk20 != 0 && !(obj->unk0.unk24 & 0x40000)) {
            func_8003BA50(&obj->unk0, old);
        }
    }
}

void func_80058378(UnkStruct_80047088 *obj, s32 damage, s32 from) {
    UnkStruct_8002AD58 *actor;
    s32 i;

    func_80058210(obj, damage);
    if (obj->unk0.unk1C < 0) {
        obj->unk0.unk8C = from;
    }
    if (damage > 0) {
        obj->unk0.unk24 |= 0x2000000;
        obj->unkDC->unk0.unk24 |= 0x2000000;
    }
    if (obj->unk0.unk94 != NULL) {
        actor = func_8004D664(from & 0x3FFFFFFF);
        func_80069D68(obj->unk0.unk94, obj->unk0.unk1C < 0, actor != NULL ? actor->unk14 & 0x3FFF : -1, &obj->unk0);
    }
    if (D_8009FA0C >= 2 && D_8009FA94->unk5C == 0) {
        for (i = 0; i < 2; i++) {
            if (obj->unkAC->unkC1 != i && D_8009FA58[i] != NULL) {
                func_80058210(D_8009FA58[i], damage);
            }
        }
    }
}

/* Message 0xE or another: an UnkStruct_8003C9FC or an actor that hit it. */
s32 func_800584BC(s32 msg, UnkStruct_80047088 *obj, uintptr_t arg2) {
    UnkStruct_8003C9FC *hit;
    UnkStruct_8002AD58 *actor;
    s32 from;
    s32 damage;
    s32 kind;

    hit = (UnkStruct_8003C9FC *) arg2;
    if (msg == 0xE) {
        from = 0;
        if (hit->unk8 != NULL) {
            from = hit->unk8->unk8 | 0x40000000;
        }
        damage = (s16) hit->unk4;
        if ((u8) hit->unk6 == 0x10) {
            obj->unkAC->unk31A = 0x258;
            func_800402DC(&obj->unk0, 0xCD, NULL, 1, NULL);
        }
    } else {
        actor = (UnkStruct_8002AD58 *) arg2;
        if (actor->unk24 & 0x40) {
            return 0;
        }
        damage = (s16) actor->unk1A;
        from = actor->unk8;
    }
    if (damage > 0) {
        kind = (u8) hit->unk6;
        if (kind >= 2) {
            obj->unk0.unk19 |= (kind << 3) & 0x7F0;
        }
        func_80058378(obj, damage, from);
    }
    return 0;
}

/* Its commands 0x5F to 0x62. */
void func_800585B8(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p;
    s32 i;
    s32 op;
    s32 arg;

    p = obj->unkAC;
    for (i = 0; i < 4;) {
        op = obj->unk0.unkC[i].unk0;
        if (op == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (op) {
            case 0x5F:
                p->unk6C = NULL;
                break;
            case 0x60:
                obj->unkAC->unkD0 += arg << 7;
                break;
            case 0x61:
                p->unkA4 = arg;
                p->unkA6 = p->unkA7 = 1;
                p->unkAA = 0;
                p->unkAE = 900;
                break;
            case 0x62:
                if (p->unkC0 == 0) {
                    p->unk2FD = arg;
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}
