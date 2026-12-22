#include "common.h"
#include "game/fixed.h"
#include "game/object.h"
#include "game/player.h"
#include "5F2F0.h"
#include "2B10C.h"
#include "4214.h"
#include "550BC.h"
#include "5CCC4.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"
#include "psyq/libgpu.h"

#if VERSION_US
#define SCREEN_H 240
#else
#define SCREEN_H 256
#endif

/* 5F2F0's .sdata (8 bytes; libsn's follows). */
u32 D_8009F388 = 0; /* the colour of the beams' near ends (<< 8) */
UnkStruct_8007377C *D_8009F38C = NULL; /* the arcs */

/* .bss */
static UnkStruct_8003BE2C D_800A3538;

/* Commons */
union UnkStruct_800A6418 D_800A6418;
s16 D_800A7840[42];
s16 D_800A7898[42];
u8 D_800AB388[42];

void func_8006EAF0(UnkStruct_8003C590 *record) {
    UnkStruct_8003C590 *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = ALLOC(UnkStruct_8003C590, 2);
    if (copy == NULL) {
        return;
    }
    *copy = *record;
    func_8003C404(&copy->unk0);
}

#ifdef NON_MATCHING
/* 7 differing words (us 7, eu 7, de 7): three registers rotated.  The original has the size
   in $v0, the 5 in $v1 and the 20 in $a2, so the 20 was allocated last and was live at the
   same time as the call's $a0 and $a1. */
UnkStruct_8006EB80 *func_8006EB80(UnkStruct_8003C590 *record) {
    s16 size;
    UnkStruct_8006EB80 *obj;
    s32 n;
    u16 flags;

    obj = ALLOC(UnkStruct_8006EB80, 1);
    if (obj == NULL) {
        return NULL;
    }
    if (record->unk40 & 7) {
        record->unk40 = record->unk40 / 8 * 8;
    }
    if (record->unk40 < 8) {
        record->unk40 = 8;
    }
    obj->unk6A = record->unk36;
    obj->unk68 = record->unk34;
    size = record->unk40;
    obj->unk72 = 0;
    obj->unk76 = 0x14;
    obj->unk74 = 5;
    obj->unk6C = 0;
    obj->unk64 = size;
    obj->unk70 = record->unk3A;
    obj->unk6E = record->unk38;
    obj->unk98 = record->unk52;
    obj->unk88.unk1[1] = record->unk42;
    obj->unk88.unk1[2] = record->unk43;
    obj->unk88.unk1[3] = record->unk44;
    obj->unk8C.unk1[1] = record->unk45;
    obj->unk8C.unk1[2] = record->unk46;
    obj->unk8C.unk1[3] = record->unk47;
    obj->unk86 = record->unk48;
    obj->unk8C.unk1[0] = record->unk4A;
    obj->unk72 = 0;
    obj->unk78 = 0;
    obj->unk7A = 0xE2;
    obj->unk7E = 0xE2;
    obj->unk80 = 0x20;
    obj->unk7C = 0;
    obj->unk82 = 0x19;
    obj->unk84 = 5;
    func_8003C14C(&obj->unk0, &record->unk0);
    obj->unk0.unk24 = func_8006E814;
    n = obj->unk64;
    flags = obj->unk98;
    obj->unk90 = record->unk3C;
    obj->unk92 = record->unk3E;
    obj->unk94 = record->unk4E;
    obj->unk96 = record->unk50;
    obj->unk0.unk12 = record->unk4C;
    if (flags & 4) {
        n *= 2;
    }
    if (flags & 0x10) {
        n *= 2;
    }
    if (flags & 1) {
        obj->unk0.unk8 = 0;
        obj->unk0.unkA = n;
    } else {
        obj->unk0.unk8 = n;
        obj->unk0.unkA = 0;
    }
    return obj;
}
#else
INCLUDE_ASM("asm/nonmatchings/5F2F0", func_8006EB80);
#endif

void func_8006ED78(UnkStruct_80019C38 *arg0) {
    /* the chunk's data starts 4 bytes into the record */
    func_8006EAF0((UnkStruct_8003C590 *) (func_80019C38(arg0->unk0, arg0->unk20, 0x74414354, arg0->unk1C) - 4));
    func_800181D4(arg0);
}

void func_8006EDC4(void) {
    func_8003BE2C(&D_800A3538, SIZES_OF(UnkStruct_8006EEF8), 10);
}

void func_8006EDF0(void) {
    func_8003BDEC(&D_800A3538);
}

u8 func_8006EE14(UnkStruct_8006EEF8 *beam, s32 dt) {
    s32 t;

    if (!(beam->unk3E & 0x8000)) {
        beam->unk3A += dt;
    } else {
        beam->unk3E &= 0x7FFF;
    }
    if (beam->unk3A < beam->unk3C) {
        t = beam->unk3A;
        beam->unk10[0].unk0 = beam->unk4.unk0 + ((beam->unk28.unk0 * t) >> 4);
        beam->unk10[1].unk0 = beam->unk10[0].unk0 + beam->unk34 * 16;
        beam->unk10[0].unk4 = beam->unk4.unk4 + ((beam->unk28.unk4 * t) >> 4);
        beam->unk10[1].unk4 = beam->unk10[0].unk4 + beam->unk36 * 16;
        beam->unk10[0].unk8 = beam->unk4.unk8 + ((beam->unk28.unk8 * t) >> 4);
        beam->unk10[1].unk8 = beam->unk10[0].unk8 + beam->unk38 * 16;
        return 1;
    }
    return 0;
}

void func_8006EEF8(UnkStruct_8006EEF8 *beam, s32 length, s16 width, s32 speed, u32 colour, UnkStruct_80044610 *from,
                   UnkStruct_80044610 *to) {
    UnkStruct_80044610 d;
    SVECTOR v;
    s32 n;

    d.unk0 = to->unk0 - from->unk0;
    d.unk4 = to->unk4 - from->unk4;
    d.unk8 = to->unk8 - from->unk8;
    n = func_8001A314(&d);
    v.vx = d.unk0 >> 4;
    v.vy = d.unk4 >> 4;
    v.vz = d.unk8 >> 4;
    beam->unk34 = (v.vx * length) >> 12;
    beam->unk36 = (v.vy * length) >> 12;
    beam->unk38 = (v.vz * length) >> 12;
    n = (n >> 4) - length;
    if (n < 0) {
        beam->unk3C = 0;
    } else {
        beam->unk3C = (n * 300) / (speed >> 4);
    }
    beam->unk4 = *from;
    speed /= 300;
    beam->unk28.unk0 = (v.vx * speed) >> 8;
    beam->unk28.unk4 = (v.vy * speed) >> 8;
    beam->unk28.unk8 = (v.vz * speed) >> 8;
    beam->unk3A = 0;
    beam->unk3E = 0x8000;
    beam->unk40 = colour;
    beam->unk44 = width;
}

u8 func_8006F0E8(s32 length, s16 width, s32 speed, u32 colour, UnkStruct_80044610 *from, UnkStruct_80044610 *to) {
    UnkStruct_8006EEF8 *beam;

    beam = (UnkStruct_8006EEF8 *) func_8003BEF0(&D_800A3538);
    if (beam != NULL) {
        func_8006EEF8(beam, length, width, speed, colour, from, to);
    }
    return 1;
}

void func_8006F170(s32 dt) {
    UnkStruct_8006EEF8 *beam;
    UnkStruct_8006EEF8 *next;
    UnkStruct_8006EEF8 *prev;

    beam = (UnkStruct_8006EEF8 *) D_800A3538.unk4;
    prev = NULL;
    while (beam != NULL) {
        next = (UnkStruct_8006EEF8 *) beam->unk0.unk0;
        if (func_8006EE14(beam, dt) != 1) {
            func_8003BF1C(&D_800A3538, &prev->unk0, &beam->unk0);
        } else {
            prev = beam;
        }
        beam = next;
    }
}

/* A quadrilateral from a and b to a and b moved by (dx, dy), its colours
   c0 at a moved and c3 at b, black at the other two. */
void func_8006F21C(SVECTOR a, SVECTOR b, s32 dx, s32 dy, u32 c0, u32 c3, s16 z) {
    UnkStruct_8009F9F0 *p;

    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
    setlen(&p->g4w, 8);
    p->g4w.unk4 = c0;
    p->g4w.unk1C = c3;
    p->g4w.unk14 = 0;
    p->g4w.unkC = 0;
    p->g4w.unk18 = a.vx;
    p->g4w.unk1A = a.vy;
    p->g4w.unk8 = a.vx + dx;
    p->g4w.unkA = a.vy + dy;
    p->g4w.unk10 = b.vx + dx;
    p->g4w.unk12 = b.vy + dy;
    p->g4w.unk20 = b.vx;
    p->g4w.unk22 = b.vy;
    setaddr(&p->g4w, z);
}

void func_8006F310(UnkStruct_8006EEF8 *beam, UnkStruct_80044610 *pos) {
    UnkStruct_80044610 d;
    SVECTOR s[3];
    SVECTOR v;
    SVECTOR *q;
    s32 i;
    s32 k;
    s32 w;
    s16 z;
    s32 dx;
    s32 dy;
    s32 a;
    s32 b;
    s32 t;
    s32 len;
    u32 c0;
    u32 c3;
    u16 far;
    UnkStruct_8009F9F0 *p;

    d.unk0 = beam->unk10[0].unk0 - pos->unk0;
    d.unk4 = beam->unk10[0].unk4 - pos->unk4;
    d.unk8 = beam->unk10[0].unk8 - pos->unk8;
    if (func_8001A100(&d) > 0x1FFFF) {
        d.unk0 = beam->unk10[1].unk0 - pos->unk0;
        d.unk4 = beam->unk10[1].unk4 - pos->unk4;
        d.unk8 = beam->unk10[1].unk8 - pos->unk8;
        if (func_8001A100(&d) > 0x1FFFF) {
            return;
        }
    }
    for (k = 0, i = 0; i < 2; k += 2, i++) {
        q = &s[k];
        d.unk0 = beam->unk10[i].unk0 - D_8009F9E4->unk58.unk24.unk0;
        d.unk4 = beam->unk10[i].unk4 - D_8009F9E4->unk58.unk24.unk4;
        d.unk8 = beam->unk10[i].unk8 - D_8009F9E4->unk58.unk24.unk8;
        func_80010820(&D_8009F9E4->unk28.unk0);
        v.vx = d.unk0 >> 4;
        v.vy = d.unk4 >> 4;
        v.vz = d.unk8 >> 4;
        port_object_once(beam);
        func_80010704(&v, q);
        if (q->vz < 0x40) {
            return;
        }
        if (q->vx < -port_wide) {
            return;
        }
        if (q->vx >= 0x141 + port_wide) {
            return;
        }
        if (q->vy < 0) {
            return;
        }
        if (q->vy >= 0xF1) {
            return;
        }
    }
    s[1].vx = s[0].vx + ((s[2].vx - s[0].vx) >> 1);
    s[1].vy = s[0].vy + ((s[2].vy - s[0].vy) >> 1);
    w = beam->unk44 >> 1;
    w = (w << 9) / s[0].vz;
    far = s[2].vz;
    if (w < 3) {
        w = 3;
    }
    z = ((s[0].vz + (s16) far) >> 1) - 0xC8;
    dx = s[2].vy - s[0].vy;
    dy = s[0].vx - s[2].vx;
    a = dx < 0 ? -dx : dx;
    b = dy < 0 ? -dy : dy;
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
    len = a + (b >> 2) - (b >> 6);
    if (len > 0) {
        w = (w << 10) / len;
        dx = (dx * w) >> 10;
        dy = (dy * w) >> 10;
    } else {
        dy = 0;
        dx = 0;
    }
    c3 = beam->unk40;
    c0 = D_8009F388;
    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE10006A0;
    setaddr(&p->tpage, z);
    c0 = (c0 >> 8) | 0x3A000000;
    c3 >>= 8;
    func_8006F21C(s[0], s[1], dx, dy, c0, c3, z);
    func_8006F21C(s[0], s[1], -dx, -dy, c0, c3, z);
    func_8006F21C(s[2], s[1], dx, dy, c0, c3, z);
    func_8006F21C(s[2], s[1], -dx, -dy, c0, c3, z);
}

void func_8006F844(UnkStruct_80044610 *pos) {
    UnkStruct_8006EEF8 *beam;

    for (beam = (UnkStruct_8006EEF8 *) D_800A3538.unk4; beam != NULL; beam = (UnkStruct_8006EEF8 *) beam->unk0.unk0) {
        func_8006F310(beam, pos);
    }
}

void func_8006F898(UnkStruct_8007043C *obj) {
    u8 t;

    if (obj->unk68 < 0x10) {
        obj->unk80[0] = 0;
        obj->unk80[1] = 0;
        obj->unk80[2] = 0;
    } else {
        obj->unk80[0] = ((obj->unk6F[0] - obj->unk6C[0]) << 12) / obj->unk68;
        obj->unk80[1] = ((obj->unk6F[1] - obj->unk6C[1]) << 12) / obj->unk68;
        obj->unk80[2] = ((obj->unk6F[2] - obj->unk6C[2]) << 12) / obj->unk68;
    }
    if (obj->unk6A < 0x10) {
        obj->unk86[0] = 0;
        obj->unk86[1] = 0;
        obj->unk86[2] = 0;
    } else {
        obj->unk86[0] = ((obj->unk75[0] - obj->unk72[0]) << 12) / obj->unk6A;
        obj->unk86[1] = ((obj->unk75[1] - obj->unk72[1]) << 12) / obj->unk6A;
        obj->unk86[2] = ((obj->unk75[2] - obj->unk72[2]) << 12) / obj->unk6A;
    }
    obj->unk78.unk1[2] = obj->unk6C[1];
    obj->unk78.unk1[3] = obj->unk6C[2];
    obj->unk78.unk1[1] = obj->unk6C[0];
    obj->unk7C.unk1[1] = obj->unk72[0];
    obj->unk7C.unk1[2] = obj->unk72[1];
    obj->unk7C.unk1[3] = obj->unk72[2];
    if (obj->unk80[0] < 0) {
        t = obj->unk6F[0];
        obj->unk6F[0] = obj->unk6C[0];
        obj->unk6C[0] = t;
    }
    if (obj->unk80[1] < 0) {
        t = obj->unk6F[1];
        obj->unk6F[1] = obj->unk6C[1];
        obj->unk6C[1] = t;
    }
    if (obj->unk80[2] < 0) {
        t = obj->unk6F[2];
        obj->unk6F[2] = obj->unk6C[2];
        obj->unk6C[2] = t;
    }
    if (obj->unk86[0] < 0) {
        t = obj->unk75[0];
        obj->unk75[0] = obj->unk72[0];
        obj->unk72[0] = t;
    }
    if (obj->unk86[1] < 0) {
        t = obj->unk75[1];
        obj->unk75[1] = obj->unk72[1];
        obj->unk72[1] = t;
    }
    if (obj->unk86[2] < 0) {
        t = obj->unk75[2];
        obj->unk75[2] = obj->unk72[2];
        obj->unk72[2] = t;
    }
}

/* One of the colours' bytes a step on, from lo to hi; at an end, back
   the other way with flags 1. */
#define FUNC_8006FB7C_STEP(cur, rate, lo, hi, end) \
    {                                               \
    u8 c;                                           \
    u8 bound;                                       \
    s32 d;                                          \
                                                    \
    d = (obj->rate * dt) / 300;                     \
    if (d > 0) {                                    \
        c = obj->cur;                               \
        bound = obj->hi;                            \
        if (c + d < bound) {                        \
            obj->cur = c + d;                       \
        } else {                                    \
            goto end;                               \
        }                                           \
    } else if (d < 0) {                             \
        c = obj->cur;                               \
        bound = obj->lo;                            \
        if (bound >= c + d) {                       \
        end:                                        \
            obj->cur = bound;                       \
            if (obj->unk8C & 1) {                   \
                obj->rate = -obj->rate;             \
            }                                       \
        } else {                                    \
            obj->cur = c + d;                       \
        }                                           \
    }                                               \
    }

void func_8006FB7C(UnkStruct_8007043C *obj, s32 dt) {

    FUNC_8006FB7C_STEP(unk78.unk1[1], unk80[0], unk6C[0], unk6F[0], end1);
    FUNC_8006FB7C_STEP(unk78.unk1[2], unk80[1], unk6C[1], unk6F[1], end2);
    FUNC_8006FB7C_STEP(unk78.unk1[3], unk80[2], unk6C[2], unk6F[2], end3);
    FUNC_8006FB7C_STEP(unk7C.unk1[1], unk86[0], unk72[0], unk75[0], end4);
    FUNC_8006FB7C_STEP(unk7C.unk1[2], unk86[1], unk72[1], unk75[1], end5);
    FUNC_8006FB7C_STEP(unk7C.unk1[3], unk86[2], unk72[2], unk75[2], end6);
}

intptr_t func_8006FF44(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8009AA38 *m;

    if (func_8003C7B8(msg, obj, arg2, arg3) == 0) {
        switch ((u32) msg) {
            case 1:
                break;
            case 0:
                if (obj->unk1A & 4) {
                    m = func_8003D9F8(obj->unk1C != NULL ? obj->unk1C->unk34 : NULL, obj->unk1A, obj->unkE, 1,
                                      obj->unk1C, &obj->unk34);
                    func_8001B148(m, &((UnkStruct_8007043C *) obj)->unk94, &((UnkStruct_8007043C *) obj)->unk94, 1);
                }
                func_8006F898((UnkStruct_8007043C *) obj);
            case 6:
                return 1;
            case 10:
                func_800181D4(obj);
                return 0;
            default:
                return func_8003C980(msg, obj, arg2, arg3);
        }
    }
    return 0;
}

void func_80070048(UnkStruct_8003C14C *list, s32 dt) {
    UnkStruct_8007043C *obj;
    s32 t;

    t = dt * 16;
    for (; list != NULL; list = list->unk0) {
        obj = (UnkStruct_8007043C *) list;
        if (!(obj->unk0.unkF & 8)) {
            if (obj->unk94.pad != 0) {
                obj->unk94.vy += (obj->unk94.pad * t) >> 12;
            }
            obj->unk0.unk34.unk24.unk0 += (obj->unk94.vx * t) >> 8;
            obj->unk0.unk34.unk24.unk4 += (obj->unk94.vy * t) >> 8;
            obj->unk0.unk34.unk24.unk8 += (obj->unk94.vz * t) >> 8;
            obj->unk0.unk12 += (obj->unk66 * t) >> 12;
            func_8006FB7C(obj, dt);
        }
    }
}

void func_80070158(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos) {
    UnkStruct_80044610 d;
    SVECTOR out;
    SVECTOR v;
    UnkStruct_8009AA38 *m;
    UnkStruct_8007043C *obj;

    for (; list != NULL; list = list->unk0) {
        obj = (UnkStruct_8007043C *) list;
        if (obj->unk0.unkF & 8) {
            continue;
        }
        m = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 0,
                          obj->unk0.unk1C, &obj->unk0.unk34);
        d.unk0 = m->unk24.unk0 - pos->unk0;
        d.unk4 = m->unk24.unk4 - pos->unk4;
        d.unk8 = m->unk24.unk8 - pos->unk8;
        if (func_8001A100(&d) - obj->unk0.unk12 * 16 > 0x1FFFF) {
            continue;
        }
        d.unk0 = m->unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
        d.unk4 = m->unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
        d.unk8 = m->unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
        v.vx = d.unk0 >> 4;
        v.vy = d.unk4 >> 4;
        v.vz = d.unk8 >> 4;
        func_80010820(&D_8009F9E4->unk28.unk0);
        func_8001010C(&v, &out, 1);
        if (func_80019D90(&out, obj->unk0.unk12 * 16) == 2) {
            port_object_once(obj);
            func_80010704(&v, &out);
            if (obj->unk8C & 2) {
                func_8001484C(&out, obj->unk78.unk0, obj->unk7C.unk0, obj->unk8E, obj->unk0.unk12, 0x200,
                              (obj->unk90 << 8) | obj->unk8F);
            } else if (obj->unk8C & 4) {
                func_80014490(&out, obj->unk78.unk0, obj->unk7C.unk0, obj->unk8E, obj->unk0.unk12, 0x200,
                              (obj->unk90 << 8) | obj->unk8F);
            } else {
                func_8001484C(&out, obj->unk78.unk0, obj->unk7C.unk0, obj->unk8E, obj->unk0.unk12, 0x200, 0);
            }
        }
    }
}

void func_800703A8(UnkStruct_800703A8 *record) {
    UnkStruct_800703A8 *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = ALLOC(UnkStruct_800703A8, 2);
    if (copy == NULL) {
        return;
    }
    *copy = *record;
    func_8003C404(&copy->unk0);
}

UnkStruct_8007043C *func_8007043C(UnkStruct_800703A8 *record) {
    UnkStruct_800188D0 m;
    UnkStruct_8007043C *obj;
    s32 n;
    s32 ry;
    s32 rx;

    obj = ALLOC(UnkStruct_8007043C, 1);
    if (obj == NULL) {
        return NULL;
    }
    func_8003C14C(&obj->unk0, &record->unk0);
    obj->unk0.unk24 = func_8006FF44;
    obj->unk0.unk12 = record->unk34;
    obj->unk66 = record->unk38;
    obj->unk68 = record->unk3A;
    obj->unk6A = record->unk3C;
    obj->unk6C[0] = record->unk3E[0];
    obj->unk6C[1] = record->unk3E[1];
    obj->unk6C[2] = record->unk3E[2];
    obj->unk6F[0] = record->unk41[0];
    obj->unk6F[1] = record->unk41[1];
    obj->unk6F[2] = record->unk41[2];
    obj->unk72[0] = record->unk44[0];
    obj->unk72[1] = record->unk44[1];
    obj->unk72[2] = record->unk44[2];
    obj->unk75[0] = record->unk47[0];
    obj->unk75[1] = record->unk47[1];
    obj->unk75[2] = record->unk47[2];
    obj->unk8C = record->unk56;
    obj->unk8E = record->unk36;
    if (record->unk4A < 0) {
        rx = (u32) func_80019668() % -record->unk4A;
    } else {
        rx = record->unk4A;
    }
    if (record->unk4C < 0) {
        ry = (u32) func_80019668() % -record->unk4C;
    } else {
        ry = record->unk4C;
    }
    func_800188D0(rx, -ry, 0, &m);
    obj->unk94.vx = ((m.unk0[2].unk0 >> 4) * record->unk4E) >> 12;
    obj->unk94.vy = ((m.unk0[2].unk4 >> 4) * record->unk4E) >> 12;
    obj->unk94.vz = ((m.unk0[2].unk8 >> 4) * record->unk4E) >> 12;
    obj->unk8F = record->unk52;
    n = (u16) record->unk54;
    if (record->unk54 < 0) {
        n = (u32) func_80019668() % -record->unk54;
    }
    obj->unk90 = n;
    obj->unk94.pad = record->unk50;
    obj->unk0.unkA = 0;
    obj->unk0.unk8 = obj->unk8E + 1;
    return obj;
}

void func_800706C4(UnkStruct_80019C38 *arg0) {
    /* the chunk's data starts 4 bytes into the record */
    func_800703A8((UnkStruct_800703A8 *) (func_80019C38(arg0->unk0, arg0->unk20, 0x74414354, arg0->unk1C) - 4));
    func_800181D4(arg0);
}

void func_80070710(UnkStruct_80073590 *end) {
    func_800181D4(end);
}

/* us calls func_80019668 for the scatter, eu and de func_800196C4: seven
   calls in func_80070730 (the player's pick is func_80019668 in all three)
   and func_80070E48's three. */
#if VERSION_US
#define ARC_RANDOM func_80019668
#else
#define ARC_RANDOM func_800196C4
#endif

/* Where an arc's end is (out): its place, or its model's point, moved by
   up to unk1A at random (flags 1 or 8: across, its height from 550BC's
   func_80067684; 8 with arg3: arg3's place; else in any direction), less
   the arc's first end's model's place with the arc's flags 8.  With flags
   2, now and then a player's place instead, when the end is near it: the
   result is that player's index, else -1. */
s16 func_80070730(UnkStruct_8007377C *arc, UnkStruct_80073590 *end, UnkStruct_80044610 *out, UnkStruct_80044610 *arg3) {
    VECTOR v;
    s32 w[4]; /* func_8001846C's two results, for two random angles */
    s16 ret;
    UnkStruct_80044610 *pos;
    s16 r;
    s16 d;
    u32 player;
    s32 shift;
    u8 local;

    ret = -1;
    local = 0;
    if (end->unk0 != NULL) {
        local = (arc->unkE >> 3) & 1;
    }
    if (end != NULL) {
        if (end->unk0 == NULL) {
            pos = &end->unkC.unk1;
            r = (end->unk1A + (end->unk1A >> 31)) ^ (end->unk1A >> 31);
        } else {
            func_8003D0F0(end->unk0, end->unkC.unk0, end->unk18 & 0x10, out);
            pos = out;
            if (!local) {
                func_80010820(&end->unk0->unk4.unk0);
                func_8001006C(out, out, 1);
                out->unk0 += end->unk0->unk4.unk24.unk0;
                out->unk4 += end->unk0->unk4.unk24.unk4;
                out->unk8 += end->unk0->unk4.unk24.unk8;
            }
            local = 0;
            if (end->unk1A < 0) {
                r = (u32) ((s16) end->unk0->unk46 * -end->unk1A) >> 12;
            } else {
                r = end->unk1A;
            }
        }
        if (end->unk18 & 2) {
            player = (u32) func_80019668() % D_8009FA0C;
            if (func_80019668() & 1) {
                shift = 5;
                if (arc->unkE & 0x20) {
                    shift = 4;
                }
                v.vx = pos->unk0 - D_8009FA58[player]->unk0.unk28.unk34.unk0;
                v.vy = pos->unk4 - D_8009FA58[player]->unk0.unk28.unk34.unk4;
                v.vz = pos->unk8 - D_8009FA58[player]->unk0.unk28.unk34.unk8;
                if ((func_80019F54(&v) >> shift) < r + (s16) D_8009FA58[player]->unk0.unk28.unk46) {
                    pos = &D_8009FA58[player]->unk0.unk28.unk34;
                    r = 0;
                    ret = player;
                }
            }
        }
        d = r;
        if (d != 0) {
            if (end->unk18 & 9) {
                d = (u32) ((ARC_RANDOM() & 0xFFF) * d) >> 12;
                func_8001846C(ARC_RANDOM() & 0xFFF, &v.vx, &v.vz);
                v.vy = 0;
                if ((end->unk18 & 8) && arg3 != NULL) {
                    out->unk0 = arg3->unk0;
                    out->unk8 = arg3->unk8;
                    out->unk4 = func_80067684(arg3, (ARC_RANDOM() & 1) ? -1 : -2);
                    if (end->unk0 != NULL && (arc->unkE & 8)) {
                        out->unk0 -= arc->unk4->unk0->unk4.unk24.unk0;
                        out->unk4 -= arc->unk4->unk0->unk4.unk24.unk4;
                        out->unk8 -= arc->unk4->unk0->unk4.unk24.unk8;
                        local = 0;
                    }
                } else {
                    v.vx = ((v.vx >> 4) * d) >> 8;
                    v.vy = ((v.vy >> 4) * d) >> 8;
                    v.vz = ((v.vz >> 4) * d) >> 8;
                    if (end->unk0 != NULL && (arc->unkE & 8)) {
                        v.vx += arc->unk4->unk0->unk4.unk24.unk0;
                        v.vy += arc->unk4->unk0->unk4.unk24.unk4;
                        v.vz += arc->unk4->unk0->unk4.unk24.unk8;
                        v.vx += pos->unk0;
                        v.vy += pos->unk4;
                        v.vz += pos->unk8;
                        v.vy = func_80067684((UnkStruct_80044610 *) &v, (ARC_RANDOM() & 1) ? -1 : -2);
                        out->unk0 = v.vx - arc->unk4->unk0->unk4.unk24.unk0;
                        out->unk4 = v.vy - arc->unk4->unk0->unk4.unk24.unk4;
                        out->unk8 = v.vz - arc->unk4->unk0->unk4.unk24.unk8;
                        local = 0;
                    } else {
                        out->unk0 = v.vx + pos->unk0;
                        out->unk4 = v.vy + pos->unk4;
                        out->unk8 = v.vz + pos->unk8;
                        out->unk4 = func_80067684(out, (ARC_RANDOM() & 1) ? -1 : -2);
                    }
                }
            } else {
                func_8001846C(ARC_RANDOM() & 0xFFF, &w[0], &w[1]);
                func_8001846C(ARC_RANDOM() & 0xFFF, &w[2], &w[3]);
                w[1] >>= 2;
                w[2] >>= 2;
                w[3] >>= 2;
                v.vx = (w[1] * w[2]) >> 12;
                v.vy = -w[0];
                v.vz = (w[1] * w[3]) >> 12;
                out->unk0 = pos->unk0 + (((v.vx >> 4) * d) >> 8);
                out->unk4 = pos->unk4 + (((v.vy >> 4) * d) >> 8);
                out->unk8 = pos->unk8 + (((v.vz >> 4) * d) >> 8);
            }
        } else {
            *out = *pos;
        }
    } else {
        out->unk0 = 0;
        out->unk4 = 0;
        out->unk8 = 0;
    }
    if (local) {
        out->unk0 -= arc->unk4->unk0->unk4.unk24.unk0;
        out->unk4 -= arc->unk4->unk0->unk4.unk24.unk4;
        out->unk8 -= arc->unk4->unk0->unk4.unk24.unk8;
    }
    return ret;
}

/* fake: the places of the steps, sides and heights as arrays of words */
#define V(v) ((s32 *) (v))
void func_80070E48(UnkStruct_8007377C *arc, UnkStruct_80070E48 *strand, u8 arg2) {
    UnkStruct_80044610 d;
    UnkStruct_80044610 s[3];
    UnkStruct_80044610 p[5];
    UnkStruct_80044610 q[5];
    UnkStruct_80044610 a;
    UnkStruct_80044610 b;
    UnkStruct_80044610 cur;
    UnkStruct_80044610 half;
    s32 len;
    s32 step;
    s32 w;
    s32 dist;
    s32 n;
    s32 f;
    s32 m;
    s32 i;
    u32 j;
    u32 k;
    u32 r;

    strand->unkC = arc->unk1A;
    strand->unkD = arc->unk1B;
    strand->unkE = arc->unk1C;
    if (arc->unk24 > 0) {
        if (arc->unk4 != NULL && arc->unk4->unk4 != NULL && (arc->unk4->unk18 & 4)) {
            UnkStruct_8003C9FC msg;

            msg.unk0 = 0;
            msg.unk6 = 8;
            if (arc->unk4->unk4->unk16 == 2 || arc->unk4->unk4->unk16 == 0xF || arc->unk4->unk4->unk16 == 7) {
                msg.unk4 = 1000;
            } else {
                msg.unk4 = arc->unk24;
            }
            msg.unk8 = 0;
            arc->unk4->unk4->unk4(0xE, arc->unk4->unk4, (uintptr_t) &msg, 0);
        }
        if (arc->unk8 != NULL && arc->unk8->unk4 != NULL && (arc->unk8->unk18 & 4)) {
            UnkStruct_8003C9FC msg;

            msg.unk0 = 0;
            msg.unk6 = 8;
            if (arc->unk8->unk4->unk16 == 2 || arc->unk8->unk4->unk16 == 0xF || arc->unk8->unk4->unk16 == 7) {
                msg.unk4 = 1000;
            } else {
                msg.unk4 = arc->unk24;
            }
            msg.unk8 = 0;
            arc->unk8->unk4->unk4(0xE, arc->unk8->unk4, (uintptr_t) &msg, 0);
        }
    }
    if (arg2) {
        r = func_80070730(arc, arc->unk4, strand->unk0, NULL);
        if (r != -1) {
            UnkStruct_8003C9FC msg;

            msg.unk0 = 0;
            msg.unk6 = 8;
            msg.unk4 = arc->unk24;
            msg.unk8 = 0;
            D_8009FA58[r]->unk0.unk4(0xE, &D_8009FA58[r]->unk0, (uintptr_t) &msg, 0);
        }
        {
            r = func_80070730(arc, arc->unk8, &strand->unk0[strand->unk8], strand->unk0);
            if (r != -1) {
                UnkStruct_8003C9FC msg;

                msg.unk0 = 0;
                msg.unk6 = 8;
                msg.unk4 = arc->unk24;
                msg.unk8 = 0;
                D_8009FA58[r]->unk0.unk4(0xE, &D_8009FA58[r]->unk0, (uintptr_t) &msg, 0);
            }
        }
    }
    /* fake: the loop puts w in s0 */
    do {
        w = arc->unk16 >> 7;
    } while (0);
    d.unk0 = strand->unk0[strand->unk8].unk0 - strand->unk0[0].unk0;
    d.unk4 = strand->unk0[strand->unk8].unk4 - strand->unk0[0].unk4;
    d.unk8 = strand->unk0[strand->unk8].unk8 - strand->unk0[0].unk8;
    m = 0;
    dist = func_8001A314(&d);
    dist >>= 4;
    len = dist / strand->unk8;
    V(&s[m])[0] = d.unk0 >> 4;
    V(&s[m])[1] = d.unk4 >> 4;
    V(&s[m])[2] = d.unk8 >> 4;
    V(&s[m])[0] = (V(&s[m])[0] * len) >> 9;
    V(&s[m])[1] = (V(&s[m])[1] * len) >> 9;
    V(&s[m])[2] = (V(&s[m])[2] * len) >> 9;
    for (m = 1; m < 3; m++) {
        V(&s[m])[0] = s[0].unk0 + V(&s[m - 1])[0];
        V(&s[m])[1] = s[0].unk4 + V(&s[m - 1])[1];
        V(&s[m])[2] = s[0].unk8 + V(&s[m - 1])[2];
    }
    /* fake: p[1] holds the sizes until it is filled */
    p[1].unk0 = d.unk0 < 0 ? -d.unk0 : d.unk0;
    p[1].unk4 = d.unk4 < 0 ? -d.unk4 : d.unk4;
    p[1].unk8 = d.unk8 < 0 ? -d.unk8 : d.unk8;
    if (p[1].unk0 < 0xCCCC) {
        p[0].unk0 = 0;
        p[0].unk4 = -d.unk8;
        p[0].unk8 = d.unk4;
    } else if (p[1].unk4 < 0xCCCC) {
        p[0].unk0 = d.unk8;
        p[0].unk4 = 0;
        p[0].unk8 = -d.unk0;
    } else if (p[1].unk8 < 0xCCCC) {
        p[0].unk0 = -d.unk4;
        p[0].unk4 = d.unk0;
        p[0].unk8 = 0;
    }
    q[0].unk0 = ((d.unk8 * (p[0].unk4 >> 4)) >> 12) - ((d.unk4 * (p[0].unk8 >> 4)) >> 12);
    q[0].unk4 = ((d.unk0 * (p[0].unk8 >> 4)) >> 12) - ((d.unk8 * (p[0].unk0 >> 4)) >> 12);
    q[0].unk8 = ((d.unk4 * (p[0].unk0 >> 4)) >> 12) - ((d.unk0 * (p[0].unk4 >> 4)) >> 12);
    p[0].unk0 = -((p[0].unk0 * w) >> 12);
    p[0].unk4 = -((p[0].unk4 * w) >> 12);
    p[0].unk8 = -((p[0].unk8 * w) >> 12);
    half.unk0 = -(p[0].unk0 >> 1);
    half.unk4 = -(p[0].unk4 >> 1);
    half.unk8 = -(p[0].unk8 >> 1);
    for (m = 1; m < 5; m++) {
        V(&p[m])[0] = half.unk0 + V(&p[m - 1])[0];
        V(&p[m])[1] = half.unk4 + V(&p[m - 1])[1];
        V(&p[m])[2] = half.unk8 + V(&p[m - 1])[2];
    }
    q[0].unk0 = -((q[0].unk0 * w) >> 12);
    q[0].unk4 = -((q[0].unk4 * w) >> 12);
    q[0].unk8 = -((q[0].unk8 * w) >> 12);
    half.unk0 = -(q[0].unk0 >> 1);
    half.unk4 = -(q[0].unk4 >> 1);
    half.unk8 = -(q[0].unk8 >> 1);
    for (m = 1; m < 5; m++) {
        V(&q[m])[0] = half.unk0 + V(&q[m - 1])[0];
        V(&q[m])[1] = half.unk4 + V(&q[m - 1])[1];
        V(&q[m])[2] = half.unk8 + V(&q[m - 1])[2];
    }
    f = 0x1000;
    cur = strand->unk0[0];
    a.unk0 = 0;
    a.unk4 = 0;
    a.unk8 = 0;
    b.unk0 = 0;
    b.unk4 = 0;
    b.unk8 = 0;
    step = 0x1000 / strand->unk8;
    {
        UnkStruct_80044610 o;

        for (i = 1; i < strand->unk8; i++) {
            j = (u32) ARC_RANDOM() % 5;
            k = (u32) ARC_RANDOM() % 5;
            r = (u32) ARC_RANDOM() % 3;
            a.unk0 += V(&p[j])[0];
            a.unk4 += V(&p[j])[1];
            a.unk8 += V(&p[j])[2];
            b.unk0 += V(&q[k])[0];
            b.unk4 += V(&q[k])[1];
            b.unk8 += V(&q[k])[2];
            o.unk0 = (((a.unk0 + b.unk0) >> 4) * f) >> 8;
            o.unk4 = (((a.unk4 + b.unk4) >> 4) * f) >> 8;
            o.unk8 = (((a.unk8 + b.unk8) >> 4) * f) >> 8;
            strand->unk0[i].unk0 = cur.unk0 + V(&s[r])[0];
            strand->unk0[i].unk4 = cur.unk4 + V(&s[r])[1];
            strand->unk0[i].unk8 = cur.unk8 + V(&s[r])[2];
            strand->unk0[i].unk0 += o.unk0;
            strand->unk0[i].unk4 += o.unk4;
            strand->unk0[i].unk8 += o.unk8;
            cur.unk0 += s[1].unk0;
            cur.unk4 += s[1].unk4;
            cur.unk8 += s[1].unk8;
            f -= step;
            n = arc->unk14;
            if (n != 0) {
                strand->unk4[i].unk0 = ((o.unk0 >> 4) * n) >> 12;
                strand->unk4[i].unk2 = ((o.unk4 >> 4) * n) >> 12;
                strand->unk4[i].unk4 = ((o.unk8 >> 4) * n) >> 12;
            }
        }
    }
}

u8 func_800718B8(UnkStruct_8007377C *arc, s32 index, s32 d0, s32 d1, s32 d2) {
    UnkStruct_80070E48 *strand;
    u8 a;
    u8 b;
    u8 c;
    s32 alive;
    u8 go;

    strand = &arc->unk10[index];
    if (strand->unkE != 0) {
        if (strand->unkE < d2) {
            strand->unkE = 0;
        } else {
            strand->unkE -= d2;
        }
    }
    if (strand->unkD != 0) {
        if (strand->unkD < d1) {
            strand->unkD = 0;
        } else {
            strand->unkD -= d1;
        }
    }
    if (strand->unkC != 0) {
        if (strand->unkC < d0) {
            strand->unkC = 0;
        } else {
            strand->unkC -= d0;
        }
    }
    a = (d0 != 0 && strand->unkC != 0);
    b = (d1 != 0 && strand->unkD != 0);
    a |= b;
    c = (d2 != 0 && strand->unkE != 0);
    alive = c | a;
    if (arc->unkE & 0x8000) {
        if ((func_80019668() & 1) || !(arc->unkE & 2)) {
            go = 1;
            if (arc->unkE & 0x2000) {
                go = !alive;
            }
            if (go) {
                if (arc->unk26 <= 0 || --arc->unk26 > 0) {
                    func_80070E48(arc, strand, 1);
                } else {
                    arc->unkE = (arc->unkE & ~2) | 1;
                }
            }
        }
    }
    return alive;
}

void func_80071A68(UnkStruct_8007377C *arc) {
    s32 i;

    if (arc->unk4 != NULL) {
        func_80070710(arc->unk4);
    }
    if (arc->unk8 != NULL) {
        func_80070710(arc->unk8);
    }
    for (i = 0; i < arc->unkC; i++) {
        if (arc->unk10[i].unk4 != NULL) {
            func_800181D4(arc->unk10[i].unk4);
        }
        func_800181D4(arc->unk10[i].unk0);
    }
    func_800181D4(arc->unk10);
    func_800181D4(arc);
}

void func_80071B40(UnkStruct_8007377C *arc, s32 dt) {
    UnkStruct_80073590 *end;
    UnkStruct_80070E48 *strand;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 i;
    s32 j;
    u8 alive;

    alive = 0;
    end = arc->unk8;
    if (end != NULL && end->unk4 != NULL && end->unk0 != NULL && end->unk4->unk8 != end->unk8) {
        func_8003D0F0(end->unk0, end->unkC.unk0, end->unk18 & 0x10, &end->unkC.unk1);
        if (arc->unkE & 8) {
            func_80010820(&arc->unk4->unk0->unk4.unk0);
            func_8001006C(&arc->unk8->unkC.unk1, &arc->unk8->unkC.unk1, 1);
            arc->unk8->unkC.unk1.unk0 += arc->unk4->unk0->unk4.unk24.unk0;
            arc->unk8->unkC.unk1.unk4 += arc->unk4->unk0->unk4.unk24.unk4;
            arc->unk8->unkC.unk1.unk8 += arc->unk4->unk0->unk4.unk24.unk8;
        }
        arc->unk8->unk0 = NULL;
        arc->unk8->unk4 = NULL;
    }
    end = arc->unk4;
    if (end != NULL && end->unk4 != NULL && end->unk0 != NULL && end->unk4->unk8 != end->unk8) {
        func_8003D0F0(end->unk0, end->unkC.unk0, end->unk18 & 0x10, &end->unkC.unk1);
        if (arc->unkE & 8) {
            func_80010820(&arc->unk4->unk0->unk4.unk0);
            func_8001006C(&arc->unk4->unkC.unk1, &arc->unk4->unkC.unk1, 1);
            arc->unk4->unkC.unk1.unk0 += arc->unk4->unk0->unk4.unk24.unk0;
            arc->unk4->unkC.unk1.unk4 += arc->unk4->unk0->unk4.unk24.unk4;
            arc->unk4->unkC.unk1.unk8 += arc->unk4->unk0->unk4.unk24.unk8;
        }
        arc->unk4->unk0 = NULL;
        arc->unk4->unk4 = NULL;
        arc->unkE &= ~8;
    }
    if (!(arc->unkE & 0x4000)) {
        d0 = (arc->unk1E * dt) >> 8;
        d1 = (arc->unk20 * dt) >> 8;
        d2 = (arc->unk22 * dt) >> 8;
        if (arc->unkE & 2) {
            arc->unk18 -= dt;
            if (arc->unk18 < 0) {
                arc->unkE |= 0x8000;
                arc->unk18 = arc->unk28;
            }
        }
        for (i = 0; i < arc->unkC; i++) {
            alive |= func_800718B8(arc, i, d0, d1, d2);
            if (arc->unk14 != 0) {
                strand = &arc->unk10[i];
                for (j = 1; j < strand->unk8; j++) {
                    strand->unk0[j].unk0 += (strand->unk4[j].unk0 * dt) >> 3;
                    strand->unk0[j].unk4 += (strand->unk4[j].unk2 * dt) >> 3;
                    strand->unk0[j].unk8 += (strand->unk4[j].unk4 * dt) >> 3;
                }
            }
        }
        if (!alive && (arc->unkE & 1)) {
            arc->unkE |= 0x1000;
        }
        arc->unkE &= 0x7FFF;
    }
}

#ifdef NON_MATCHING
/* 3 differing words (us 3, eu 3, de 3): quad 2's tag is stored two words later, whatever
   the order of the last six statements (all tried) */
void func_80071FA4(UnkStruct_8007377C *arc, UnkStruct_80044610 *pos) {
    UnkStruct_8009AA38 m;
    UnkStruct_80044610 d;
    UnkStruct_8009F9F0 *p;
    SVECTOR *a;
    s32 s;
    s32 i;
    s32 j;
    s32 prev;
    s32 next;
    s32 width;
    s32 step;
    s32 size;
    s32 len;
    s32 w;
    s16 dx;
    s16 dy;
    s16 z;

    if (arc->unkE & 0x4000) {
        return;
    }
    for (s = 0; s < arc->unkC; s++) {
        d.unk0 = arc->unk10[s].unk0[0].unk0 - pos->unk0;
        d.unk4 = arc->unk10[s].unk0[0].unk4 - pos->unk4;
        d.unk8 = arc->unk10[s].unk0[0].unk8 - pos->unk8;
        if (arc->unkE & 8) {
            d.unk0 += arc->unk4->unk0->unk34.unk0;
            d.unk4 += arc->unk4->unk0->unk34.unk4;
            d.unk8 += arc->unk4->unk0->unk34.unk8;
        }
        if (func_8001A100(&d) >= 0x20000) {
            d.unk0 = arc->unk10[s].unk0[arc->unk10[s].unk8].unk0 - pos->unk0;
            d.unk4 = arc->unk10[s].unk0[arc->unk10[s].unk8].unk4 - pos->unk4;
            d.unk8 = arc->unk10[s].unk0[arc->unk10[s].unk8].unk8 - pos->unk8;
            if (arc->unkE & 8) {
                d.unk0 += arc->unk4->unk0->unk34.unk0;
                d.unk4 += arc->unk4->unk0->unk34.unk4;
                d.unk8 += arc->unk4->unk0->unk34.unk8;
            }
            if (func_8001A100(&d) >= 0x20000) {
                continue;
            }
        }
        if (arc->unkE & 8) {
            for (j = 0; j < arc->unk10[s].unk8 + 1; j++) {
                D_800A6418.in[j].vx = arc->unk10[s].unk0[j].unk0 >> 4;
                D_800A6418.in[j].vy = arc->unk10[s].unk0[j].unk4 >> 4;
                D_800A6418.in[j].vz = arc->unk10[s].unk0[j].unk8 >> 4;
            }
        } else {
            for (j = 0; j < arc->unk10[s].unk8 + 1; j++) {
                D_800A6418.in[j].vx = (arc->unk10[s].unk0[j].unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
                D_800A6418.in[j].vy = (arc->unk10[s].unk0[j].unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
                D_800A6418.in[j].vz = (arc->unk10[s].unk0[j].unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
            }
        }
        if (arc->unkE & 8) {
            d.unk0 = arc->unk4->unk0->unk4.unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
            d.unk4 = arc->unk4->unk0->unk4.unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
            d.unk8 = arc->unk4->unk0->unk4.unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
            func_80010820(&D_8009F9E4->unk28.unk0);
            func_8001006C(arc->unk4->unk0->unk4.unk0.unk0, m.unk0.unk0, 3);
            func_80010820(&D_8009F9E4->unk28.unk0);
            func_8001006C(&d, &m.unk24, 1);
        } else {
            /* fake: *&, a plain word to the compiler: it orders the copy */
            *&m.unk0.unk0[0].unk0 = D_8009F9E4->unk28.unk0.unk0[0].unk0;
            m.unk0.unk0[0].unk4 = D_8009F9E4->unk28.unk0.unk0[0].unk4;
            m.unk0.unk0[0].unk8 = D_8009F9E4->unk28.unk0.unk0[0].unk8;
            m.unk0.unk0[1].unk0 = D_8009F9E4->unk28.unk0.unk0[1].unk0;
            m.unk0.unk0[1].unk4 = D_8009F9E4->unk28.unk0.unk0[1].unk4;
            m.unk0.unk0[1].unk8 = D_8009F9E4->unk28.unk0.unk0[1].unk8;
            m.unk0.unk0[2].unk0 = D_8009F9E4->unk28.unk0.unk0[2].unk0;
            m.unk0.unk0[2].unk4 = D_8009F9E4->unk28.unk0.unk0[2].unk4;
            m.unk0.unk0[2].unk8 = D_8009F9E4->unk28.unk0.unk0[2].unk8;
            m.unk24.unk0 = D_8009F9E4->unk28.unk24.unk0;
            m.unk24.unk4 = D_8009F9E4->unk28.unk24.unk4;
            m.unk24.unk8 = D_8009F9E4->unk28.unk24.unk8;
        }
        if (arc->unkE & 8) {
            func_80010750(&m);
        } else {
            func_80010820(&m.unk0);
        }
        func_8001047C(D_800A6418.in, D_800A6418.out, D_800AB388, arc->unk10[s].unk8 + 1);
        prev = 0;
        next = 1;
        width = arc->unk4->unk1C * 16;
        step = ((arc->unk8->unk1C - arc->unk4->unk1C) * 16) / (arc->unk10[s].unk8 + 1);
        for (i = 0; i < arc->unk10[s].unk8 + 1; i++) {
            if (!((D_800AB388[i] | D_800AB388[prev] | D_800AB388[next]) & 1)) {
                size = ((width >> 4) << 10) / D_800A6418.in[prev].vz;
                if (size < 3) {
                    size = 3;
                }
                D_800A7840[i] = D_800A6418.in[next].vy - D_800A6418.in[prev].vy;
                D_800A7898[i] = D_800A6418.in[prev].vx - D_800A6418.in[next].vx;
                w = D_800A7840[i];
                len = LENGTH2(w, D_800A7898[i]);
                if (len > 0) {
                    size = (size << 10) / len;
                    D_800A7840[i] = (w * size) >> 10;
                    D_800A7898[i] = (D_800A7898[i] * size) >> 10;
                } else {
                    D_800A7840[i] = D_800A7898[i] = 0;
                }
            }
            prev = i;
            next = i + 2;
            if (arc->unk10[s].unk8 < next) {
                next = arc->unk10[s].unk8;
            }
            width += step;
            if (width < 0) {
                width = 0;
            }
        }
        for (i = 0; i < arc->unk10[s].unk8; i++) {
            a = &D_800A6418.in[i];
            if ((D_800AB388[i] | D_800AB388[i + 1]) & 1) {
                continue;
            }
            z = ((a->vz + D_800A6418.in[i + 1].vz) >> 1) - 0x100;
            if (D_800A7840[i] == 0 && D_800A7898[i] == 0) {
                dx = D_800A6418.in[i + 1].vx - a->vx;
                dy = D_800A6418.in[i + 1].vy - a->vy;
                if (dx < 0) {
                    if (dy < 0) {
                        if (dx < dy) {
                            a->vx--;
                        } else {
                            a->vy--;
                        }
                    } else if (dy < -dx) {
                        a->vx--;
                    } else {
                        a->vy++;
                    }
                } else if (dy < 0) {
                    if (-dy < dx) {
                        a->vx++;
                    } else {
                        a->vy--;
                    }
                } else if (dy < dx) {
                    a->vx++;
                } else {
                    a->vy++;
                }
                p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                setlen(&p->tpage, 1);
                p->tpage.code[0] = 0xE10006A0;
                setaddr(&p->tpage, z);
                p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                setcode(&p->f2, 0x42);
                setaddr(&p->f2, z);
                setlen(&p->f2, 3);
                p->f2.r0 = arc->unk10[s].unkC;
                p->f2.g0 = arc->unk10[s].unkD;
                p->f2.b0 = arc->unk10[s].unkE;
                p->f2.x0 = a->vx;
                p->f2.y0 = a->vy;
                p->f2.x1 = D_800A6418.in[i + 1].vx;
                p->f2.y1 = D_800A6418.in[i + 1].vy;
            } else {
                UnkStruct_8009F9F0 *p;

                p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                p->gt4.x0 = a->vx;
                p->gt4.y0 = a->vy;
                p->gt4.x1 = a->vx - D_800A7840[i];
                p->gt4.y1 = a->vy - D_800A7898[i];
                p->gt4.x3 = D_800A6418.in[i + 1].vx - D_800A7840[i + 1];
                p->gt4.y3 = D_800A6418.in[i + 1].vy - D_800A7898[i + 1];
                p->gt4.x2 = D_800A6418.in[i + 1].vx;
                p->gt4.y2 = D_800A6418.in[i + 1].vy;
                if ((p->gt4.x0 >= 320 + port_wide || p->gt4.y0 >= SCREEN_H) && (p->gt4.x1 >= 320 + port_wide || p->gt4.y1 >= SCREEN_H)
                    && (p->gt4.x2 >= 320 + port_wide || p->gt4.y2 >= SCREEN_H) && (p->gt4.x3 >= 320 + port_wide || p->gt4.y3 >= SCREEN_H)) {
                    D_8009F9F0--;
                    continue;
                }
                setlen(&p->gt4, 12);
                setcode(&p->gt4, 0x3E);
                p->gt4.r0 = arc->unk10[s].unkC;
                p->gt4.g0 = arc->unk10[s].unkD;
                p->gt4.b0 = arc->unk10[s].unkE;
                p->gt4.r1 = 0;
                p->gt4.g1 = 0;
                p->gt4.b1 = 0;
                p->gt4.r3 = 0;
                p->gt4.g3 = 0;
                p->gt4.b3 = 0;
                p->gt4.r2 = arc->unk10[s].unkC;
                p->gt4.g2 = arc->unk10[s].unkD;
                p->gt4.b2 = arc->unk10[s].unkE;
                p->gt4w.unkC = 0;
                SET_UV(&p->gt4, 1, (D_8009F9B8[0] << 16) | 1);
                setaddr(&p->gt4, z);
                *(u16 *) &p->gt4.u2 = 0x101;
                *(u16 *) &p->gt4.u3 = 0x100;
                p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                p->gt4.x0 = a->vx;
                p->gt4.y0 = a->vy;
                p->gt4.x1 = D_800A6418.in[i + 1].vx;
                p->gt4.y1 = D_800A6418.in[i + 1].vy;
                p->gt4.x3 = D_800A6418.in[i + 1].vx + D_800A7840[i + 1];
                p->gt4.y3 = D_800A6418.in[i + 1].vy + D_800A7898[i + 1];
                p->gt4.x2 = a->vx + D_800A7840[i];
                p->gt4.y2 = a->vy + D_800A7898[i];
                if ((p->gt4.x0 >= 320 + port_wide || p->gt4.y0 >= SCREEN_H) && (p->gt4.x1 >= 320 + port_wide || p->gt4.y1 >= SCREEN_H)
                    && (p->gt4.x2 >= 320 + port_wide || p->gt4.y2 >= SCREEN_H) && (p->gt4.x3 >= 320 + port_wide || p->gt4.y3 >= SCREEN_H)) {
                    D_8009F9F0--;
                    continue;
                }
                setlen(&p->gt4, 12);
                setcode(&p->gt4, 0x3E);
                p->gt4.r0 = arc->unk10[s].unkC;
                p->gt4.g0 = arc->unk10[s].unkD;
                p->gt4.b0 = arc->unk10[s].unkE;
                p->gt4.r1 = arc->unk10[s].unkC;
                p->gt4.g1 = arc->unk10[s].unkD;
                p->gt4.b1 = arc->unk10[s].unkE;
                p->gt4.r3 = 0;
                p->gt4.g3 = 0;
                p->gt4.b3 = 0;
                p->gt4.r2 = 0;
                p->gt4.g2 = 0;
                p->gt4.b2 = 0;
                p->gt4w.unkC = 0;
                SET_UV(&p->gt4, 1, (D_8009F9B8[0] << 16) | 1);
                *(u16 *) &p->gt4.u2 = 0x101;
                setaddr(&p->gt4, z);
                *(u16 *) &p->gt4.u3 = 0x100;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/5F2F0", func_80071FA4);
#endif

void func_80072F7C(UnkStruct_8007377C *arc, UnkStruct_80044610 *pos) {
    UnkStruct_80072F7C pts;
    u8 flags[100];
    UnkStruct_80044610 d;
    UnkStruct_8009F9F0 *p;
    SVECTOR *a;
    s32 s;
    s32 i;
    s16 dx;
    s16 dy;

    if (arc->unkE & 0x4000) {
        return;
    }
    for (s = 0; s < arc->unkC; s++) {
        d.unk0 = arc->unk10[s].unk0[0].unk0 - pos->unk0;
        d.unk4 = arc->unk10[s].unk0[0].unk4 - pos->unk4;
        d.unk8 = arc->unk10[s].unk0[0].unk8 - pos->unk8;
        if (func_8001A100(&d) >= 0x20000) {
            d.unk0 = arc->unk10[s].unk0[arc->unk10[s].unk8].unk0 - pos->unk0;
            d.unk4 = arc->unk10[s].unk0[arc->unk10[s].unk8].unk4 - pos->unk4;
            d.unk8 = arc->unk10[s].unk0[arc->unk10[s].unk8].unk8 - pos->unk8;
            if (func_8001A100(&d) >= 0x20000) {
                continue;
            }
        }
        for (i = 0; i < arc->unk10[s].unk8 + 1; i++) {
            pts.in[i].vx = (arc->unk10[s].unk0[i].unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
            pts.in[i].vy = (arc->unk10[s].unk0[i].unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
            pts.in[i].vz = (arc->unk10[s].unk0[i].unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
        }
        func_80010820(&D_8009F9E4->unk28.unk0);
        port_object_once(arc);
        func_8001047C(pts.in, pts.out, flags, arc->unk10[s].unk8 + 1);
        for (i = 0; i < arc->unk10[s].unk8; i++) {
            a = &pts.in[i];
            if ((flags[i] | flags[i + 1]) & 1) {
                continue;
            }
            dx = pts.in[i + 1].vx - a->vx;
            dy = pts.in[i + 1].vy - a->vy;
            if (dx < 0) {
                if (dy < 0) {
                    if (dx < dy) {
                        a->vx--;
                    } else {
                        a->vy--;
                    }
                } else if (dy < -dx) {
                    a->vx--;
                } else {
                    a->vy++;
                }
            } else if (dy < 0) {
                if (-dy < dx) {
                    a->vx++;
                } else {
                    a->vy--;
                }
            } else if (dy < dx) {
                a->vx++;
            } else {
                a->vy++;
            }
            p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
            setlen(&p->tpage, 1);
            p->tpage.code[0] = 0xE10006A0;
            setaddr(&p->tpage, a->vz);
            p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
            setaddr(&p->f2, a->vz);
            setcode(&p->f2, 0x42);
            setlen(&p->f2, 3);
            p->f2.r0 = arc->unk10[s].unkC;
            p->f2.g0 = arc->unk10[s].unkD;
            p->f2.b0 = arc->unk10[s].unkE;
            p->f2.x0 = a->vx;
            p->f2.y0 = a->vy;
            p->f2.x1 = pts.in[i + 1].vx;
            p->f2.y1 = pts.in[i + 1].vy;
        }
    }
}

void func_800734B0(void) {
    D_8009F38C = NULL;
}

void func_800734BC(void) {
    UnkStruct_8007377C *arc;
    UnkStruct_8007377C *next;

    arc = D_8009F38C;
    while (arc != NULL) {
        next = arc->unk0;
        func_80073BA8(arc);
        arc = next;
    }
    D_8009F38C = NULL;
}

UnkStruct_80073590 *func_80073500(UnkStruct_80044610 *pos, s16 arg1, s16 arg2, u16 flags) {
    UnkStruct_80073590 *end;

    end = ALLOC(UnkStruct_80073590, 1);
    if (end == NULL) {
        return NULL;
    }
    end->unk18 = flags;
    end->unk1A = arg1;
    end->unk0 = NULL;
    end->unk4 = NULL;
    end->unk1C = arg2;
    end->unkC.unk1 = *pos;
    return end;
}

UnkStruct_80073590 *func_80073590(UnkStruct_8002AD58 *actor, UnkStruct_8003CF6C *model, s32 index, s16 arg3, s16 arg4,
                                  u16 flags) {
    UnkStruct_80073590 *end;

    end = ALLOC(UnkStruct_80073590, 1);
    if (end == NULL) {
        return NULL;
    }
    end->unk18 = flags;
    end->unk1A = arg3;
    end->unk1C = arg4;
    if (model == NULL && actor != NULL) {
        model = &actor->unk28;
    }
    end->unk0 = model;
    end->unkC.unk0 = index;
    end->unk4 = actor;
    if (actor != NULL) {
        end->unk8 = actor->unk8;
        if (model == NULL) {
            end->unk0 = &actor->unk28;
        }
    }
    return end;
}

void func_8007364C(s32 dt) {
    UnkStruct_8007377C *arc;
    UnkStruct_8007377C *next;
    UnkStruct_8007377C *prev;
    u16 flags;

    prev = NULL;
    for (arc = D_8009F38C; arc != NULL; arc = next) {
        flags = arc->unkE;
        next = arc->unk0;
        if (flags & 0x1000) {
            if (prev != NULL) {
                prev->unk0 = next;
            } else if (arc != NULL) { /* fake: arc is never NULL here; both branches the same */
                D_8009F38C = next;
            } else {
                D_8009F38C = next;
            }
            arc->unk0 = NULL;
            func_80071A68(arc);
        } else if (flags & 0x800) {
            func_80071B40(arc, dt);
            prev = arc;
        } else {
            arc->unkE = flags | 0x800;
            prev = arc;
        }
    }
}

void func_80073700(UnkStruct_80044610 *pos) {
    UnkStruct_8007377C *arc;

    for (arc = D_8009F38C; arc != NULL; arc = arc->unk0) {
        if (arc->unk4 != NULL || arc->unk8 != NULL) {
            func_80071FA4(arc, pos);
        } else {
            func_80072F7C(arc, pos);
        }
    }
}

UnkStruct_8007377C *func_8007377C(UnkStruct_80073590 *a, UnkStruct_80073590 *b, s32 segments, s32 count, u8 r, u8 g,
                                  u8 b2, s16 fade, s16 arg8, s16 arg9, s16 arg10, u8 arg11, s16 arg12, u16 flags) {
    UnkStruct_8007377C *arc;
    s32 i;
    s32 j;

    arc = ALLOC(UnkStruct_8007377C, 1);
    if (arc != NULL) {
        arc->unk0 = NULL;
        arc->unk4 = a;
        arc->unk8 = b;
        arc->unkC = count;
        flags |= flags & 1 ? 0x2000 : 0;
        arc->unkE = flags;
        arc->unk28 = arg10;
        arc->unk14 = arg9;
        arc->unk16 = arg8;
        arc->unk26 = arg11;
        arc->unk24 = arg12;
        arc->unk1A = r;
        arc->unk1B = g;
        arc->unk1C = b2;
        if (fade < 0x10) {
            arc->unk1E = 0;
            arc->unk20 = 0;
            arc->unk22 = 0;
        } else {
            arc->unk1E = (r << 12) / fade;
            arc->unk20 = (g << 12) / fade;
            arc->unk22 = (b2 << 12) / fade;
        }
        arc->unk10 = ALLOC_ARRAY(count, UnkStruct_80070E48, 1);
        if (arc->unk10 != NULL) {
            if (arc->unk4 != NULL && arc->unk4->unk0 == NULL) {
                arc->unkE &= ~8;
            }
            for (i = 0; i < count; i++) {
                arc->unk10[i].unk4 = NULL;
                arc->unk10[i].unk0 = NULL;
            }
            for (i = 0; i < count; i++) {
                if (arc->unk14 != 0) {
                    arc->unk10[i].unk4 = ALLOC_ARRAY((segments + 1), UnkStruct_80071B40, 1);
                    if (arc->unk10[i].unk4 == NULL) {
                        goto fail;
                    }
                }
                arc->unk10[i].unk0 = ALLOC_ARRAY((segments + 1), UnkStruct_80044610, 1);
                if (arc->unk10[i].unk0 == NULL) {
                    goto fail;
                }
                arc->unk10[i].unk8 = segments;
            }
            arc->unk18 = arc->unk28;
            for (i = 0; i < arc->unkC; i++) {
                func_80070E48(arc, &arc->unk10[i], 1);
            }
            arc->unk0 = D_8009F38C;
            D_8009F38C = arc;
            return arc;
        fail:
            for (j = 0; j <= i; j++) {
                if (arc->unk10[j].unk4 != NULL) {
                    func_800181D4(arc->unk10[j].unk4);
                }
                if (arc->unk10[j].unk0 != NULL) {
                    func_800181D4(arc->unk10[j].unk0);
                }
            }
            func_800181D4(arc->unk10);
        }
        func_800181D4(arc);
    }
    if (a != NULL) {
        func_80070710(a);
    }
    if (b != NULL) {
        func_80070710(b);
    }
    return NULL;
}

void func_80073BA8(UnkStruct_8007377C *arc) {
    arc->unkE |= 0x1000;
}

intptr_t func_80073BBC(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_80073F88 *record;
    UnkStruct_8003CF6C *model;
    UnkStruct_8002AD58 *actor;
    UnkStruct_80073590 *a;
    UnkStruct_80073590 *b;
    UnkStruct_80074024 *copy;
    u16 fa;
    u16 fb;
    u16 flags;
    u16 size;

    if (func_8003C7B8(msg, obj, arg2, arg3) != 0) {
        return 0;
    }
    switch ((u32) msg) {
        case 0:
            model = NULL;
            if (obj->unk1C != NULL) {
                model = obj->unk1C->unk34;
            }
            record = (UnkStruct_80073F88 *) obj->unk20;
            size = obj->unk12;
            fb = fa = record->unk4A & 1;
            if (record->unk4A & 0x20) {
                fa = fb = (record->unk4A & 1) | 8;
            }
            if (record->unk0.unk32 & 0x80) {
                fb |= 0x10;
            }
            fa |= record->unk4A & 4 ? 2 : 0;
            flags = 2;
            if (record->unk4A & 2) {
                flags = 0x2002;
            }
            if (record->unk4A & 0x40) {
                flags |= 0x20;
            }
            if (model != NULL) {
                if (obj->unk1C == NULL) {
                    actor = NULL;
                } else if (obj->unk1C->unk38 == 0) {
                    actor = obj->unk1C->unk4.unk1.unk0;
                } else {
                    actor = NULL;
                }
                if (obj->unk1A & 0x100) {
                    flags |= 8;
                }
                a = func_80073590(actor, model, (s8) obj->unkE, size, (record->unk4A & 8) ? 0 : record->unk48, fa);
                b = func_80073590(actor, model, (s8) obj->unkE, 0, record->unk48, fb);
            } else {
                b = func_80073500(&obj->unk34.unk24, 0, record->unk48, fb);
                a = func_80073500(&obj->unk34.unk24, size, (record->unk4A & 8) ? 0 : record->unk48, fa);
            }
            if (b == NULL) {
                if (a != NULL) {
                    func_80070710(a);
                }
                ((UnkStruct_80074024 *) obj)->unk64 = NULL;
                return 0;
            }
            if (a == NULL) {
                func_80070710(b);
                ((UnkStruct_80074024 *) obj)->unk64 = NULL;
                return 0;
            }
            if (((UnkStruct_80074024 *) obj)->unk64 != NULL) {
                func_80073BA8(((UnkStruct_80074024 *) obj)->unk64);
            }
            ((UnkStruct_80074024 *) obj)->unk64 =
                func_8007377C(b, a, (s16) record->unk36, (s16) record->unk38, record->unk3B, record->unk3C, record->unk3D,
                              record->unk3E, record->unk40, record->unk42, record->unk44, 0, record->unk0.unk2E, flags);
            return ((UnkStruct_80074024 *) obj)->unk64 != NULL;
        case 2:
            copy = ALLOC(UnkStruct_80074024, 1);
            if (copy == NULL) {
                return 0;
            }
            *copy = *(UnkStruct_80074024 *) obj;
            return (intptr_t) copy;
        case 10:
            if (((UnkStruct_80074024 *) obj)->unk64 != NULL) {
                func_80073BA8(((UnkStruct_80074024 *) obj)->unk64);
            }
            func_800181D4(obj);
            return 0;
        case 7:
            if (((UnkStruct_80073F88 *) obj->unk20)->unk4A & 0x10) {
                obj->unkF |= 1;
            }
            return 1;
        case 6:
            fa = ((UnkStruct_80073F88 *) obj->unk20)->unk4A & 0x10;
            return fa != 0;
        case 1:
        case 3:
        case 4:
        case 9:
            break;
        default:
            return func_8003C980(msg, obj, arg2, arg3);
    }
    return 0;
}

void func_80073F88(UnkStruct_80073F88 *record) {
    UnkStruct_80073F88 *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = ALLOC(UnkStruct_80073F88, 2);
    if (copy == NULL) {
        return;
    }
    *copy = *record;
    func_8003C404(&copy->unk0);
}

UnkStruct_80074024 *func_80074024(UnkStruct_80073F88 *record) {
    UnkStruct_80074024 *obj;
    s32 size;

    obj = ALLOC(UnkStruct_80074024, 1);
    if (obj == NULL) {
        return NULL;
    }
    func_8003C14C(&obj->unk0, &record->unk0);
    obj->unk0.unk24 = func_80073BBC;
    obj->unk64 = NULL;
    size = record->unk38 * record->unk36;
    record->unk4A |= 0x10;
    obj->unk0.unk8 = 0;
    obj->unk0.unkA = size * 2;
    return obj;
}

void func_800740B8(UnkStruct_80019C38 *arg0) {
    /* the chunk's data starts 4 bytes into the record */
    func_80073F88((UnkStruct_80073F88 *) (func_80019C38(arg0->unk0, arg0->unk20, 0x74414354, arg0->unk1C) - 4));
    func_800181D4(arg0);
}
