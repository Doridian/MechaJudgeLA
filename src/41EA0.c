#include "common.h"
#include "41EA0.h"
#include "A7CC.h"
#include "game/model.h"
#include "psyq/libgte.h"
#include "game/object.h"
#include "game/player.h"
#include "game/fixed.h"
#include "1ADB4.h"
#include "280BC.h"
#include "2B10C.h"
#include "2FD70.h"
#include "356F8.h"
#include "3D084.h"
#include "4214.h"
#include "48F14.h"
#include "51FD8.h"
#include "550BC.h"
#include "5A31C.h"
#include "5CCC4.h"
#include "A874.h"
#include "EB18.h"
#include "text0.h"
#ifdef TARGET_PC
#include "port_controls.h"
#include "port_game.h"
#endif

/* (550BC's: keeps a place inside D_800A2950's bounds.) */
s32 func_8006943C(UnkStruct_80044610 *pos);

/* 64 steps of up to 2 each way, the last 32 the first 32's opposites.  No
   code uses it, so it may be another object's: 3803C's data is before it,
   and those between the two have none. */
static s8 D_8009AC74[64][2] = {
    { -1, -1 }, { 1, 0 }, { 2, 0 }, { -1, 1 }, { -1, -1 }, { 1, -1 }, { 2, -1 }, { 0, 1 },
    { 0, 1 }, { -1, 0 }, { 1, -1 }, { 2, -2 }, { -1, 0 }, { 1, 1 }, { 1, -1 }, { 1, -2 },
    { 0, -2 }, { 0, -1 }, { -1, 1 }, { 1, 1 }, { 1, 0 }, { -1, 1 }, { -1, -1 }, { -1, -2 },
    { 0, 1 }, { 1, 0 }, { -1, -1 }, { -2, -2 }, { 1, -1 }, { -1, -1 }, { -2, -1 }, { 0, 1 },
    { 1, 1 }, { -1, 0 }, { -2, 0 }, { 1, -1 }, { 1, 1 }, { -1, 1 }, { -2, 1 }, { 0, -1 },
    { 0, -1 }, { 1, 0 }, { -1, 1 }, { -2, 2 }, { 1, 0 }, { -1, -1 }, { -1, 1 }, { -1, 2 },
    { 0, 2 }, { 0, 1 }, { 1, -1 }, { -1, -1 }, { -1, 0 }, { 1, -1 }, { 1, 1 }, { 1, 2 },
    { 0, -1 }, { -1, 0 }, { 1, 1 }, { 2, 2 }, { -1, 1 }, { 1, 1 }, { 2, 1 }, { 0, -1 },
};

s8 D_8009ACF4[2][10] = {
    { 16, 32, 16, 32, -1, -1, 8, 16, 1, 1 },
    { 16, 32, 8, 16, 8, 16, 0, 0, 1, 1 },
};

UnkStruct_8009AD08 D_8009AD08[] = {
    { 0, 330, -1, { 0, 0x4000, 0 } },
    { 0, 530, -1, { 0, 0, 0x2000 } },
    { 0, 930, -1, { 0, 0x4000, 0x2000 } },
    { 1024, 330, -1, { 0, 0x4000, 0x2000 } },
    { 3072, 330, -1, { 0, 0x4000, 0x2000 } },
    { 0, 430, 0, { 0, 0x5000, 0 } },
    { 512, 330, -1, { 0, 0x4000, 0x2000 } },
    { 3584, 330, -1, { 0, 0x4000, 0x2000 } },
    { 2048, 330, -1, { 0, 0x4000, 0x2000 } },
    { 1536, 512, 0xB000, { 0, 0, 0 } },
    { 2560, 512, 0xB000, { 0, 0, 0 } },
    { 3584, 512, 0xB000, { 0, 0, 0 } },
    { 512, 512, 0xB000, { 0, 0, 0 } },
    { 512, 768, 0x9000, { 0, 0, 0 } },
    { 1536, 768, 0x9000, { 0, 0, 0 } },
    { 2560, 768, 0x9000, { 0, 0, 0 } },
    { -512, 768, 0x9000, { 0, 0, 0 } },
    { 0, 512, 0xB000, { 0, 0, 0 } },
    { 0, 255, -1, { 0, 0x5800, 0 } },
};

/* The places a view tries, for D_8009AEC4: entries of D_8009AD08
   (its third row is not used). */
s8 D_8009AE84[8][8] = {
    { 3, 0, 1, 2, -1, -1, -1, -1 },
    { 3, 18, 0, 1, 2, -1, -1, -1 },
    { 3, 2, -1, -1, -1, -1, -1, -1 },
    { 3, 5, 2, -1, -1, -1, -1, -1 },
    { 4, 6, 5, 2, -1, -1, -1, -1 },
    { 4, 7, 5, 2, -1, -1, -1, -1 },
    { 4, 8, 5, 2, -1, -1, -1, -1 },
    { 4, 1, 5, 2, -1, -1, -1, -1 },
};

UnkStruct_8009AEC4 D_8009AEC4[] = {
    { D_8009AE84[0], 4 },
    { D_8009AE84[0], 5 },
    { D_8009AE84[0], 6 },
    { D_8009AE84[0], 7 },
    { D_8009AE84[3], 4 },
    { D_8009AE84[1], 8 },
    { D_8009AE84[1], 10 },
    { D_8009AE84[4], 5 },
    { D_8009AE84[4], 7 },
    { D_8009AE84[5], 5 },
    { D_8009AE84[5], 7 },
    { D_8009AE84[0], 5 },
    { D_8009AE84[0], 7 },
    { D_8009AE84[6], 5 },
    { D_8009AE84[7], 5 },
};

/* The buttons per player (func_80056924): a common in eu and de, but us has
   it in this object's .sbss, where 48F14 reaches its two words as if they
   were its own (its func_80059DB8). */
#if VERSION_US
BSS_GLOBAL(D_8009F7C0);
#ifndef TARGET_PC
__asm__(".globl D_8009F7C4; D_8009F7C4 = D_8009F7C0 + 4");
#endif
BSS s32 D_8009F7C0[2];
static s32 D_8009F7C8[2]; /* (no code uses it) */
#else
s32 D_8009F7C0[2];
#endif

/* .bss */
static u8 D_800A2290[2][8]; /* per player, eight random values from 7 to 14 (func_80056924) */

/* Commons */
s32 D_8009FA64; /* how far apart the two players are (func_80053730) */

/* Sets up its unk25C, a model of its own: one frame, one size. */
void func_800516A0(UnkStruct_80047088 *obj) {
    UnkStruct_8003CDAC *model;
    UnkStruct_80013F08 *info;
    s32 i;

    model = &obj->unkAC->unk2A8;
    model->unk0 = 0;
    model->unkC.unk1.unk0 = 1;
    model->unk4 = 0;
    model->unk8 = NULL;
    model->unk10 = NULL;
    model->unk14 = NULL;
    model->unk18 = NULL;
    model->unk1C = NULL;
    model->unk20 = NULL;
    model->unk24 = NULL;
    model->unk28 = NULL;
    model->unk2C = NULL;
    model->unk38 = NULL;
    model->unkC.unk1.unk2_0 = 1;
    model->unkC.unk1.unk2_4 = 0;
    model->unkC.unk1.unk3_0 = 0;
    model->unkC.unk1.unk3_1 = 0;
    model->unkC.unk1.unk3_2 = 0;
    model->unkC.unk1.unk3_3 = 1;
    model->unkC.unk1.unk3_4 = 0;
    model->unkC.unk1.unk3_5 = 0;
    model->unkC.unk1.unk3_6 = 0;
    model->unkC.unk1.unk3_7 = 0;
    for (i = 0; i < 4; i++) {
        model->unk30[i] = 0;
    }
    info = (UnkStruct_80013F08 *) (model + 1);
    model->unk34 = info;
    info->unk0 = 1;
    info->unk4 = 0x10;
    func_80013BD8(&obj->unkAC->unk25C, model, 0);
    COPY_MATRIX_FIELDS(obj->unkAC->unk25C.unk4, obj->unk0.unk28.unk4);
    obj->unkAC->unk25C.unk34 = obj->unk0.unk28.unk34;
}

/* Its box from the model's frame and how far it is from unkAD 0 (0) to 1
   (0x10000), and its unk25C's size. */
void func_800518A8(UnkStruct_8003CF6C *model, UnkStruct_800518A8 *box, s32 t, UnkStruct_80047088 *obj) {
    UnkStruct_800175F8 *frame;
    UnkStruct_8003CF6C *own;
    s32 x;
    s32 z;
    s32 w;
    s32 d;
    s32 y;
    s32 h;
    s32 top;
    s32 bottom;
    s32 v;
    s32 level;
    s32 flat;

    frame = &model->unk0->unk34->unk8[model->unk48];
    d = frame->unkA;
    z = frame->unk0.vz;
    w = frame->unk0.pad;
    x = frame->unk0.vx;
    z += (d * t) >> 16;
    level = (-(t * 77 << 1) >> 16) + 174;
    w += (w * (t >> 2)) >> 16;
    d *= (t >> 4) + 0x1000;
    d >>= 12;
    box->unk0[0].vy = level;
    box->unk0[1].vy = level;
    box->unk0[2].vy = level;
    box->unk0[3].vy = level;
    box->unk0[0].vx = x - w;
    box->unk0[0].vz = z + d;
    box->unk0[1].vx = x + w;
    box->unk0[1].vz = z + d;
    box->unk0[2].vx = x + w;
    box->unk0[2].vz = z - d;
    box->unk0[3].vx = x - w;
    box->unk0[3].vz = z - d;
    func_80010750(&model->unk4);
    func_80010234(box->unk0, box->unk20, 4);
    y = (-(t * 358) >> 17) + 294;
    h = ((0x10000 - t) * 51) >> 17;
    top = y + h;
    bottom = y - h;
    own = &obj->unkAC->unk25C;
    own->unk44 = y;
    frame = &obj->unkAC->unk2A8.unk34->unk8[0];
    frame->unk0.vx = x;
    frame->unk0.pad = w;
    y *= y;
    frame->unkA = d;
    d *= d;
    w *= w;
    frame->unk0.vy = top;
    frame->unk0.vz = z;
    frame->unk8 = bottom;
    v = SquareRoot12((w + y + d) >> 8);
    flat = (w + d) >> 8;
    own->unk40 = v << 2;
    frame->unkC = own->unk40 >> 4;
    v = SquareRoot12(flat) << 2;
    v >>= 4;
    own->unk46 = v;
    frame->unkE = v;
}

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

/* What it does when it touches other's boxes (hits, 0x8000 down: which). */
void func_80051CC4(UnkStruct_80047088 *obj, UnkStruct_80044610 *pos, s32 arg2, UnkStruct_800175F8 *box,
                   UnkStruct_8009AA38 *m, UnkStruct_800188D0 *inv, s32 flags) {
    SVECTOR rel;
    SVECTOR in;
    SVECTOR push;
    SVECTOR out;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 inx;
    s32 inz;
    s32 size;
    UnkStruct_800471C4 *p;

    rel.vx = (pos->unk0 - m->unk24.unk0) >> 4;
    rel.vy = (pos->unk4 - m->unk24.unk4) >> 4;
    rel.vz = (pos->unk8 - m->unk24.unk8) >> 4;
    func_80010820(inv);
    func_8001010C(&rel, &in, 1);
    size = 0x2400;
    dx = in.vx - box->unk0.vx;
    dy = in.vy - box->unk0.vy;
    dz = in.vz - box->unk0.vz;
    if (flags & 0x400) {
        size = 0x4000;
    }
    push.vx = size;
    if (dx < 0) {
        push.vx = -size;
    }
    push.vy = size;
    if (dy < 0) {
        push.vy = -size;
    }
    push.vz = size;
    if (dz < 0) {
        push.vz = -size;
    }
    if ((((dy >> 31) + dy) ^ (dy >> 31)) < (s16) box->unk8) {
        push.vy = 0;
        inx = (((dx >> 31) + dx) ^ (dx >> 31)) < box->unk0.pad;
        inz = (((dz >> 31) + dz) ^ (dz >> 31)) < box->unkA;
        if (inz && inx) {
            push.vz /= 2;
            push.vx /= 2;
        } else if (inx) {
            push.vx = 0;
        } else if (inz) {
            push.vz = 0;
        }
    }
    func_80010820(&m->unk0);
    func_8001010C(&push, &out, 1);
    p = obj->unkAC;
    p->unkEC.unk64.unk0 += out.vx * 16;
    p->unkEC.unk64.unk8 += out.vz * 16;
}

void func_80051EB8(UnkStruct_80047088 *obj, UnkStruct_8003CF6C *other, s32 hits, s32 flags) {
    s32 away[2];
    UnkStruct_800188D0 inv;
    UnkStruct_8003CF6C *model;
    UnkStruct_80013F08 *info;
    UnkStruct_800175F8 *box;
    s32 d;
    s32 i;
    s32 size;
    u32 bit;

    if (hits & 1) {
        away[0] = other->unk34.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
        away[1] = other->unk34.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
        d = func_8001A7AC(away) - (other->unk40 + obj->unk0.unk28.unk40);
        d = d < -0x1000 ? -0x1000 : d > 0x1000 ? 0x1000 : d;
        d *= D_8009F9FC;
        func_8001ABE0(d * 2, away);
        obj->unkAC->unkEC.unk64.unk0 += away[0];
        obj->unkAC->unkEC.unk64.unk8 += away[1];
    } else {
        info = other->unk0->unk34;
        box = &info->unk8[other->unk48];
        func_80019470(&other->unk4.unk0, &inv);
        bit = 0x8000;
        i = info->unk0 - 1;
        size = (s16) obj->unk0.unk28.unk0->unk34->unk8[obj->unkDC->unk0.unk28.unk48].unkE;
        model = &obj->unk0.unk28;
        for (; i >= 0; i--) {
            if (hits & bit) {
                func_80051CC4(obj, &model->unk34, size, box, &other->unk4, &inv, flags);
            }
            bit >>= 1;
            /* the next box's frames */
            box = (UnkStruct_800175F8 *) ((u8 *) box + info->unk4);
        }
    }
    obj->unkB8 |= 0x10;
}

/* Whether it touches an actor (its model, or its unk25C): 1, once hurt
   and pushed. */
s32 func_80052098(UnkStruct_80047088 *obj, UnkStruct_8003CF6C *model, UnkStruct_8003CF6C *other,
                  UnkStruct_8002AD58 *actor) {
    s32 a;
    s32 b;
    s32 dy;
    s32 t;
    s32 dx;
    s32 flags;
    s32 hits;

    flags = actor->unk24;
    a = model->unk34.unk8 - other->unk34.unk8;
    dy = model->unk34.unk4 - other->unk34.unk4;
    dx = model->unk34.unk0 - other->unk34.unk0;
    if (a < 0) {
        a = -a;
    }
    b = dx;
    if (b < 0) {
        b = -b;
    }
    if (a < b) {
        a ^= b;
        b ^= a;
        a ^= b;
    }
    if ((a >> 1) < b) {
        t = a + b;
        t = (t << 6) + (t << 3) + (t << 1) + a + (b << 5);
        b = a - b;
        a = t >> 7;
    }
    if (a + (b >> 2) - (b >> 6) - (((s16) model->unk46 + (s16) other->unk46) << 4) < 0
        && (((dy >> 31) + dy) ^ (dy >> 31)) - (((s16) model->unk44 + (s16) other->unk44) << 4) < 0) {
        hits = func_80061CAC(model, other);
        if (hits != 0) {
            func_80058378(obj, (s16) actor->unk1A, actor->unk8);
            func_80051EB8(obj, other, hits, flags);
            return 1;
        }
    }
    return 0;
}

/* How many actors it touches: those near it, and the other player. */
s32 func_8005220C(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p;
    UnkStruct_800A8DC0 *near;
    UnkStruct_8003CF6C *from;
    UnkStruct_8003CF6C *model;
    UnkStruct_800A8DC0_4 *e;
    UnkStruct_80047088 *other;
    s32 count;
    s32 n;
    s32 i;

    p = obj->unkAC;
    near = &D_800A8DC0[p->unkC1];
    if (near->unk0 == 0 && D_8009FA0C == 1) {
        return 0;
    }
    from = &obj->unk0.unk28;
    model = &p->unk25C;
    COPY_MATRIX_FIELDS(model->unk4, from->unk4);
    p->unk25C.unk34 = obj->unk0.unk28.unk34;
    e = near->unk4;
    n = near->unk0;
    count = 0;
    for (i = ((8 - n) >> 31 & (8 - n)) + n; i > 0; i--, e++) {
        if (e->unk0 == e->unk4->unk8) {
            count += func_80052098(obj, model, &e->unk4->unk28, e->unk4);
        }
    }
    if (D_8009FA0C == 2) {
        other = D_8009FA58[1 - p->unkC1];
        if (!(other->unk0.unk24 & 4)) {
            count += func_80052098(obj, model, &other->unkAC->unk25C, &other->unk0);
        }
    }
    return count;
}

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
#ifdef TARGET_PC
        port_wall_caller = i;
#endif
        hits |= func_800684AC(&box->unk20[i], &corners[i], &out[i], 0, 0) & 7;
    }
    for (i = 0; i < 4; i++) {
        hits <<= 3;
#ifdef TARGET_PC
        port_wall_caller = i;
#endif
        hits |= func_800684AC(&corners[i], &corners[(i + 1) & 3], &out[i + 4], 0, 0) & 7;
    }
#ifdef TARGET_PC
    port_wall_caller = 0;
#endif
    return hits;
}

/* Its push into move, once: 1 if there was one. */
s32 func_80052550(UnkStruct_80047088 *obj, UnkStruct_80044610 *move) {
    UnkStruct_800518A8 *box;
    s32 shift;

    box = &obj->unkAC->unkEC;
    if (box->unk64.unk0 != 0 || box->unk64.unk4 != 0 || box->unk64.unk8 != 0) {
        if (obj->unkB9 & 1) {
            box->unk64.unk0 >>= 1;
            box->unk64.unk4 >>= 1;
            box->unk64.unk8 >>= 1;
        }
        if (obj->unkAC->unkAD != 0 || obj->unkAC->unkEC.unk5B != 0) {
            shift = 1;
        } else {
            shift = 0;
        }
        move->unk0 += box->unk64.unk0 >> shift;
        move->unk4 += box->unk64.unk4 >> shift;
        move->unk8 += box->unk64.unk8 >> shift;
        func_8001A180(&box->unk64);
        func_8001AC28(&box->unk70, &box->unk64, -func_8001AB00(&box->unk64, &box->unk70), &box->unk70);
        box->unk70.unk0 -= box->unk70.unk0 / 8;
        box->unk70.unk4 -= box->unk70.unk4 / 8;
        if (box->unk70.unk4 > 0x100) {
            box->unk70.unk4 = 0;
        }
        box->unk70.unk8 -= box->unk70.unk8 / 8;
        box->unk64.unk8 = 0;
        box->unk64.unk4 = 0;
        box->unk64.unk0 = 0;
        return 1;
    }
    return 0;
}

/* Pushes it from what its box touches (func_80052410). */
void func_80052708(UnkStruct_80047088 *obj, s32 twice) {
    UnkStruct_80044610 corners[4];
    UnkStruct_80044610 out[8];
    UnkStruct_800518A8 *box;
    s32 hits;
    s32 seen;
    s32 side;
    s32 bit;
    s32 half;
    s32 x;
    s32 z;
    s32 cx;
    s32 cz;
    s32 i;

    box = &obj->unkAC->unkEC;
    hits = func_80052410(obj, corners, out);
    box->unk20[0] = corners[0];
    box->unk20[1] = corners[1];
    box->unk20[2] = corners[2];
    box->unk20[3] = corners[3];
    if (hits != 0) {
        seen = 0;
        cx = (corners[0].unk0 + corners[1].unk0 + corners[2].unk0 + corners[3].unk0) >> 2;
        cz = (corners[0].unk8 + corners[1].unk8 + corners[2].unk8 + corners[3].unk8) >> 2;
        for (i = 7; i >= 0; i--) {
            side = hits & 7;
            hits >>= 3;
            if (side != 0 && !(seen & (bit = 1 << side))) {
                seen |= bit;
                obj->unkB8 = side;
                x = cx - out[i].unk0;
                z = cz - out[i].unk8;
                switch (side) {
                    case 1:
                        z = 0;
                        break;
                    case 2:
                        x = 0;
                        break;
                    case 3:
                        half = (x + z) / 2;
                        z = half / 2;
                        x = z;
                        break;
                    case 4:
                        half = (x - z) / 2;
                        x = half / 2;
                        z = -half / 2;
                        break;
                }
                if (x < 0) {
                    x = -0x24000;
                } else if (x > 0) {
                    x = 0x24000;
                }
                if (z < 0) {
                    z = -0x24000;
                } else if (z > 0) {
                    z = 0x24000;
                }
                if (twice != 0) {
                    x *= 2;
                    z *= 2;
                }
                box->unk64.unk0 += x;
                box->unk64.unk8 += z;
            }
        }
    }
}

/* The model's parts to its fifth, each its own turn and place put after
   the part's before it: the third's is b, the fifth's a. */
void func_80052960(UnkStruct_8003CF6C *model, UnkStruct_8009AA38 *a, UnkStruct_8009AA38 *b) {
    UnkStruct_8009AA38 part;
    UnkStruct_8009AA38 parts[4];
    UnkStruct_8009AA38 *prev;
    UnkStruct_8009AA38 *cur;
    UnkStruct_8003CDAC *mesh;
    UnkStruct_8003A90C *group;
    s16 *keys;
    s32 frame;
    s32 depth;
    s32 flags;
    s32 i;
    s32 first;

    mesh = model->unk0;
    first = model->unk4.unk0.unk0[0].unk0;
    parts[0].unk0.unk0[0].unk4 = model->unk4.unk0.unk0[0].unk4;
    parts[0].unk0.unk0[0].unk8 = model->unk4.unk0.unk0[0].unk8;
    parts[0].unk0.unk0[1].unk0 = model->unk4.unk0.unk0[1].unk0;
    parts[0].unk0.unk0[1].unk4 = model->unk4.unk0.unk0[1].unk4;
    parts[0].unk0.unk0[1].unk8 = model->unk4.unk0.unk0[1].unk8;
    parts[0].unk0.unk0[2].unk0 = model->unk4.unk0.unk0[2].unk0;
    parts[0].unk0.unk0[2].unk4 = model->unk4.unk0.unk0[2].unk4;
    parts[0].unk0.unk0[2].unk8 = model->unk4.unk0.unk0[2].unk8;
    parts[0].unk24.unk0 = model->unk4.unk24.unk0;
    parts[0].unk24.unk4 = model->unk4.unk24.unk4;
    parts[0].unk24.unk8 = model->unk4.unk24.unk8;
    parts[0].unk0.unk0[0].unk0 = first;
    group = mesh->unk14;
    keys = mesh->unk18;
    frame = model->unk48;
    for (i = 1;; group++, i++) {
        flags = group->unk7;
        depth = group->unk0;
        func_80018DC0(flags & 4 ? group->unkE : keys[frame + group->unkE], flags & 2 ? group->unk10 : keys[frame + group->unk10],
                      flags & 1 ? group->unk12 : keys[frame + group->unk12], &part.unk0);
        part.unk24.unk0 = (flags & 0x20 ? group->unk8 : keys[frame + group->unk8]) << 4;
        part.unk24.unk4 = (flags & 0x10 ? group->unkA : keys[frame + group->unkA]) << 4;
        part.unk24.unk8 = (flags & 8 ? group->unkC : keys[frame + group->unkC]) << 4;
        prev = &parts[depth - 1];
        cur = &parts[depth];
        func_80010820(&prev->unk0);
        func_8001006C(part.unk0.unk0, cur->unk0.unk0, 4);
        cur->unk24.unk0 += prev->unk24.unk0;
        cur->unk24.unk4 += prev->unk24.unk4;
        cur->unk24.unk8 += prev->unk24.unk8;
        if (group->unk7 & 0x80) {
            break;
        }
        if (i == 3) {
            COPY_MATRIX_FIELDS(*b, *cur);
        }
        if (i == 5) {
            COPY_MATRIX_FIELDS(*a, *cur);
            break;
        }
    }
}

void func_80052D7C(UnkStruct_80052D7C *obj, s32 dt) {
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

/* How much a fall at `speed` hurts. */
s32 func_80052F54(UnkStruct_80047088 *obj, s32 speed) {
    if (speed > 0x93333) {
    if (speed > 0x300000) {
        speed = 0x300000;
    }
    speed -= 0x93333;
    speed <<= 9;
    speed /= 183501;
    speed <<= 7;
    if (speed <= 0x8000) {
        speed = MUL_FIXED16_K(speed, 0x9CC4);
    } else if (speed <= 0xC000) {
        speed = MUL_FIXED16_K(MUL_FIXED16(speed, SquareRoot12(speed) << 2), 0xDDB3);
    } else {
        speed = MUL_FIXED16(speed, speed);
    }
    speed = MUL_FIXED16(obj->unk0.unk1E, speed);
    speed *= 100;
    switch (*(obj->unkAC->unkC1 != 0 ? &D_8009FA94->unk98 : &D_8009FA94->unk8)) {
        case 2:
            speed /= 150;
            break;
        case 1:
            speed /= 125;
            break;
        case 0:
            speed /= 100;
            break;
        case 3:
            speed = 0;
            break;
    }
    return speed;
    }
    return 0;
}

/* What it stands on does to it, by its kind: moves it along, changes how
   it goes, hurts or heals it. */
void func_80053188(UnkStruct_80047088 *obj, s32 kind) {
    UnkStruct_8003C9FC rec;
    s32 slow;
    s32 v;

    slow = 0;
#if VERSION_EU || VERSION_DE
    if (obj->unkB9 & 1) {
        return;
    }
#endif
    switch (kind) {
        case 0x20:
            obj->unk0.unk28.unk4.unk24.unk8 += 0x200;
            break;
        case 0x21:
            obj->unk0.unk28.unk4.unk24.unk8 += 0x400;
            break;
        case 0x22:
            obj->unk0.unk28.unk4.unk24.unk8 -= 0x200;
            break;
        case 0x23:
            obj->unk0.unk28.unk4.unk24.unk8 -= 0x400;
            break;
        case 0x24:
            obj->unk0.unk28.unk4.unk24.unk0 += 0x200;
            break;
        case 0x25:
            obj->unk0.unk28.unk4.unk24.unk0 += 0x400;
            break;
        case 0x26:
            obj->unk0.unk28.unk4.unk24.unk0 -= 0x200;
            break;
        case 0x27:
            obj->unk0.unk28.unk4.unk24.unk0 -= 0x400;
            break;
        case 0x2B:
            obj->unk0.unk28.unk4.unk24.unk0 -= 146;
            break;
        case 0x2A:
            obj->unk0.unk28.unk4.unk24.unk0 += 146;
            break;
        case 0x28:
            obj->unk0.unk28.unk4.unk24.unk8 += 146;
            break;
        case 0x29:
            obj->unk0.unk28.unk4.unk24.unk8 -= 146;
            break;
        case 0x2F:
            obj->unk0.unk28.unk4.unk24.unk0 -= 292;
            break;
        case 0x2E:
            obj->unk0.unk28.unk4.unk24.unk0 += 292;
            break;
        case 0x2C:
            obj->unk0.unk28.unk4.unk24.unk8 += 292;
            break;
        case 0x2D:
            obj->unk0.unk28.unk4.unk24.unk8 -= 292;
            break;
        default:
            rec.unk4 = 0;
            switch (kind) {
                case 0:
                    break;
                case 1:
                    obj->unkAC->unkEC.unk5A = 1;
                    if (*(obj->unkAC->unkC1 != 0 ? &D_8009FA94->unk98 : &D_8009FA94->unk8) == 0) {
                        if (obj->unkAC->unkAD != 0) {
                            break;
                        }
                        if (D_8009FA8C[obj->unkAC->unkC1] == 0) {
                            obj->unkAC->unkDE = 1;
                            obj->unkAC->unk326 = 0;
                            break;
                        }
                    }
                    if (obj->unkAC->unkAD == 0) {
                        obj->unkAC->unk2FD = 1;
                    }
                    break;
                case 2:
                    if (D_8009FA8C[obj->unkAC->unkC1] == 0) {
                        rec.unk4 = 10000;
                    }
                    break;
                case 3:
                    slow = 2;
                    break;
                case 4:
                    slow = 1;
                    break;
                case 5:
                    slow = 3;
                    break;
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    if (D_8009FA8C[obj->unkAC->unkC1] == 0 && (kind != 14 || obj->unkAC->unkC1 == 0)
                        && (kind != 15 || obj->unkAC->unkC1 == 1)) {
                        v = D_8009ACF4[obj->unkAC->unkAD][kind - 6];
                        if (v < 0) {
                            v = 10000;
                        }
                        rec.unk4 = v;
                    }
                    break;
            }
            if ((s16) rec.unk4 != 0) {
                rec.unk0 = kind - 100;
                rec.unk6 = 1;
                rec.unk8 = NULL;
                func_8005908C(14, obj, (uintptr_t) &rec, 0);
            }
            break;
    }
    obj->unkAC->unkEC.unk5B = slow;
}

/* It stands on `on` (NULL: nothing): it moves and turns with it. */
void func_80053514(UnkStruct_80047088 *obj, UnkStruct_8002AD58 *on) {
    UnkStruct_800518A8 *box;
    s32 heading;
    s32 turn;
    s32 from[2];
    s32 to[2];

    heading = 9999; /* none */
    box = &obj->unkAC->unkEC;
    if (on != NULL && obj->unkC4 == on) {
        obj->unk0.unk28.unk4.unk24.unk0 += on->unk28.unk4.unk24.unk0 - box->unk50;
        obj->unk0.unk28.unk4.unk24.unk8 += on->unk28.unk4.unk24.unk8 - box->unk54;
        heading = on->unk4(0xF, on, 0, 0);
        turn = heading - box->unk58;
        if (turn != 0) {
            obj->unkB0 = (obj->unkB0 + turn) & 0xFFF;
            func_8001846C(obj->unkB0, &obj->unkA0.unk0, &obj->unkA0.unk8);
            from[0] = box->unk5C - box->unk50;
            from[1] = box->unk60 - box->unk54;
            to[0] = from[0];
            to[1] = from[1];
            func_8001A578(-turn, to);
            obj->unk0.unk28.unk4.unk24.unk0 += to[0] - from[0];
            obj->unk0.unk28.unk4.unk24.unk8 += to[1] - from[1];
        }
    }
    obj->unkC4 = on;
    if (on != NULL) {
        box->unk50 = on->unk28.unk4.unk24.unk0;
        box->unk54 = on->unk28.unk4.unk24.unk8;
        if (heading == 9999) {
            heading = on->unk4(0xF, on, 0, 0);
        }
        box->unk58 = heading;
        box->unk5C = obj->unk0.unk28.unk4.unk24.unk0;
        box->unk60 = obj->unk0.unk28.unk4.unk24.unk8;
    }
}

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

/* The left stick as buttons (none held already) and how far it is: 0 if
   it isn't there. */
u8 func_800538C8(UnkStruct_800471C4 *p, u32 *buttons, s32 *y, s32 *x) {
    s32 sx;
    s32 sy;
    s32 bits;
    u8 r;

    if ((*buttons & 0xF0000000) || p->unkC0 != 0 || p->unk310 != 0) {
        return 0;
    }
    r = func_8001E7B8(&sx, &sy, p->unkC1, 0);
    if (r != 0) {
        bits = 0;
        sx -= 0x80;
        sy -= 0x80;
        if (sx >= -0x27 && sx < 0x28) {
            sx = 0;
        } else if (sx > 0xE0) {
            sx = 0x100;
        } else if (sx < -0xE0) {
            sx = -0x100;
        }
        if (sx > 0) {
            bits |= 0x20000000;
        } else if (sx < 0) {
            bits |= 0x10000000;
        }
        if (sy >= -0x27 && sy < 0x28) {
            sy = 0;
        } else if (sy > 0xE0) {
            sy = 0x100;
        } else if (sy < -0xE0) {
            sy = -0x100;
        }
        if (sy > 0) {
            bits |= 0x80000000;
        } else if (sy < 0) {
            bits |= 0x40000000;
        }
        *buttons |= bits;
        *y = ((sy >> 31) + sy) ^ (sy >> 31);
        *x = ((sx >> 31) + sx) ^ (sx >> 31);
    }
    return r;
}

/* A frame of its motion as unkAD 1: what the buttons and the stick ask for,
   then `steps` steps of it.  How much its falls hurt it. */
s32 func_80053A74(UnkStruct_80047088 *obj, s32 dt, s32 steps, u32 buttons) {
    UnkStruct_80044610 move;
    UnkStruct_80044610 tmp;
    UnkStruct_80044610 old;
    s32 lean[2]; /* the stick's, y and x */
    s32 slope[2];
    s32 flat[2];
    s32 kind;
    UnkStruct_8002AD58 *on;
    s32 kind2;
    UnkStruct_8002AD58 *on2;
    s32 hurt;
    u8 stick;
    UnkStruct_800471C4 *p;
    s32 mode;
    s32 anim;
    s32 i;
    s32 still;
    s32 rub;
    s32 side;
    s32 speed;
    s32 diag;
    s32 d;
    s32 k;
    s32 pushed;
    s32 max;
    s32 a;
    s32 turn;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 h;

    mode = 0;
    hurt = 0;
    p = obj->unkAC;
    anim = 0x28;
    stick = func_800538C8(p, &buttons, &lean[0], &lean[1]);
    if (buttons & 0x2000000) {
        if (buttons & 0x8000000) {
            mode = 0x13;
            anim = 0x2A;
        } else if (buttons & 0x40000000) {
            mode = 1;
            anim = 0x29;
        } else if (buttons & 0x80000000) {
            mode = 2;
            anim = 0x29;
        } else if (buttons & 0x200000) {
            mode = 6;
            anim = 0x29;
        } else if (buttons & 0x100000) {
            mode = 5;
            anim = 0x29;
        }
        if (buttons & 0x20000000) {
            mode |= 0x40;
            anim = 0x29;
        } else if (buttons & 0x10000000) {
            mode |= 0x20;
            anim = 0x29;
        }
    } else {
        if (buttons & 0x8000000) {
            mode = 0x13;
            anim = 0x2A;
        } else if (buttons & 0x40000000) {
            mode = 3;
            anim = 0x29;
        } else if (buttons & 0x80000000) {
            mode = 4;
            anim = 0x29;
        } else if (buttons & 0x200000) {
            mode = 8;
            anim = 0x29;
        } else if (buttons & 0x100000) {
            mode = 7;
            anim = 0x29;
        }
        if (buttons & 0x20000000) {
            mode |= 0x40;
            anim = 0x29;
        } else if (buttons & 0x10000000) {
            mode |= 0x20;
            anim = 0x29;
        }
    }
    obj->unkBB = mode & 0x1F;
    if ((mode & 0x1F) == 0) {
        p->unkDC += dt;
        if (p->unkDC > 0x800) {
            p->unkDC = 0x800;
        }
    } else {
        p->unkDC = 0;
    }
    func_800471C4(anim, obj);
    for (i = steps; i > 0; i--) {
        still = 0;
        if (stick) {
            if (mode & 0x40) {
                p->unkC2 = (lean[1] * 96) >> 7;
            } else if (mode & 0x20) {
                p->unkC2 = -(lean[1] * 96) >> 7;
            } else {
                p->unkC2 = 0;
            }
        } else {
            if (mode & 0x40) {
                if (p->unkC2 < 0) {
                    p->unkC2 = 0;
                }
                p->unkC2 += FRAME_LENGTH(dt);
            } else if (mode & 0x20) {
                if (p->unkC2 > 0) {
                    p->unkC2 = 0;
                }
                p->unkC2 -= FRAME_LENGTH(dt);
            } else {
                p->unkC2 = 0;
            }
            p->unkC2 = p->unkC2 < -96 ? -96 : (p->unkC2 > 96 ? 96 : p->unkC2);
        }
        turn = p->unkC2;
        obj->unkB0 += obj->unkB8 != 0 ? turn >> 3 : turn >> 1;
        rub = 0xCCC;
        if (p->unkDC > 0x700) {
            rub = (p->unkDC - 0x700) * 0x5334 / 256 + 0xCCC;
        }
        if (obj->unkB8 != 0) {
            rub = 0x6000;
            if (obj->unkBB != (mode & 0x1F)) {
                if (obj->unkBB >= 1 && obj->unkBB <= 8) {
                    obj->unkBB = 0;
                }
            }
#ifdef TARGET_PC
            /* (a wall doesn't turn who looks where the mouse is) */
            if (!port_controls_on(p->unkC1))
#endif
            func_80052E28(obj);
            obj->unkB8 = 0;
        }
        obj->unkB0 &= 0xFFF;
        func_8001846C(obj->unkB0, &obj->unkA0.unk0, &obj->unkA0.unk8);
        speed = 0;
        side = 0;
        obj->unkA0.unk4 = 0;
        move.unk4 = 0;
        switch (obj->unkBB) {
            case 3:
                speed = 0x6666;
                break;
            case 4:
                speed = -0x6666;
                break;
            case 1:
                speed = 0x3333;
                break;
            case 2:
                speed = -0x3333;
                break;
            case 6:
                speed = 0x1000;
                side = 1;
                break;
            case 5:
                speed = -0x1000;
                side = 1;
                break;
            case 8:
                speed = 0x2000;
                side = 1;
                break;
            case 7:
                speed = -0x2000;
                side = 1;
                break;
            case 19:
                if (!(obj->unkB9 & 1)) {
                    rub = 0x2666;
                }
                break;
            case 0:
                if (!(obj->unkB9 & 1)) {
                    still = 1;
                }
                break;
        }
#ifdef TARGET_PC
        if (side != 0) {
            speed = port_controls_side(p->unkC1, speed);
        }
#endif
        diag = 0;
        if (obj->unkBB >= 1 && obj->unkBB <= 4) {
            if (stick) {
                speed = (speed * lean[0]) >> 7;
            }
            if (buttons & 0x200000) {
                diag = 1;
            } else if (buttons & 0x100000) {
                diag = 2;
            }
        }
        func_800537D0(obj, speed, side, &move, diag);
        func_80010974(&p->unkEC.unk7C, &move, &tmp);
        func_80010974(&tmp, &p->unkEC.unk7C, &move);
        if (!(obj->unkB9 & 1)) {
            vx = p->unkEC.unk7C.unk0;
            vy = p->unkEC.unk7C.unk4;
            vz = p->unkEC.unk7C.unk8;
            slope[0] = vx;
            slope[1] = vz;
            d = func_8001A7AC(slope);
            if (d < 0x4000) {
                d = 0;
            } else {
                d -= 0x4000;
                d = MUL_FIXED16(d, MUL_FIXED16(d, d));
                d *= 32;
            }
            func_8001ABE0(d, slope);
            vx = slope[0];
            vz = slope[1];
            vy = vy < 0 ? 0 : (vy > 0x10000 ? 0x10000 : vy);
            if (vy > 0xD999) {
                vy = 0x10000;
            } else {
                vy += 0x2666;
            }
            k = MUL_FIXED16_K(0x9800, vy);
            move.unk0 += MUL_FIXED16(vx, k);
            move.unk4 += MUL_FIXED16(vy, k);
            move.unk8 += MUL_FIXED16(vz, k);
            move.unk4 -= MUL_FIXED16(p->unkEC.unk70.unk4, rub);
        }
        move.unk0 -= MUL_FIXED16(p->unkEC.unk70.unk0, rub);
        move.unk8 -= MUL_FIXED16(p->unkEC.unk70.unk8, rub);
        move.unk4 -= 0x9800;
        pushed = func_80052550(obj, &move);
        p->unkEC.unk70.unk0 += move.unk0;
        p->unkEC.unk70.unk4 += move.unk4;
        p->unkEC.unk70.unk8 += move.unk8;
        if (p->unkEC.unk70.unk4 < -0xC0000) {
            p->unkEC.unk70.unk4 = -0xC0000;
        }
        flat[0] = p->unkEC.unk70.unk0;
        flat[1] = p->unkEC.unk70.unk8;
        if (func_8001A7AC(flat) > 0x92147) {
            func_8001ABE0(0x92147, flat);
            p->unkEC.unk70.unk0 = flat[0];
            p->unkEC.unk70.unk8 = flat[1];
        }
        if (pushed == 0 && still != 0) {
            max = ((p->unkEC.unk70.unk0 >> 31) + p->unkEC.unk70.unk0) ^ (p->unkEC.unk70.unk0 >> 31);
            a = ((p->unkEC.unk70.unk4 >> 31) + p->unkEC.unk70.unk4) ^ (p->unkEC.unk70.unk4 >> 31);
            max = a - (((a - max) >> 31) & (a - max));
            a = ((p->unkEC.unk70.unk8 >> 31) + p->unkEC.unk70.unk8) ^ (p->unkEC.unk70.unk8 >> 31);
            max = a - (((a - max) >> 31) & (a - max));
            if (max < 0x2000) {
                p->unkEC.unk70.unk0 = p->unkEC.unk70.unk4 = p->unkEC.unk70.unk8 = 0;
            }
        }
        old = obj->unk0.unk28.unk4.unk24;
        obj->unk0.unk28.unk4.unk24.unk0 += p->unkEC.unk70.unk0 >> 8;
        obj->unk0.unk28.unk4.unk24.unk4 += p->unkEC.unk70.unk4 >> 8;
        obj->unk0.unk28.unk4.unk24.unk8 += p->unkEC.unk70.unk8 >> 8;
        func_8006943C(&obj->unk0.unk28.unk4.unk24);
        tmp.unk0 = obj->unk0.unk28.unk4.unk24.unk0;
        tmp.unk4 = obj->unk0.unk28.unk4.unk24.unk4 + 0xCCC;
        tmp.unk8 = obj->unk0.unk28.unk4.unk24.unk8;
        h = func_80066F78(&tmp, &p->unkEC.unk7C, &kind, &on) + obj->unkF2;
        func_80053514(obj, on);
        obj->unkAC->unkEC.unk5B = 0;
        obj->unkAC->unkEC.unk5A = 0;
        kind &= ~0xC0;
        if (kind != 0) {
            func_80053188(obj, kind);
        }
        if (obj->unk0.unk28.unk4.unk24.unk4 < h) {
            if (obj->unkB9 & 1) {
                obj->unkB9 = (obj->unkB9 & 0xFE) | 2;
                d = -p->unkEC.unk70.unk4;
                if (p->unkEC.unk70.unk4 < 0) {
                    p->unkEC.unk70.unk4 = 0;
                }
                if (d > 0x50000) {
                    obj->unkBB = 0x12;
                    hurt += func_80052F54(obj, d);
                }
            }
            obj->unk0.unk28.unk4.unk24.unk4 = h;
        } else if (obj->unk0.unk28.unk4.unk24.unk4 - h < 0xCC) {
            obj->unk0.unk28.unk4.unk24.unk4 = h;
        } else {
            if (obj->unkBB == 1 || obj->unkBB == 2) {
                obj->unkBB = 0;
                tmp.unk0 = old.unk0;
                tmp.unk4 = old.unk4 + 0xCCC;
                tmp.unk8 = old.unk8;
                d = func_80066F78(&tmp, NULL, &kind2, &on2);
                if (obj->unk0.unk28.unk4.unk24.unk4 < d || obj->unk0.unk28.unk4.unk24.unk4 - h < 0x333) {
                    obj->unk0.unk28.unk4.unk24 = old;
                    kind2 &= ~0xC0;
                    if (kind2 != 0) {
                        func_80053188(obj, kind2);
                    }
                    p->unkEC.unk70.unk0 = 0;
                    p->unkEC.unk70.unk8 = 0;
                    goto landed;
                }
            }
            obj->unkB9 |= 1;
        }
    landed:
        if (!(obj->unkB9 & 1)) {
            func_8001AD20(&p->unkEC.unk7C, &p->unkEC.unk70, &tmp);
            func_8001AD20(&tmp, &p->unkEC.unk7C, &p->unkEC.unk70);
        }
        func_80052708(obj, func_8005220C(obj));
    }
    obj->unk0.unk78 = p->unkEC.unk70;
    obj->unk0.unk84 = func_8001A314(&obj->unk0.unk78) >> 11;
    if (obj->unk0.unk84 == 0) {
        obj->unk0.unk78 = obj->unkA0;
    }
    return hurt;
}

/* func_800537D0, and what slows it down: its last motion and the ground's
   slope. */
void func_80054590(UnkStruct_80047088 *obj, s32 speed, s32 side, UnkStruct_80044610 *out, s32 diag) {
    s32 slope[2];
    UnkStruct_800518A8 *box;
    s32 x;
    s32 z;
    s32 v;
    s32 t;
    s32 neg;
    s32 y;
    s32 n;

    if (speed != 0) {
        x = obj->unkA0.unk0;
        z = obj->unkA0.unk8;
        v = speed;
        if (side == 0) {
            if (diag != 0) {
                speed *= 181;
                neg = speed; /* speed / 256 */
                if (neg < 0) {
                    neg += 255;
                }
                speed = neg >> 8;
                v = speed;
                neg = speed <= 0;
                side = neg ^ 1;
                if (diag == 1 ? neg : side) {
                    side = x;
                    x -= z;
                    z += side;
                } else {
                    side = x;
                    x += z;
                    z -= side;
                }
            }
        } else {
            side = x;
            x = z;
            z = -side;
        }
        out->unk0 = MUL_FIXED16(v, x);
        out->unk8 = MUL_FIXED16(speed, z);
    } else {
        out->unk0 = 0;
        out->unk8 = 0;
    }
    z = obj->unkAC->unkEC.unk5B;
    if (z != 0) {
        side = z * 5;
        v = out->unk0;
        out->unk0 = v * side / 128;
        speed = out->unk8;
        out->unk8 = speed * side / 128;
    }
    func_80053730(obj, out);
    box = &obj->unkAC->unkEC;
    if ((obj->unkB9 & 1) || obj->unkBB == 11 || obj->unkBB == 12 || obj->unkBB == 14 || obj->unkBB == 16) {
        t = box->unk70.unk0;
        out->unk0 -= MUL_FIXED16_K(t, 0x666);
        t = box->unk70.unk8;
        out->unk8 -= MUL_FIXED16_K(t, 0x666);
    } else {
        v = box->unk7C.unk0;
        y = box->unk7C.unk4;
        speed = box->unk7C.unk8;
        slope[0] = v;
        slope[1] = speed;
        side = func_8001A7AC(slope);
        if (side < 0x4CCC) {
            side = 0;
        } else {
            side -= 0x4CCC;
            side = MUL_FIXED16(side, MUL_FIXED16(side, side));
            side *= 40;
        }
        func_8001ABE0(side, slope);
        v = slope[0];
        speed = slope[1];
        n = obj->unkAC->unkEC.unk5B;
        if (n != 0) {
            n = 4 - n;
            v += v * n / 4;
            speed += speed * n / 4;
        }
        y = y < 0 ? 0 : (y > 0x10000 ? 0x10000 : y);
        if (y > 0xD999) {
            y = 0x10000;
        } else {
            y += 0x2666;
        }
        side = MUL_FIXED16_K(0x9800, y);
        out->unk0 += MUL_FIXED16(v, side);
        out->unk4 += MUL_FIXED16(y, side);
        out->unk8 += MUL_FIXED16(speed, side);
        side = -0x6000;
        if (n != 0) {
            side *= n;
            side /= 32;
        }
        out->unk0 += MUL_FIXED16(box->unk70.unk0, side);
        t = box->unk70.unk4;
        out->unk4 += MUL_FIXED16_K(t, -0x6000);
        out->unk8 += MUL_FIXED16(box->unk70.unk8, side);
    }
    out->unk4 -= 0x9800;
}

/* A frame of its motion as unkAD 0, on its legs: what the buttons and the
   stick ask for, then `steps` steps of it, each with a step of its
   animation.  How much its falls hurt it. */
s32 func_800549F0(UnkStruct_80047088 *obj, s32 dt, s32 steps, u32 buttons) {
    UnkStruct_80044610 move;
    UnkStruct_80044610 tmp;
    UnkStruct_80044610 old;
    UnkStruct_80044610 n;
    s32 lean[2]; /* the stick's, y and x */
    UnkStruct_8002AD58 *on;
    s32 kind;
    UnkStruct_8002AD58 *on2;
    s32 kind2;
    UnkStruct_800471C4 *p;
    s32 hurt;
    s32 mode;
    s32 i;
    s32 h;
    s32 below;
    s32 played;
    s32 want;
    s32 still;
    s32 loop;
    s32 turn;
    s32 speed;
    s32 side;
    s32 diag;
    s32 pushed;
    s32 a;
    s32 step;
    s32 rise;
    s32 rub;
    s32 v;
    s32 anim;
    s32 frame;
    s32 sound;
    s32 limit;
    s32 k;
    u8 stick;

    p = obj->unkAC;
    stick = func_800538C8(p, &buttons, &lean[0], &lean[1]);
    hurt = 0;
    mode = 0;
    if ((buttons & 0xA000000) == 0x8000000 && obj->unkBB != 3 && !(obj->unkBB == 13 || obj->unkBB == 14) && !(obj->unkB9 & 0x40)) {
        tmp.unk0 = obj->unk0.unk28.unk4.unk24.unk0 + (obj->unkA0.unk0 >> 3);
        tmp.unk4 = obj->unk0.unk28.unk4.unk24.unk4 + 0x10000;
        tmp.unk8 = obj->unk0.unk28.unk4.unk24.unk8 + (obj->unkA0.unk8 >> 3);
        h = func_80066F78(&tmp, 0, 0, &on) - obj->unk0.unk28.unk4.unk24.unk4;
        mode = 15;
        if (h >= 0xAE2) {
            mode = 10;
            if (!(p->unkDF & 1) && h >= 0x2334) {
                obj->unkB9 |= 8;
            }
        }
    } else if (buttons & 0x2000000) {
        if (buttons & 0x40000000) {
            mode = 1;
        } else if (buttons & 0x80000000) {
            mode = 2;
        } else if (buttons & 0x8000000) {
            mode = 9;
        } else if (buttons & 0x200000) {
            mode = 6;
        } else if (buttons & 0x100000) {
            mode = 5;
        }
        if (buttons & 0x20000000) {
            mode |= 0x40;
        } else if (buttons & 0x10000000) {
            mode |= 0x20;
        }
    } else {
        if (buttons & 0x40000000) {
            mode = 3;
        } else if (buttons & 0x80000000) {
            mode = 4;
        } else if (buttons & 0x200000) {
            mode = 8;
        } else if (buttons & 0x100000) {
            mode = 7;
        }
        if (buttons & 0x20000000) {
            mode |= 0x40;
        } else if (buttons & 0x10000000) {
            mode |= 0x20;
        }
    }
    for (i = steps; i > 0; i--) {
        want = 0;
        if (!(obj->unkB9 & 1)) {
            if ((obj->unkBB >= 1 && obj->unkBB <= 8) || obj->unkBB == 14) {
                if (mode == 0) {
                    obj->unkBB = 0;
                }
            }
        }
        still = 0;
        if (obj->unkB9 & 0x41) {
            obj->unkB9 &= ~0x20;
        }
        if (obj->unkBB == 0 && (mode & 0x1F) == 0) {
            obj->unkB9 &= ~0x32;
        }
        loop = 1;
        if (!(obj->unkB9 & 0x10)) {
            loop = (obj->unkB9 >> 4) & 2;
        }
        if ((buttons & 0x8000000) && obj->unkBB == 3 && loop == 0) {
            loop = 2;
        } else if (obj->unkC8.unk4->unk3 & 2) {
            if (obj->unkB9 & 2) {
                loop = 1;
                obj->unkB9 &= ~2;
                if ((mode & 0x1F) != 0) {
                    obj->unkBB = mode & 0x1F;
                }
            }
        } else if ((mode & 0x1F) != obj->unkBB && (obj->unkC8.unk11 != 0 || (obj->unkB9 & 2))) {
            loop = 1;
            obj->unkB9 &= ~2;
        } else {
            obj->unkBB = mode & 0x1F;
        }
        obj->unkB9 &= ~2;
        if (!(obj->unkB9 & 1)) {
            turn = mode & 0x40 ? 0x20 : (mode & 0x20 ? -0x20 : 0);
            if (stick) {
                turn = (turn * lean[1]) >> 7;
            }
            if (turn != 0) {
                turn -= (turn * obj->unk0.unk84) >> 9;
                obj->unkB0 += turn;
                want = turn > 0 ? 15 : 14;
            }
        }
        if (obj->unkB8 != 0) {
            if (obj->unkBB != (mode & 0x1F)) {
                if ((obj->unkBB >= 1 && obj->unkBB <= 8) || obj->unkBB == 14) {
                    obj->unkBB = 0;
                }
            }
#ifdef TARGET_PC
            /* (a wall doesn't turn who looks where the mouse is) */
            if (!port_controls_on(p->unkC1))
#endif
            func_80052E28(obj);
            obj->unkB8 = 0;
        }
        obj->unkB0 &= 0xFFF;
        func_8001846C(obj->unkB0, &obj->unkA0.unk0, &obj->unkA0.unk8);
        obj->unkA0.unk4 = 0;
        move.unk4 = 0;
        if (obj->unkC2 != 0) {
            obj->unkC2--;
        }
        speed = 0;
        side = 0;
        if ((obj->unkB9 & 0x80) && obj->unkBB != 9) {
            func_80051AC8(obj, 0);
            obj->unkB9 &= ~0x80;
        }
        if (!(obj->unkB9 & 1)) {
            switch (obj->unkBB) {
                case 9:
                    still = 1;
                    want = 3;
                    if (!(obj->unkB9 & 0x80)) {
                        func_80051AC8(obj, 1);
                    }
                    obj->unkB9 |= 0x80;
                    break;
                case 10:
                    want = 4;
                    break;
                case 11:
                    rise = 0x78000;
                    if (p->unkDF & 1) {
                        rise = 0xA0000;
                    }
                    want = 4;
                    move.unk4 = rise;
                    obj->unkC2 = 10;
                    obj->unkBB = 12;
                    break;
                case 16:
                    rise = 0x58000;
                    if (p->unkDF & 1) {
                        rise = 0x75555;
                    }
                    speed = 0x40000;
                    want = 17;
                    v = want;
                    move.unk4 = rise;
                    obj->unkBB = v;
                    break;
                case 15:
                case 17:
                    want = 17;
                    break;
                case 13:
                    speed = 0x18000;
                    rise = 0x64000;
                    if (p->unkDF & 1) {
                        rise = 0x85555;
                    }
                    want = 8;
                    v = 14;
                    move.unk4 = rise;
                    obj->unkBB = v;
                    break;
                case 18:
                    still = 1;
                    want = 5;
                    break;
                case 3:
                    speed = 0x18000;
                case 14:
                    want = 8;
                    break;
                case 4:
                    speed = -0x18000;
                    want = 9;
                    break;
                case 1:
                    speed = 0xA000;
                    want = 6;
                    break;
                case 2:
                    speed = -0xA000;
                    want = 7;
                    break;
                case 6:
                    want = 2;
                    speed = 0xA000;
                    side = 1;
                    break;
                case 5:
                    want = 1;
                    speed = -0xA000;
                    side = 1;
                    break;
                case 8:
                    want = 11;
                    speed = 0x10000;
                    side = 1;
                    break;
                case 7:
                    want = 10;
                    speed = -0x10000;
                    side = 1;
                    break;
                case 0:
                    still = 1;
                    if (mode == 0) {
                        obj->unkC3++;
                        if (obj->unkC3 == 0) {
                            want = 16;
                        } else if (obj->unkC8.unk11 != 0 && obj->unkBA == 16) {
                            want = obj->unkBA;
                            obj->unkC3 = 0;
                        }
                    } else {
                        obj->unkC3 = 0;
                    }
                    break;
            }
        } else {
            want = obj->unkBA;
            if (obj->unkC2 == 1 && obj->unkBB == 12) {
                if (!(obj->unkB9 & 8)) {
                    speed = 0x1CCCC;
                }
                obj->unkB9 &= ~8;
            }
        }
        diag = 0;
        if (obj->unkBB >= 1 && obj->unkBB <= 4 && !(buttons & 0x8000000)) {
            if (stick) {
                speed = (speed * lean[0]) >> 7;
            }
            if (buttons & 0x200000) {
                diag = 1;
            } else if (buttons & 0x100000) {
                diag = 2;
            }
        }
        func_80054590(obj, speed, side, &move, diag);
        pushed = func_80052550(obj, &move);
        p->unkEC.unk70.unk0 += move.unk0;
        p->unkEC.unk70.unk4 += move.unk4;
        p->unkEC.unk70.unk8 += move.unk8;
        if (p->unkEC.unk70.unk4 < -0xC0000) {
            p->unkEC.unk70.unk4 = -0xC0000;
        }
        if (pushed == 0 && still != 0) {
            speed = ((p->unkEC.unk70.unk0 >> 31) + p->unkEC.unk70.unk0) ^ (p->unkEC.unk70.unk0 >> 31);
            a = ((p->unkEC.unk70.unk4 >> 31) + p->unkEC.unk70.unk4) ^ (p->unkEC.unk70.unk4 >> 31);
            speed = a - (((a - speed) >> 31) & (a - speed));
            a = ((p->unkEC.unk70.unk8 >> 31) + p->unkEC.unk70.unk8) ^ (p->unkEC.unk70.unk8 >> 31);
            speed = a - (((a - speed) >> 31) & (a - speed));
            rub = obj->unkAC->unkEC.unk5B;
            if ((speed <= 0x7FFF && rub == 0) || speed < rub << 9) {
                p->unkEC.unk70.unk0 = p->unkEC.unk70.unk4 = p->unkEC.unk70.unk8 = 0;
            }
        }
        old = obj->unk0.unk28.unk4.unk24;
        obj->unk0.unk28.unk4.unk24.unk0 += p->unkEC.unk70.unk0 >> 8;
        obj->unk0.unk28.unk4.unk24.unk4 += p->unkEC.unk70.unk4 >> 8;
        obj->unk0.unk28.unk4.unk24.unk8 += p->unkEC.unk70.unk8 >> 8;
        func_8006943C(&obj->unk0.unk28.unk4.unk24);
        if (p->unkEC.unk70.unk4 > 0x10) {
            UnkStruct_80044610 from;
            UnkStruct_80044610 to;

            from.unk0 = old.unk0;
            from.unk4 = old.unk4 + 0x24C0;
            from.unk8 = old.unk8;
            to.unk0 = obj->unk0.unk28.unk4.unk24.unk0;
            to.unk4 = obj->unk0.unk28.unk4.unk24.unk4 + 0x24C0;
            to.unk8 = obj->unk0.unk28.unk4.unk24.unk8;
            if (func_800684AC(&from, &to, NULL, 0, 1) & 7) {
                p->unkEC.unk70.unk4 = 0;
                p->unkEC.unk70.unk0 /= 2;
                p->unkEC.unk70.unk8 /= 2;
            }
        }
        tmp.unk0 = obj->unk0.unk28.unk4.unk24.unk0;
        tmp.unk4 = obj->unk0.unk28.unk4.unk24.unk4 + 0xCCC;
        tmp.unk8 = obj->unk0.unk28.unk4.unk24.unk8;
        h = func_80066F78(&tmp, &n, &kind, &on);
        if (obj->unkAC->unkDE != 0) {
            h = obj->unk0.unk28.unk4.unk24.unk4 - 0xC0;
            obj->unkAC->unkEC.unk70.unk4 = 0;
        }
        func_80053514(obj, on);
        obj->unkAC->unkEC.unk5B = 0;
        obj->unkAC->unkEC.unk5A = 0;
        kind &= ~0xC0;
        if (kind != 0) {
            func_80053188(obj, kind);
        }
        func_8001A6F8(&n, &p->unkEC.unk7C);
        /* fake: the loop ends the first cse's path (the calls and tests around it in a
           macro's loop, or a test more, don't) */
        do {
            func_8001A180(&p->unkEC.unk7C);
        } while (0);
        if (obj->unk0.unk28.unk4.unk24.unk4 < h) {
            if (obj->unkB9 & 1) {
                obj->unkB9 = (obj->unkB9 & 0xFE) | 2;
                speed = -p->unkEC.unk70.unk4;
                p->unkEC.unk70.unk4 = 0;
                limit = 0x50000;
                if (obj->unkC8.unk4->unk3 & 0x10) {
                    limit = 0x80000;
                }
                if (speed > limit) {
                    obj->unkBB = 18;
                    hurt += func_80052F54(obj, speed);
                }
            } else if (obj->unkBB == 12 && p->unkEC.unk70.unk4 < -0x40) {
                p->unkEC.unk70.unk4 = 0;
            }
            obj->unk0.unk28.unk4.unk24.unk4 = h;
        } else if (obj->unk0.unk28.unk4.unk24.unk4 - h < 0x333) {
            obj->unk0.unk28.unk4.unk24.unk4 = h;
        } else {
            if ((obj->unkBB == 1 || obj->unkBB == 2 || obj->unkBB == 5) && !(obj->unkB9 & 0x40) && obj->unkAC->unkDE == 0) {
                obj->unkBB = 0;
                want = 0;
                tmp.unk0 = old.unk0;
                tmp.unk4 = old.unk4 + 0xCCC;
                tmp.unk8 = old.unk8;
                below = func_80066F78(&tmp, 0, &kind2, &on2);
                if (obj->unk0.unk28.unk4.unk24.unk4 < below || obj->unk0.unk28.unk4.unk24.unk4 - below < 0x333) {
                    obj->unk0.unk28.unk4.unk24 = old;
                    kind2 &= ~0xC0;
                    if (kind2 != 0) {
                        func_80053188(obj, kind2);
                    }
                    p->unkEC.unk70.unk0 = 0;
                    p->unkEC.unk70.unk8 = 0;
                    goto landed;
                }
            }
            obj->unkB9 |= 1;
        }
    landed:
        if (obj->unkBB == 14) {
            if (!(obj->unkB9 & 2)) {
                obj->unkB9 |= 1;
            }
        }
        func_80052708(obj, func_8005220C(obj));
#ifdef TARGET_PC
        if (obj->unkBB == 0 && !(obj->unkB9 & 1)) {
            want = port_controls_step(p->unkC1, want);
        }
#endif
        if (want != obj->unkBA) {
            func_800448D8(&obj->unkC8, want, 1, 1);
            obj->unkBA = want;
        } else if (obj->unkC8.unk11 == 0 && want != 0) {
            func_800448D8(&obj->unkC8, want, 1, 1);
            obj->unkBA = want;
        }
        if (obj->unkBB == 10 || obj->unkBB == 15 || obj->unkBB == 11 || obj->unkBB == 12 || obj->unkBB == 18
            || obj->unkBB == 9 || obj->unkBB == 17) {
            step = 0xA0;
        } else {
            step = SquareRoot12(func_80019FCC((VECTOR *) &p->unkEC.unk70)) << 2;
            step >>= 8;
            if (obj->unkAC->unkEC.unk5B != 0) {
                step *= 4 - obj->unkAC->unkEC.unk5B;
            }
            if (obj->unkBB == 14) {
                if (step < 0x300) {
                    step = 0x300;
                }
            } else if (obj->unkBB >= 1 && obj->unkBB <= 4) {
                if (step < 0x100) {
                    step = 0x100;
                }
            } else {
                if (step < 30) {
                    step = 30;
                }
            }
        }
        {
            s32 slope[2];

            slope[0] = n.unk0;
            slope[1] = n.unk8;
            v = func_8001A7AC(slope);
            obj->unkB9 &= ~0x40;
            if (v > 0xA000) {
                obj->unkB9 |= 0x40;
            }
        }
        if (loop == 2 && !(obj->unkB9 & 1)) {
            if (!(obj->unkB9 & 0x40)) {
                anim = 0x37;
                frame = obj->unkC8.unkC;
                if (!(frame >= 2 && frame <= 5) && !(frame >= 18 && frame <= 31)) {
                    anim = 0x36;
                }
                func_800448D8(&obj->unkC8, anim, 1, 1);
                obj->unkBB = 13;
                obj->unkB9 &= ~0x30;
            }
            loop = 0;
        }
        played = func_80044B34(&obj->unk0, &obj->unkC8, step, loop);
        if (played & 1) {
            obj->unkB9 &= ~0x10;
        } else if (loop != 0) {
            obj->unkB9 |= 8 << loop;
        }
        for (k = (u32) played >> 1; k != 0;) {
            sound = k & 0x3F;
            k >>= 6;
            func_80047088(sound, obj);
        }
        if (obj->unkC8.unk4->unk3 & 4) {
            if (obj->unkBB == 10) {
                obj->unkBB = 11;
            } else if (obj->unkBB == 15) {
                obj->unkBB = 16;
            }
        }
        if (obj->unkC8.unk11 == 0 && (played & 1)) {
            obj->unkBB = 0;
            func_80047088(0x27, obj);
        }
    }
    obj->unk0.unk78 = p->unkEC.unk70;
    obj->unk0.unk84 = func_8001A314(&obj->unk0.unk78) >> 11;
    if (obj->unk0.unk84 == 0) {
        obj->unk0.unk78 = obj->unkA0;
    }
    func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
    return hurt;
}

/* A frame of its motion: its change from one of its two ways to be (unkAD)
   to the other, and the frame of the one it is in.  How much it was hurt by
   a fall. */
s32 func_80055988(UnkStruct_80047088 *obj, s32 dt, s32 arg2, s32 *flags) {
    UnkStruct_800471C4 *p;
    UnkStruct_80052D7C *mate;
    u32 buttons;
    s32 y;

    *flags = 0;
    p = obj->unkAC;
    mate = obj->unkDC;
    if (p->unkE0.unk0 != 0 || p->unkE0.unk4 != 0 || p->unkE0.unk8 != 0) {
        obj->unk0.unk28.unk4.unk24.unk0 += p->unkE0.unk0;
        obj->unk0.unk28.unk4.unk24.unk4 += p->unkE0.unk4;
        obj->unk0.unk28.unk4.unk24.unk8 += p->unkE0.unk8;
        p->unkE0.unk0 = p->unkE0.unk4 = p->unkE0.unk8 = 0;
    }
    buttons = p->unk30;
    if (p->unk310 != 0) {
        buttons = 0;
    }
    if ((buttons & 0x2800000) == 0x2800000 && p->unkC0 == 0 && D_8009F9A0 == NULL && obj->unkAC->unkDE == 0) {
        if (obj->unkAC->unkEC.unk5A != 0) {
            func_80046C84(0x2A, obj);
        } else {
            p->unk2FD = 1 - p->unkAD;
        }
    }
    if (p->unkAD != p->unk2FD) {
        if (p->unkBC == 0) {
            p->unkC0 = 1;
            func_800448D8(&mate->unkA0, 2, 1, 0);
            func_800448D8(&obj->unkC8, 12, 1, 0);
            p->unkAD = 1;
            p->unkC2 = 0;
        } else {
            p->unkC0 = -1;
            func_800448D8(&mate->unkA0, 2, -1, 0);
            func_800448D8(&obj->unkC8, 12, -1, 0);
        }
        p->unk2FD = p->unkAD;
        *flags |= 1;
    }
    if (p->unkC0 != 0) {
        if (p->unkC0 < 0) {
            p->unkBC -= dt * 160;
            if (p->unkBC < 0) {
                p->unkBC = 0;
                p->unkC0 = 0;
                func_800448D8(&mate->unkA0, 0, 1, 0);
                obj->unkF0 = 0;
                p->unkDC = 0;
                func_800448D8(&obj->unkC8, 0, 1, 0);
                p->unkAD = 0;
                p->unk2FD = 0;
                func_800471C4(0xFF, obj);
            }
        } else if (p->unkC0 > 0) {
            p->unkBC += dt * 160;
            if (p->unkBC > 0x10000) {
                p->unkBC = 0x10000;
                p->unkC0 = 0;
                func_800448D8(&mate->unkA0, 1, 1, 0);
                func_800448D8(&obj->unkC8, 13, 1, 0);
                obj->unkF0 = 0;
                p->unkDC = 0;
            }
        }
        func_800518A8(&obj->unk0.unk28, &p->unkEC, p->unkBC, obj);
        y = p->unkBC << 12 >> 16;
        obj->unk0.unk28.unk4.unk24.unk4 += y - obj->unkF2;
        obj->unkF2 = y;
        if (p->unkC0 != 0) {
            func_80044B34(&obj->unk0, &mate->unkA0, p->unkBC, 0);
            func_80044B34(&obj->unk0, &obj->unkC8, p->unkBC, 0);
            func_8001E930(obj, 1);
        } else {
            func_8001E930(obj, 0);
        }
        func_800175F8(&mate->unk0.unk28, mate->unkA0.unkC);
        func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
        buttons &= 0xC0000;
        p->unk30 &= 0x54C0000;
    }
    if (D_8009F9A0 == NULL) {
        if (p->unk31A > 0 || obj->unkAC->unkDE != 0) {
            buttons &= 0xC0000;
            p->unk30 &= 0xC0000;
        }
    } else {
        if (p->unk30 & 0x80000) {
            func_8004D958(D_8009F9A0);
            p->unk31C.unk4 = 3;
        }
        buttons &= 0xC0000;
        p->unk30 &= 0xC0000;
    }
    if ((buttons & 0x300000) == 0x300000) {
        buttons &= ~0x300000;
    }
#ifdef TARGET_PC
    port_controls_turn(obj);
#endif
    if (p->unkAD == 1) {
        return func_80053A74(obj, dt, arg2, buttons);
    }
    return func_800549F0(obj, dt, arg2, buttons);
}

void func_80055E10(UnkStruct_80047088 *obj, s32 dt) {
    UnkStruct_800471C4 *p;
    u32 buttons;

    p = obj->unkAC;
    if (p->unk310 != 0) {
        return;
    }
    buttons = p->unk30;
#ifdef TARGET_PC
    func_8005780C(port_controls_use(p->unkC1, buttons), &p->unk3C);
#else
    func_8005780C(buttons, &p->unk3C);
#endif
    func_8005780C(p->unk30, &p->unk34);
    func_8005780C(p->unk30, &p->unk4C);
    if (p->unk34.unk4 == 0) {
        func_8006C34C(obj, 0);
#ifdef TARGET_PC
        port_controls_chose(obj);
#endif
    }
    if (PER_FRAME(1)) {
        if (buttons & 0x4000000) {
            func_8006BA50(obj, 0);
        }
        if (buttons & 0x400000) {
            func_8006BA50(obj, 1);
        }
    }
    if (p->unk4C.unk4 == p->unkA5) {
        func_8006BA50(obj, 2);
    }
}

s32 func_80055EE8(UnkStruct_80044610 *from, UnkStruct_80044610 *to) {
    UnkStruct_80044610 a;
    UnkStruct_80044610 b;
    UnkStruct_80044610 c;
    UnkStruct_80044610 mid;
    UnkStruct_80044610 *p;
    s32 r;

    a = *from;
    b = *to;
    p = &a;
    mid.unk0 = (p->unk0 + b.unk0) >> 1;
    mid.unk4 = (p->unk4 + b.unk4) >> 1;
    mid.unk8 = (p->unk8 + b.unk8) >> 1;
    if (p->unk4 < 0x8000 && mid.unk4 > 0x8000) {
        do {
            b = mid;
    mid.unk0 = (p->unk0 + b.unk0) >> 1;
    mid.unk4 = (p->unk4 + b.unk4) >> 1;
    mid.unk8 = (p->unk8 + b.unk8) >> 1;
        } while (mid.unk4 > 0x8000);
    }
#ifdef TARGET_PC
    port_wall_caller = 1;
#endif
    r = func_800684AC(&b, &a, &c, 0, 1);
    if (r & 0x8000) {
        r = func_800684AC(&a, &c, NULL, 0, 1);
        if (r & 0x8000) {
#ifdef TARGET_PC
            port_wall_caller = 0;
#endif
            return 0;
        }
    }
#ifdef TARGET_PC
    port_wall_caller = 0;
#endif
    return r;
}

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

/* The place of a view: arg4 up from half pos's height, and as far back
   along `angle` as `arg3` (its pitch) makes that, from arg5 turned by
   `heading`. */
void func_8005612C(UnkStruct_80044610 *pos, s32 heading, s32 angle, s32 arg3, s32 arg4, UnkStruct_80044610 *arg5,
                   UnkStruct_80044610 *out, s32 arg7, s32 arg8) {
    UnkStruct_80044610 from;
    UnkStruct_80044610 off;
    s32 turn[3]; /* the heading's sine and cosine */
    s32 psin;
    s32 pcos;
    s32 asin;
    s32 acos;
    s32 dist;
    s32 a;
    s32 b;
    s32 x;
    s32 z;
    s32 k;
    s32 t;

    from = *pos;
    func_8001846C(heading, &turn[0], &turn[1]);
    off = *arg5;
    k = 0x100 - arg7 / 2;
    off.unk0 = off.unk0 * k / 256;
    off.unk4 = off.unk4 * k / 256 - ((arg8 * 0x1500) >> 16);
    off.unk8 = off.unk8 * k / 256;
    off.unk4 += pos->unk4;
    arg4 += pos->unk4 / 2;
    if (D_8009F9A0 != NULL) {
        off.unk0 = 0;
        off.unk4 = 0;
        off.unk8 = 0;
    }
    func_8001846C(arg3, &psin, &pcos);
    a = pcos;
    if (a > 0) {
        b = psin;
        if (b > 0) {
            goto pos;
        }
        b = -b;
        goto neg;
    }
    b = psin;
    if (b > 0) {
        a = -a;
    neg:
        dist = -MULU_FIXED16(a, 0x80000000U / (b >> 1));
    } else {
        a = -a;
        b = -b;
    pos:
        dist = MULU_FIXED16(a, 0x80000000U / (b >> 1));
    }
    dist = MUL_FIXED16(arg4 - off.unk4, dist);
    if (dist < 0) {
        dist = -dist;
    }
    z = MUL_FIXED16(turn[1], off.unk8) - MUL_FIXED16(turn[0], off.unk0);
    x = MUL_FIXED16(turn[0], off.unk8) + MUL_FIXED16(turn[1], off.unk0);
    func_8001846C(angle, &asin, &acos);
    t = MUL_FIXED16(dist, asin);
    out->unk0 = x + from.unk0 - t;
    out->unk4 = arg4;
    t = MUL_FIXED16(dist, acos);
    out->unk8 = z + from.unk8 - t;
}

s32 func_800564A8(s32 arg0) {
    s16 angle;
    s32 t;
    s32 v;

    angle = arg0 - 330;
    t = 0x10000 - (angle << 16) / 600;
    t = 0x10000 - MUL_FIXED16(t, t);
    v = MUL_FIXED16_K(0x20000, t) + 0xD800;
    if (v < 0x9000) {
        v = 0x9000;
    }
    return v;
}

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

    heading = ((UnkStruct_80039C58 *) D_8009F9A0)->unkA0.unk4E;
    e = &D_8009AD08[(s8) ((UnkStruct_80039C58 *) D_8009F9A0)->unk11E - 1];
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

/* The highest power of two in x; 1 for 0.  (Inlined: it has no code of its
   own.) */
static inline s32 floor_pow2(s32 x) {
    return x != 0 ? 1 << (31 - Lzc(x)) : 1;
}

/* The player's view: from its unkA4's place, or the first of the others it
   tries that sees the player; its angles, its offset and its unkA8 go
   there little by little. */
void func_800569EC(UnkStruct_80047088 *obj, s32 dt, s32 n) {
    UnkStruct_80044610 out;
    UnkStruct_80044610 off;
    UnkStruct_80044610 pos;
    UnkStruct_80044610 eye;
    UnkStruct_80017994 *view;
    UnkStruct_800471C4 *p;
    UnkStruct_8009AD08 *e;
    s32 i;
    s8 *places;
    s32 mode;
    s32 flags;
    s32 heading;
    s32 index;
    s32 hit;
    s32 turn;
    s32 tilt;
    s32 d;
    s32 step;
    s32 dist;
    s32 angle;
    s32 shake;
    s32 shift;

    func_8005780C(obj->unkAC->unk30, &obj->unkAC->unk44);
    p = obj->unkAC;
    if (p->unk44.unk4 == 0 && p->unk310 == 0) {
        p->unkA4++;
        if (p->unkA4 == 7) {
            p->unkA4 = 0;
        }
        p->unkA6 = p->unkA7 = 1;
        p->unkAA = 0;
        p->unkAE = 900;
    }
    if ((p->unkA4 == 5 || p->unkA4 == 6) && func_80031B40(&obj->unk0.unk28.unk4.unk24, obj->unk0.unk28.unk40) == 0) {
        p->unkA4 = 0;
    }
    mode = p->unkA4;
    heading = obj->unkB0;
    pos = obj->unk0.unk28.unk4.unk24;
    eye = obj->unk0.unk28.unk34;
    pos.unk4 = func_80056530(obj, dt, n);
    if (p->unkA0 != 0) {
        p->unk311 = 0x11;
#ifdef TARGET_PC
    } else if (port_controls_on(p->unkC1)) { /* (it stays behind who turns with the mouse) */
        p->unk311 = 0;
#endif
    } else if (p->unkC0 != 0 && D_8009FA94->unk5C != 1) {
        if (p->unk311 == 0) {
            p->unk311 = func_80056870(obj);
        }
    } else if (p->unk311 != 0) {
        p->unk311 = 0;
    }
    index = 0;
    if (D_8009F9A0 != NULL) {
        heading = ((UnkStruct_80039C58 *) D_8009F9A0)->unkA0.unk4E;
        mode = (s8) ((UnkStruct_80039C58 *) D_8009F9A0)->unk11E - 1;
        pos = D_8009F9A0->unk28.unk4.unk24;
        eye = pos;
    } else {
        index = p->unk311;
    }
    if (D_8009FA84 > 0) {
        mode = func_80056994(p, dt);
    }
    view = D_8009F9E4;
    func_80017B60(p->unkAC);
    if (index > 0) {
        func_8005678C(obj, index, &out, 1);
    } else {
        flags = D_8009AEC4[mode].unk4;
        places = D_8009AEC4[mode].unk0;
        if (flags & 9) {
            p->unkA8 += dt;
            if (flags & 1) {
                if (p->unkA8 > 0x100) {
                    p->unkA8 = 0x100;
                }
            } else if (p->unkA8 > 300) {
                p->unkA8 = 300;
            }
        } else {
            p->unkA8 -= dt;
            if (p->unkA8 < 0) {
                p->unkA8 = 0;
            }
        }
        if (p->unkAE > 0) {
            p->unkAE -= dt;
        }
        if (flags & 2) {
            heading = -0x400;
        }
#ifdef TARGET_PC
        port_controls_view(p->unkC1, D_8009AD08[places[1]].unk2, flags & 2);
#endif
        if (flags & 4) {
            i = places[p->unkA6];
            e = &D_8009AD08[i];
#ifdef TARGET_PC
            e = port_controls_place(p->unkC1, e);
#endif
            func_8005612C(&pos, heading, heading + e->unk0, e->unk2, e->unk4, &e->unk8, &out, p->unkA8, p->unkBC);
            hit = func_80055EE8(&eye, &out);
            if (hit != 0 || p->unkA6 != 1) {
                p->unkAA += dt;
                if (p->unkAA > 120) {
                    p->unkAA = 0;
                    if (p->unkA6 != 1) {
                        i = places[1];
                        e = &D_8009AD08[i];
#ifdef TARGET_PC
                        e = port_controls_place(p->unkC1, e);
#endif
                        func_8005612C(&pos, heading, heading + e->unk0, e->unk2, e->unk4, &e->unk8, &out, p->unkA8,
                                      p->unkBC);
                        if (func_80055EE8(&eye, &out) == 0) {
                            hit = 0;
                            p->unkA6 = 1;
                            p->unkA7 = 1;
                        }
                    }
                    if (hit != 0) {
                        p->unkA7++;
                        if (places[p->unkA7] < 0) {
                            p->unkA7 = 2;
                        }
                        i = places[p->unkA7];
                        e = &D_8009AD08[i];
#ifdef TARGET_PC
                        e = port_controls_place(p->unkC1, e);
#endif
                        func_8005612C(&pos, heading, heading + e->unk0, e->unk2, e->unk4, &e->unk8, &out, p->unkA8,
                                      p->unkBC);
                        if (func_80055EE8(&eye, &out) == 0) {
                            p->unkA6 = p->unkA7;
                        } else {
                            p->unkAA = 120;
                        }
                    }
                }
            } else {
                p->unkAA = 0;
            }
        }
        i = places[p->unkA6];
        e = &D_8009AD08[i];
#ifdef TARGET_PC
        e = port_controls_place(p->unkC1, e);
#endif
        turn = func_8005605C(D_8009F9E4->unk20, heading + e->unk0, n);
        tilt = func_8005605C(D_8009F9E4->unk1C, e->unk2, n);
        step = (dt * 0x200) >> 8;
        if (D_8009F9E4->unk1C < tilt) {
            d = tilt - D_8009F9E4->unk1C;
            if (step < d) {
                tilt = D_8009F9E4->unk1C + step;
            }
        } else {
            d = D_8009F9E4->unk1C - tilt;
            if (step < d) {
                tilt = D_8009F9E4->unk1C - step;
            }
        }
        turn &= 0xFFF;
        if (turn >= 0x800) {
            turn -= 0x1000;
        }
        angle = (D_8009F9E4->unk20 &= 0xFFF);
        if (angle >= 0x800) {
            angle -= 0x1000;
        }
        D_8009F9E4->unk20 = angle;
        d = angle - turn;
        if ((((d >> 31) + d) ^ (d >> 31)) >= 0x800) {
            if (d > 0) {
                turn += 0x1000;
            } else {
                turn -= 0x1000;
            }
        }
        step = (dt * 0x400) >> 8;
        if (D_8009F9E4->unk20 < turn) {
            d = turn - D_8009F9E4->unk20;
            if (step < d) {
                turn = D_8009F9E4->unk20 + step;
            }
        } else {
            d = D_8009F9E4->unk20 - turn;
            if (step < d) {
                turn = D_8009F9E4->unk20 - step;
            }
        }
        dist = func_800564A8(tilt);
        off.unk0 = e->unk8.unk0 - p->unkB0.unk0;
        off.unk4 = e->unk8.unk4 - p->unkB0.unk4;
        off.unk8 = e->unk8.unk8 - p->unkB0.unk8;
        d = func_8001A314(&off);
        step = (dt * 0x500) >> 4;
        if (d < step) {
            p->unkB0 = e->unk8;
        } else {
            func_8001AB78(step, &off);
            p->unkB0.unk0 += off.unk0;
            p->unkB0.unk4 += off.unk4;
            p->unkB0.unk8 += off.unk8;
        }
        func_8005612C(&pos, heading, turn, tilt, dist, &p->unkB0, &out, p->unkA8, p->unkBC);
        func_80017860(turn, tilt, 0);
        func_8001AC28(&out, &D_8009F9E4->unk58.unk0.unk0[2], p->unkA8 << 7, &out);
        if (p->unkD0 != 0) {
            shake = p->unkD0;
            if (shake > 0xFF) {
                shake = 0xFF;
            }
            shake = floor_pow2(shake);
            shift = (func_80019668() & (shake - 1)) - shake / 2;
            func_8001AC28(&out, &D_8009F9E4->unk58.unk0.unk0[1], shift * 8, &out);
            shift = (func_80019668() & (shake - 1)) - shake / 2;
            func_8001AC28(&out, &D_8009F9E4->unk58.unk0.unk0[0], shift * 8, &out);
            if (p->unkD0 > 0) {
                if (dt < p->unkD0) {
                    p->unkD0 -= dt;
                } else {
                    p->unkD0 = 0;
                }
            }
        }
        if (p->unkA2 > 0) {
            p->unkA2 -= dt * 2;
            if (D_8009FA00 == 4) {
                func_8001EA20(obj, p->unkA2 + 90);
            }
        } else {
            func_8001EA20(obj, 0);
        }
        func_800177AC(&out);
    }
#if VERSION_EU || VERSION_DE
    /* PAL's taller picture: up and down by 15/16, its inverse by 16/15 */
    D_8009F9E4->unk28.unk0.unk0[0].unk4 = D_8009F9E4->unk28.unk0.unk0[0].unk4 * 16 / 15;
    D_8009F9E4->unk28.unk0.unk0[1].unk4 = D_8009F9E4->unk28.unk0.unk0[1].unk4 * 16 / 15;
    D_8009F9E4->unk28.unk0.unk0[2].unk4 = D_8009F9E4->unk28.unk0.unk0[2].unk4 * 16 / 15;
    D_8009F9E4->unk28.unk24.unk4 = D_8009F9E4->unk28.unk24.unk4 * 16 / 15;
    D_8009F9E4->unk58.unk0.unk0[1].unk0 *= 15;
    D_8009F9E4->unk58.unk0.unk0[1].unk0 /= 16;
    D_8009F9E4->unk58.unk0.unk0[1].unk4 *= 15;
    D_8009F9E4->unk58.unk0.unk0[1].unk4 /= 16;
    D_8009F9E4->unk58.unk0.unk0[1].unk8 *= 15;
    D_8009F9E4->unk58.unk0.unk0[1].unk8 /= 16;
#endif
    D_8009F9E4 = view;
}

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

/* Sets it up from what it is made from, and its view. */
void func_800573A4(UnkStruct_800573A4 *def, UnkStruct_80047088 *obj) {
    UnkStruct_80044610 out;
    UnkStruct_80044610 *pos;
    UnkStruct_800471C4 *p;
    UnkStruct_8009AD08 *e;
    s32 i;

    e = D_8009AD08;
    if (e->unk4 < 0) {
        for (i = 0; i < 9; i++, e++) {
            e->unk4 = func_800564A8(e->unk2);
        }
    }
    p = obj->unkAC;
    obj->unkB0 = def->unk24;
    if (obj->unkB0 < 0) {
        obj->unkB0 = -obj->unkB0;
        p->unkAD = p->unk2FD = 1;
    } else {
        p->unkAD = p->unk2FD = 0;
    }
    obj->unkB2 = 0;
    obj->unkB4 = 0;
    switch (p->unkC1) {
        case 0:
            p->unk90[0] = D_8009FA94->unk28[0];
            p->unk90[1] = D_8009FA94->unk28[1];
            p->unk90[2] = D_8009FA94->unk28[2];
            break;
        case 1:
            p->unk90[0] = D_8009FA94->unk28[3];
            p->unk90[1] = D_8009FA94->unk28[4];
            p->unk90[2] = D_8009FA94->unk28[5];
            break;
    }
    p->unk44.unk0 = 0x40000;
    p->unkA0 = 0;
    p->unkC0 = 0;
    p->unkBC = 0;
    p->unk44.unk4 = 2;
    p->unkA4 = 0;
    p->unkA8 = 0;
    p->unk31A = 0;
    p->unk6C = NULL;
    p->unkAE = 900;
    obj->unk0.unk28.unk4.unk24 = def->unk0.unk8;
    pos = &obj->unk0.unk28.unk4.unk24;
    obj->unk0.unk28.unk4.unk24.unk4 = func_80066F78(pos, 0, 0, 0);
    p->unk34.unk0 = 0x800000;
    p->unk4C.unk0 = 0x1000000;
    p->unkA5 = 3;
    p->unk31C.unk0 = 0x80000;
    p->unk34.unk4 = 2;
    p->unk4C.unk4 = 2;
    p->unk30 = 0;
    p->unk31C.unk4 = 2;
    p->unk310 = 0;
    p->unk3C.unk0 = 0x2000000;
    p->unk3C.unk4 = 2;
    func_8005A070(p);
    obj->unkBE = 0;
    obj->unkC0 = 0;
    p->unkAC = func_80017994();
    func_80017B60(p->unkAC);
    p->unkA6 = 1;
    p->unkA7 = 1;
    p->unkAA = 0;
    e = &D_8009AD08[D_8009AEC4[0].unk0[1]];
    func_8005612C(pos, obj->unkB0, obj->unkB0 + e->unk0, e->unk2, e->unk4, &e->unk8, &out, p->unkA8, p->unkBC);
    func_80017860(obj->unkB0 + e->unk0, e->unk2, 0);
    func_800177AC(&out);
    p->unkB0 = e->unk8;
    p->unkD4 = obj->unk0.unk28.unk4.unk24.unk4;
    p->unkD8 = 0;
    p->unk2FC = -1;
    p->unk312 = -1;
}

void func_800576A8(u32 *buttons, s32 port) {
    s32 held;
    u32 out;

#ifdef TARGET_PC
    if (port_controls_buttons(buttons, port)) {
        return;
    }
#endif
    held = D_8009F7C0[port];
    out = 0;
    if (held & 0x80000) {
        out = 0x80000;
    }
    if (held & 0x40000) {
        out |= 0x40000;
    }
    if (held & 0x40000000) {
        out |= 0x40000000;
    }
    if (held & 0x80000000) {
        out |= 0x80000000;
    }
    if (held & 0x10000000) {
        out |= 0x10000000;
    }
    if (held & 0x20000000) {
        out |= 0x20000000;
    }
    if (held & 0x8000000) {
        out |= 0x4000000;
    }
    if (held & 0x4000000) {
        out |= 0x400000;
    }
    if (held & 0x2000000) {
        out |= 0x1000000;
    }
    if (held & 0x1000000) {
        out |= 0x8000000;
    }
    if (held & 0x400000) {
        out |= 0x2000000;
    }
    if (held & 0x800000) {
        out |= 0x800000;
    }
    if (held & 0x100000) {
        out |= 0x100000;
    }
    if (held & 0x200000) {
        out |= 0x200000;
    }
    if (D_8009FA0C == 1) {
        held = D_8009F7C0[1];
        if (held & 0x8000000) {
            out |= 0x4000000;
        }
        if (held & 0x4000000) {
            out |= 0x400000;
        }
        if (held & 0x2000000) {
            out |= 0x1000000;
        }
    }
    *buttons = out;
}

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
#ifdef TARGET_PC
    port_controls_frame(0);
#endif
}

s32 func_800578B4(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 5:
            return func_8005908C(msg, (UnkStruct_80047088 *) actor, arg2, arg3);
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

/* Sets a player up. */
void func_800579D4(UnkStruct_80047088 *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_800471C4 *p;
    UnkStruct_80060F34 *list;
    s32 health;
    s32 kind;
    s32 index;
    s32 i;

    p = obj->unkAC = ALLOC(UnkStruct_800471C4, 2);
#ifdef TARGET_PC
    obj->unkB7 = port_unset("halves", 0); /* (never set: 48F14's func_800588D4) */
#endif
    for (i = 0; i < 16; i++) {
        p->unk0[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        p->unk20[i] = 0;
    }
    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkC8, 1, 0);
    obj->unk0.unk28.unk4A &= ~0x10;
    obj->unk0.unk28.unk4A |= 0x20;
    D_8009FA0C++;
    index = ((UnkStruct_800573A4 *) def->unk8)->unk27;
    if (index == -1 || D_8009FA58[index] != NULL) {
        for (index = 0; D_8009FA58[index] != NULL; index++) {
        }
    }
    D_8009FA58[index] = obj;
    p->unkC1 = index;
    p->unkDF = 0;
    func_800573A4((UnkStruct_800573A4 *) def->unk8, obj);
    obj->unkC4 = NULL;
    list = def->unk4;
    if (list->unk4[2].unk4.unk1 != NULL) {
        obj->unkE0 = (UnkStruct_8003CDAC *) list->unk4[2].unk4.unk1->unk0;
    } else {
        obj->unkE0 = NULL;
    }
    if (list->unk4[3].unk4.unk1 != NULL) {
        obj->unkE4 = (UnkStruct_8003CDAC *) list->unk4[3].unk4.unk1->unk0;
    } else {
        obj->unkE4 = NULL;
    }
    if (list->unk4[4].unk4.unk1 != NULL) {
        obj->unkE8 = (UnkStruct_8003CDAC *) list->unk4[4].unk4.unk1->unk0;
    } else {
        obj->unkE8 = NULL;
    }
    if (list->unk4[5].unk4.unk1 != NULL) {
        obj->unkEC = list->unk4[5].unk4.unk1->unk0;
    } else {
        obj->unkEC = NULL;
    }
    p->unk174[0] = p->unk174[1] = 0;
    func_80013BD8(&p->unk178[0], obj->unkE4, 0);
    func_80013BD8(&p->unk178[1], obj->unkE4, 0);
    func_80013BD8(&p->unk210, obj->unkE8, 0);
    obj->unk0.unk24 = (obj->unk0.unk24 & 0xFEFFFFAE) | 0x40800300;
    obj->unkDC = func_80057914(obj);
    obj->unkDC->unk0.unk24 |= 0x10;
    obj->unk0.unk24 |= 8;
    obj->unkDC->unk0.unk24 |= 8;
    obj->unkB6 = 0;
    obj->unk0.unk8C = 0;
    kind = ((UnkStruct_800573A4 *) def->unk8)->unk26;
    kind = kind != 0 ? (kind != 1 ? kind - 2 : -2) : -1;
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, kind) + 0x200;
    p->unkC4 = obj->unk0.unk28.unk4.unk24;
    p->unkD2 = ((UnkStruct_800573A4 *) def->unk8)->unk24;
    p->unk313 = 0;
    p->unk311 = 0;
    p->unk300 = 0;
    p->unk2FE = 0;
    health = obj->unk0.unk1E;
    if (D_8009FA94->unkC == 2 && D_8009FA94->unk5C == 0) {
        health += health / 2;
    }
    switch (*(obj->unkAC->unkC1 != 0 ? &D_8009FA94->unk98 : &D_8009FA94->unk8)) {
        case 2:
            health *= 150;
            break;
        case 1:
            health *= 125;
            break;
        case 0:
            health *= 100;
            break;
        case 3:
            health = 32767 * 100;
            D_8009FA8C[obj->unkAC->unkC1] = 1;
            break;
    }
    health /= 100;
    if (health > 0x7FFF) {
        health = 0x7FFF;
    }
    obj->unk0.unk1C = health;
    obj->unk0.unk1E = health;
    func_8005A0C4(p->unk54, obj->unk0.unk1C, obj->unk0.unk1E);
    func_80051AF8(obj);
}

/* A frame of the player's companion: it turns to what the player aims at
   (unk6C), and what is on it goes with it. */
void func_80057E40(UnkStruct_80052D7C *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_80047088 *player;
    UnkStruct_800471C4 *p;
    UnkStruct_8002AD58 *target;
    UnkStruct_80044610 *pos;
    s32 pitch;
    s32 yaw;
    s32 v;
    s32 angle;
    s32 left;
    s32 scale;
    s32 a;
    s32 b;
    s32 t;
    s32 i;

    player = obj->unkB4;
    obj->unk0.unk84 = player->unk0.unk84;
    func_80017668(&player->unk0.unk28, 0, &obj->unk0.unk28.unk4.unk24);
    p = player->unkAC;
    target = p->unk6C;
    pitch = 0;
    if (target != NULL) {
        if (p->unk68 != target->unk8) {
            p->unk6C = NULL;
            target = NULL;
        }
    }
    if (target != NULL) {
        d.unk0 = target->unk28.unk34.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
        d.unk4 = target->unk28.unk34.unk4 - obj->unk0.unk28.unk4.unk24.unk4;
        d.unk8 = target->unk28.unk34.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
        a = d.unk0;
        if (a < 0) {
            a = -a;
        }
        b = d.unk8;
        if (b < 0) {
            b = -b;
        }
        if (a < b) {
            a ^= b;
            b ^= a;
            a ^= b;
        }
        if ((a >> 1) < b) {
            t = a + b;
            t = (t << 6) + (t << 3) + (t << 1) + a + (b << 5);
            b = a - b;
            a = t >> 7;
        }
        pitch = -(ratan2(d.unk4, a + (b >> 2) - (b >> 6)) << 12) >> 12;
        angle = -400;
        if (pitch >= -400) {
            angle = 400;
            if (pitch <= 400) {
                angle = pitch;
            }
        }
        pitch = angle;
    }
    v = pitch - player->unkC0;
    if (v < 0) {
        if (v < 1 - PER_FRAME(24)) {
            player->unkC0 -= PER_FRAME(24);
        } else {
            player->unkC0 = pitch;
        }
    } else {
        if (v < PER_FRAME(24)) {
            player->unkC0 = pitch;
        } else {
            player->unkC0 += PER_FRAME(24);
        }
    }
    angle = 0;
    if (target != NULL) {
        angle = (ratan2(d.unk0, d.unk8) << 12 >> 12) - player->unkB0;
        angle &= 0xFFF;
        if (angle > 0x800) {
            angle -= 0x1000;
        }
        yaw = -128;
        if (angle >= -128) {
            yaw = 128;
            if (angle <= 128) {
                yaw = angle;
            }
        }
        angle = yaw;
    }
    v = angle - player->unkBE;
    if (v < 0) {
        if (v < 1 - PER_FRAME(24)) {
            player->unkBE -= PER_FRAME(24);
        } else {
            player->unkBE = angle;
        }
    } else {
        if (v < PER_FRAME(24)) {
            player->unkBE = angle;
        } else {
            player->unkBE += PER_FRAME(24);
        }
    }
    func_800188D0(player->unkB0 + player->unkBE, player->unkC0, player->unkF0, &obj->unk0.unk28.unk4.unk0);
    obj->unk0.unk78 = player->unk0.unk78;
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    func_80052D7C(obj, dt);
    for (i = 0; i < 2; i++) {
        left = p->unk174[i];
        if (left > 0) {
            left -= dt;
            if (left > 0) {
                scale = left >= 89 ? (left - 132) << 4 : -left << 3;
                pos = &p->unk178[i].unk4.unk24;
                func_8001AC28(pos, &p->unk178[i].unk4.unk0.unk0[2], scale, pos);
            } else {
                left = 0;
            }
            p->unk174[i] = left;
        }
    }
    COPY_ROTATION_FIELDS(p->unk210.unk4.unk0, obj->unk0.unk28.unk4.unk0);
    func_80017668(&obj->unk0.unk28, 2, &p->unk210.unk4.unk24);
}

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
s32 func_800584BC(s32 msg, UnkStruct_80047088 *obj, uintptr_t arg2, s32 arg3, s32 arg4) {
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
