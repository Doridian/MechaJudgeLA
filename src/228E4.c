#include "common.h"
#include "psyq/libgte.h"
#include "game/object.h"
#include "game/player.h"
#include "game/fixed.h"
#include "game/model.h"
#include "1ADB4.h"
#include "228E4.h"
#include "2B10C.h"
#include "2FD70.h"
#include "30BD0.h"
#include "34DB0.h"
#include "41EA0.h"
#include "3D084.h"
#include "4214.h"
#include "48F14.h"
#include "550BC.h"
#include "5A31C.h"
#include "A7CC.h"
#include "A874.h"
#ifdef TARGET_PC
#include "port_game.h"
#endif
#include "text0.h"

/* The order func_800331CC tries the four places of D_8009FA94's unkA0 in, by
   an UnkStruct_800357C0's unk1C.  (GCC puts an array whose size isn't
   written in .data, however small.) */
static u8 D_8009AC50[] = { 3, 2, 1, 0 };
static u8 D_8009AC54[] = { 1, 0, 3, 2 };

/* |x| without a branch (x evaluated more than once). */
#define ABS(x) ((((x) >> 31) + (x)) ^ ((x) >> 31))

/* The larger of a and b, without a branch (evaluated more than once). */
#define MAX(a, b) ((a) - ((((a) - (b)) >> 31) & ((a) - (b))))

/* x = |x| (x evaluated more than once) */
#define MAKE_ABS(x)                                 \
    do {                                            \
        (x) = (((x) >> 31) + (x)) ^ ((x) >> 31);    \
    } while (0)

/* d = |a - b| */
#define ABS_DIFF(d, a, b)     \
    do {                      \
        (d) = (a) - (b);      \
        MAKE_ABS(d);          \
    } while (0)

/* out = how far a is from b on the ground, roughly: the larger difference
   and half the smaller; d, dz and min are scratch. */
#define GROUND_DIST(out, d, dz, min, a, b)     \
    do {                                       \
        ABS_DIFF(d, (a).unk0, (b).unk0);       \
        (dz) = (a).unk8 - (b).unk8;            \
        (min) = (d);                           \
        do {                                   \
            MAKE_ABS(dz);                      \
        } while (0);                           \
        if ((dz) < (d)) {                      \
            (min) = (dz);                      \
        }                                      \
    } while (0);                               \
    (out) = (d) + ((dz) - (min) / 2)

/* d = how far a is from b on the ground; x and z are scratch. */
#define ACTORS_DIST(d, x, z, a, b)                                          \
    (x) = (a)->unk28.unk4.unk24.unk0 - (b)->unk28.unk4.unk24.unk0;          \
    (z) = (a)->unk28.unk4.unk24.unk8 - (b)->unk28.unk4.unk24.unk8;          \
    (d) = SquareRoot12(MUL_FIXED16(x, x) + MUL_FIXED16(z, z)) << 2

void func_800320E4(UnkStruct_80032F3C *obj) {
    if (obj->unkFA != 3 && obj->unk0.unk16 != 0x25) {
        obj->unkDC.unk4 = obj->unkD0.unk4;
        obj->unkDC.unk0 = obj->unkD0.unk0 + ((((func_80019668() & 0x7FF) - 0x400) * obj->unk10E) >> 3);
        obj->unkDC.unk8 = obj->unkD0.unk8 + ((((func_80019668() & 0x7FF) - 0x400) * obj->unk10C) >> 3);
    }
}

s32 func_80032180(s32 msg, UnkStruct_80032F3C *obj, UnkStruct_8003AA94 *arg2, s32 arg3) {
    s32 facing[2]; /* a sine and a cosine */
    UnkStruct_80032180 *def;
    s32 y;

    func_8002AD58(msg, &obj->unk0, (uintptr_t) arg2, arg3);
    def = (UnkStruct_80032180 *) arg2->unk8.unk0;
    func_80060668(&def->unk24, &obj->unkA0);
    obj->unkFA = def->unk38;
    if (obj->unkFA == 2) {
        obj->unkFA = 1;
    }
    obj->unkFB = def->unk39;
    obj->unkFC = (def->unk4C * 75) >> 6;
    obj->unkFE = (def->unk4E * 75) >> 6;
    obj->unk100 = obj->unkFA == 0 ? obj->unkFC : obj->unkFE;
    obj->unk102 = -1;
    obj->unk116 = -1;
    obj->unkC8 = NULL;
    obj->unk104 = def->unk34;
    obj->unk105 = def->unk35;
    obj->unk106 = def->unk36;
    obj->unk10A = def->unk3C;
    obj->unk108 = def->unk3A;
    obj->unk10C = def->unk48 >> 5;
    obj->unk10E = def->unk4A >> 5;
    obj->unk110 = def->unk3E;
    obj->unk114 = def->unk40;
    obj->unk112 = def->unk42;
    obj->unkF8 = def->unk44;
    obj->unkF4 = (def->unk46 << 12) / 300;
    obj->unk0.unk84 = obj->unkF4 >> 8;
    if (obj->unkFB & 8) {
        obj->unk0.unk28.unk4.unk24.unk8 = def->unk50 << 9;
        obj->unk0.unk28.unk4.unk24.unk0 = def->unk52 << 9;
    }
    y = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0);
    obj->unk0.unk28.unk4.unk24.unk4 = y + (obj->unk114 << 4);
    obj->unkD0 = obj->unk0.unk28.unk4.unk24;
    if (obj->unkFB & 1) {
        func_800320E4(obj);
        obj->unk0.unk28.unk4.unk24 = obj->unkDC;
        y = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0);
        obj->unk0.unk28.unk4.unk24.unk4 = y + (obj->unk114 << 4);
    }
    if (obj->unkFB & 2) {
        obj->unk0.unk28.unk4.unk24.unk4 += 0x20000;
    } else if (obj->unkFB & 4) {
        obj->unkFA = 4;
        obj->unk0.unk28.unk4.unk24.unk4 = y + ((s16) obj->unk0.unk28.unk44 << 4);
    }
    obj->unkE8.unk0 = 0;
    obj->unkE8.unk4 = 0;
    obj->unkE8.unk8 = 0;
    func_8001846C(func_80019668() & 0xFFF, &facing[0], &facing[1]);
    obj->unk0.unk78.unk0 = facing[0];
    obj->unk0.unk78.unk8 = facing[1];
    obj->unk0.unk78.unk4 = 0;
    func_800193F8(&obj->unk0.unk78, &obj->unk0.unk28.unk4.unk0);
    func_800320E4(obj);
    obj->unk118 = 0x80000000U / ((obj->unk112 - obj->unk114) << 3);
    obj->unk11C = 0x80000000U / ((obj->unk114 - obj->unk110) << 3);
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unk120, 1, 0);
    }
    return 0;
}

/* The model's matrix from where it faces and `up`, then its point. */
#define ORIENT(obj, up)                                                                                      \
    func_80019310(&(obj)->unk0.unk78, up, &(obj)->unk0.unk28.unk4.unk0);                                     \
    func_80010750(&(obj)->unk0.unk28.unk4);                                                                  \
    func_80010234(&(obj)->unk0.unk28.unk0->unk34->unk8[(obj)->unk0.unk28.unk48].unk0, &(obj)->unk0.unk28.unk34, 1)

/* rise = how fast to go up or down from y to keep at the height `to`:
   0x1800 at most, which it is below lo and above hi (one macro: the two
   products are one line's, or they wouldn't share their code). */
#define HOLD_HEIGHT(rise, y, to, lo, hi, up, down)                     \
    if ((y) < (to)) {                                                  \
        (rise) = 0x1800;                                               \
        if ((y) > (lo)) {                                              \
            (rise) = (MUL_FIXED16((to) - (y), up) * 0x1800) >> 16;     \
        }                                                              \
    } else if ((y) >= (hi)) {                                          \
        (rise) = -0x1800;                                              \
    } else {                                                           \
        (rise) = (MUL_FIXED16((to) - (y), down) * 0x1800) >> 16;       \
    }

s32 func_800324E0(s32 msg, UnkStruct_80032F3C *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_80044610 to;
    UnkStruct_8002AD58 *actor;
    s32 dist;
    s32 ground;
    s32 lean;
    s32 rise;
    s32 dx;
    s32 dz;
    s32 t;
#ifdef TARGET_PC
    UnkStruct_80044610 lean0;
    UnkStruct_80044610 way;
#endif

    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044B34(&obj->unk0, &obj->unk120, dt, 0);
        func_800175F8(&obj->unk0.unk28, obj->unk120.unkC);
    }
    if (obj->unk0.unk16 != 0x25) {
        obj->unk102 -= dt;
        if (obj->unk102 < 0) {
            obj->unk102 = (func_80019668() & 0x1FF) + 900;
            obj->unkC8 = func_8004E80C(&obj->unk0, obj->unk105, obj->unk106, obj->unk104, obj->unk108 << 4, -0x10000, 0);
            if (obj->unkC8 != NULL) {
                obj->unkCC = obj->unkC8->unk8;
            }
        }
        if (obj->unkC8 != NULL && obj->unkCC != obj->unkC8->unk8) {
            func_800320E4(obj);
            obj->unkC8 = NULL;
        }
        if (obj->unkFA < 2) {
            obj->unk100 -= dt;
            if (obj->unk100 < 0) {
                if (obj->unkFA == 0) {
                    func_800320E4(obj);
                    obj->unkFA = 1;
                    obj->unk100 = obj->unkFE + (obj->unkFE * ((u32) func_80019668() & 0xFF) >> 10);
                } else {
                    obj->unkFA = 0;
                    obj->unk100 = obj->unkFC + (obj->unkFC * ((u32) func_80019668() & 0xFF) >> 10);
                }
            }
        }
    }
    switch (obj->unkFA) {
    case 4:
        obj->unk0.unk28.unk4.unk24.unk4 += (dt * obj->unkF4) >> 9;
        if (obj->unk0.unk28.unk4.unk24.unk4 -
                (func_80069A38(&obj->unk0.unk28.unk4.unk24) + ((s16) obj->unk0.unk28.unk44 << 4)) >
            obj->unk114 << 4) {
            obj->unkFA = 0;
        }
        d.unk0 = d.unk8 = 0;
        d.unk4 = 0x10000;
        goto orient;
    case 0:
        if (obj->unk0.unk16 != 0x25 &&
            (dx = (obj->unk0.unk28.unk4.unk24.unk0 - obj->unkD0.unk0) >> 8,
             dz = (obj->unk0.unk28.unk4.unk24.unk8 - obj->unkD0.unk8) >> 8,
             ABS(dx) > obj->unk10E || ABS(dz) > obj->unk10C)) {
            func_800320E4(obj);
            to = obj->unkDC;
            if (obj->unk0.unk16 != 0x25) {
                obj->unkFA = 1;
                obj->unk100 = (func_80019668() & 0x7FF) + 1200;
            }
        } else {
            actor = obj->unkC8;
            if (actor != NULL) {
                to = actor->unk28.unk4.unk24;
            } else {
                to = obj->unkDC;
                if (obj->unk0.unk16 != 0x25) {
                    obj->unkFA = 1;
                    obj->unk100 = MAX(1200, obj->unkFE);
                }
            }
        }
        break;
    case 1:
        to = obj->unkDC;
        break;
    case 3:
        if (func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0) + (obj->unk0.unk28.unk40 >> 1) >=
            obj->unk0.unk28.unk4.unk24.unk4) {
            if (obj->unk0.unk16 == 0x25) {
                s32 level = D_8009FA94->unk4C;

                obj->unk0.unk1C = obj->unk0.unk1E;
                obj->unk0.unk24 |= 0x35;
                obj->unk100 = (10 - level) * 150 + 600;
                if (obj->unk0.unk20 != 0 && !(obj->unk0.unk24 & 0x40000)) {
                    func_8003BA50(&obj->unk0, 0);
                }
                obj->unk0.unk1C = -1;
                func_8003B898(obj->unk0.unk20, &obj->unk0, NULL, (obj->unk0.unk19 >> 3) & 0x1E, 2);
                if (((UnkStruct_800357C0 *) obj)->unk134->unk48[0] == 0) {
                    ((UnkStruct_800357C0 *) obj)->unk134->unk48[0] = D_8009FAA4;
                }
                ((UnkStruct_800357C0 *) obj)->unk134->unk28[11]++;
                if (obj->unk0.unk8C != 0) {
                    UnkStruct_8002AD58 *by = func_8004D664(obj->unk0.unk8C & 0x3FFFFFFF);

                    if (by != NULL && D_8009FA58[0] != NULL &&
                        (by->unk14 & 0x3FFF) == D_8009FA58[0]->unk0.unk14) {
                        D_8009FA58[0]->unkAC->unk0[10]++;
                    }
                }
                if (obj->unk0.unk98 != NULL) {
                    func_80069D68(obj->unk0.unk98, 0, -1, &obj->unk0);
                }
            }
            obj->unkFA = 5;
        } else {
            func_8001ACA4(&obj->unkE8, &obj->unkDC, -PER_FRAME(0x400), &obj->unkE8);
            if (PER_FRAME(1)) {
                obj->unkE8.unk4 -= ((func_80019668() & 0xF) - 3) << 9;
            }
            func_8001ACA4(&obj->unkDC, &obj->unkE8, dt << 8, &obj->unkDC);
            func_8001ACA4(&obj->unk0.unk28.unk4.unk24, &obj->unkDC, dt << 8, &obj->unk0.unk28.unk4.unk24);
            d = obj->unk0.unk28.unk4.unk0.unk0[1];
            d.unk4 += 0x2000;
            obj->unk0.unk78 = obj->unkDC;
            func_8001A180(&obj->unk0.unk78);
            ORIENT(obj, &d);
        }
        return 0;
    case 5:
        if (obj->unk0.unk16 != 0x25) {
            obj->unk0.unk1C = -1;
        }
        return 0;
    }
    d.unk0 = to.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
    d.unk4 = to.unk4 - obj->unk0.unk28.unk4.unk24.unk4;
    d.unk8 = to.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
    dist = func_8001A750(&to, &obj->unk0.unk28.unk4.unk24);
    if (obj->unk0.unk16 != 0x25 && obj->unk116 > 0) {
        obj->unk116 -= dt;
    }
    if (dist >> 4 < obj->unk10A || obj->unk116 > 0) {
        d.unk0 = -d.unk0;
        d.unk4 = -d.unk4;
        d.unk8 = -d.unk8;
        if (obj->unk0.unk16 != 0x25 && obj->unk116 <= 0) {
            obj->unk116 = (func_80019668() & 0x7F) + 150;
        }
    }
    d.unk4 = 0;
    func_8001A644((VECTOR *) &d);
    t = (FRAME_LENGTH(dt) * obj->unkF8) >> 3;
    ground = func_80069A38(&obj->unk0.unk28.unk4.unk24) + ((s16) obj->unk0.unk28.unk44 << 4);
    func_8001AB78(t, &d);
    t = ground + (obj->unk114 << 4);
    HOLD_HEIGHT(rise, obj->unk0.unk28.unk4.unk24.unk4, t, ground + (obj->unk110 << 4), ground + (obj->unk112 << 4),
                obj->unk11C, obj->unk118);
    if (ABS(rise) > 0x200) {
        d.unk4 = rise;
    } else {
        d.unk4 = 0;
    }
#ifdef TARGET_PC
    lean0 = obj->unkE8;
    way = obj->unk0.unk78;
#endif
    func_8001A6F8(&d, &obj->unkE8);
    obj->unkE8.unk4 -= obj->unkE8.unk4 / 4;
#ifdef TARGET_PC
    obj->unkE8.unk0 = port_frame_ease(lean0.unk0, obj->unkE8.unk0, 3, 4);
    obj->unkE8.unk4 = port_frame_ease(lean0.unk4, obj->unkE8.unk4, 9, 16);
    obj->unkE8.unk8 = port_frame_ease(lean0.unk8, obj->unkE8.unk8, 3, 4);
#endif
    obj->unk0.unk78.unk0 += d.unk0;
    obj->unk0.unk78.unk4 += d.unk4;
    obj->unk0.unk78.unk8 += d.unk8;
    obj->unk0.unk78.unk4 -= obj->unk0.unk78.unk4 / 8;
    func_8001A644((VECTOR *) &obj->unk0.unk78);
    t = obj->unk0.unk78.unk4;
    if (t >= -0x8000) {
        if (t > 0x8000) {
            obj->unk0.unk78.unk4 = 0x8000;
        }
    } else {
        obj->unk0.unk78.unk4 = -0x8000;
    }
    func_8001A180(&obj->unk0.unk78);
#ifdef TARGET_PC
    port_frame_turn(&way, &obj->unk0.unk78, 7, 8);
#endif
    t = (dt * obj->unkF4) >> 8;
    lean = (0x10000 - ABS(obj->unk0.unk28.unk4.unk0.unk0[1].unk4)) * 2;
    lean -= lean / 16;
    t = (t * (0x200 - (lean >> 8))) >> 9;
    obj->unk0.unk28.unk4.unk24.unk0 += MUL_FIXED16(t, obj->unk0.unk78.unk0);
    obj->unk0.unk28.unk4.unk24.unk4 += MUL_FIXED16(t, obj->unk0.unk78.unk4);
    obj->unk0.unk28.unk4.unk24.unk8 += MUL_FIXED16(t, obj->unk0.unk78.unk8);
    if (obj->unk0.unk28.unk4.unk24.unk4 < ground) {
        obj->unk0.unk28.unk4.unk24.unk4 = ground;
    }
    if ((obj->unk0.unk16 == 0x25 || obj->unkFA == 0) && obj->unkA0.unk0 != NULL) {
        func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 1);
    }
    d = obj->unkE8;
    d.unk4 += 0x2000;
orient:
    ORIENT(obj, &d);
    return 0;
}

s32 func_80032F3C(s32 msg, UnkStruct_80032F3C *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
    case 1:
        return SIZES_OF(UnkStruct_80032F3C);
    case 2:
        return func_80032180(msg, obj, (UnkStruct_8003AA94 *) arg2, arg3);
    case 6:
        return func_800324E0(msg, obj, arg2);
    case 4:
        if (obj->unkFA != 5) {
            if (obj->unkFA != 3) {
                if (obj->unk0.unk16 == 0x25 || (func_80019668() & 0xF) < 10U) {
                    obj->unkFA = 3;
                    obj->unkDC = obj->unk0.unk78;
                    func_8001AB78(obj->unkF4, &obj->unkDC);
                    obj->unkE8.unk0 = (func_80019668() & 0xFFF) - 0x800;
                    obj->unkE8.unk4 = (func_80019668() & 0xFFF) - 0x800;
                    obj->unkE8.unk8 = (func_80019668() & 0xFFF) - 0x800;
                } else if (obj->unk0.unk16 == 0x25) {
                    obj->unkFA = 5;
                } else {
                    break;
                }
            }
            return 0;
        }
        break;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

void func_800330E8(UnkStruct_800357C0 *obj) {
    switch (obj->unk134->unk1A) {
    case 2:
        obj->unk0.unkDC = obj->unk134->unkC;
        break;
    case 1:
        obj->unk0.unkDC = obj->unk134->unk0;
        D_8009FA94->unkE0 = 1;
        break;
    case 0:
        obj->unk0.unkDC.unk0 = obj->unk134->unkC.unk0 + ((obj->unk134->unk0.unk0 - obj->unk134->unkC.unk0) >> 1);
        obj->unk0.unkDC.unk4 = obj->unk134->unkC.unk4 + ((obj->unk134->unk0.unk4 - obj->unk134->unkC.unk4) >> 1);
        obj->unk0.unkDC.unk8 = obj->unk134->unkC.unk8 + ((obj->unk134->unk0.unk8 - obj->unk134->unkC.unk8) >> 1);
        break;
    }
}

/* D_8009FA94 as words (5A31C's texts reach it so too). */
#define VARS ((UnkStruct_80069D68 *) D_8009FA94)

s32 func_800331CC(s32 msg, UnkStruct_800357C0 *obj, UnkStruct_8003AA94 *arg2, s32 arg3) {
    UnkStruct_800331CC *def;
    s32 i;
    s32 n;

    D_8009FA94->unkE0 = 0;
    if (D_8009FA94->unk4C < 0) {
        D_8009FA94->unk4C = 0;
    }
    if (D_8009FA94->unk4C > 9) {
        D_8009FA94->unk4C = 9;
    }
    def = (UnkStruct_800331CC *) arg2->unk8.unk0;
    def->unk0.unk24.unk2 |= 0x20;
    def->unk0.unk24.unk2 &= ~7;
    if (D_8009FA94->unk4C > 0) {
        def->unk0.unk24.unk2 |= 2;
    } else {
        def->unk0.unk24.unk2 |= 6;
    }
    func_80032180(msg, &obj->unk0, arg2, arg3);
    obj->unk134 = ALLOC(UnkStruct_80047F30, 2);
    def->unk58.unk2 |= 0x20;
    def->unk58.unk2 &= ~7;
    if (D_8009FA94->unk4C < 3) {
        def->unk58.unk2 |= 6;
    } else if (D_8009FA94->unk4C < 7) {
        def->unk58.unk2 |= 2;
    }
    func_80060668(&def->unk58, &obj->unk134->unk50);
    func_80060668(&def->unk68, &obj->unk134->unk78);
    if (D_8009FA94->unk4C < 3) {
        obj->unk0.unkF4 -= (3 - D_8009FA94->unk4C) << 11;
    } else {
        obj->unk0.unkF4 += (D_8009FA94->unk4C - 3) * 0x420;
    }
    obj->unk134->unk24 = obj->unk0.unkF4;
    obj->unk134->unk20 = obj->unk0.unkF8;
    if (D_8009FA94->unk4C < 6) {
        obj->unk0.unk0.unk1E -= ((7 - D_8009FA94->unk4C) >> 1) * (obj->unk0.unk0.unk1E >> 2);
        obj->unk0.unk0.unk1C = obj->unk0.unk0.unk1E;
    }
    if (D_8009FA94->unk4C > 7) {
        obj->unk0.unk0.unk1E += (D_8009FA94->unk4C - 7) * (obj->unk0.unk0.unk1E >> 3);
        obj->unk0.unk0.unk1C = obj->unk0.unk0.unk1E;
    }
    obj->unk134->unk1E = (obj->unk0.unk0.unk1E >> 1) - (func_80019668() & 0x3F);
    obj->unk134->unk1B = def->unk54;
    obj->unk134->unk1D = obj->unk0.unkFA;
    obj->unk134->unk1A = 2;
    D_8009FA94->unk9C = 2;
    obj->unk134->unk18 = 0;
    obj->unk0.unkA0.unk6 = obj->unk134->unk50.unk6 = obj->unk134->unk78.unk6 = 4;
    obj->unk0.unkA0.unk8 = obj->unk134->unk50.unk8 = obj->unk134->unk78.unk8 = obj->unk134->unk1B;
    obj->unk134->unk1C = func_80019668() & 1;
    for (i = 3; i >= 0; i--) {
        D_8009FA94->unkA0[i] = 0;
    }
    for (i = 0x2C; i < 0x38; i++) {
        VARS->unk1[i] = 0;
    }
    if (D_8009FA94->unk4C > 0) {
        s32 r = (func_80019668() & 3) + 9;

        n = r - D_8009FA94->unk4C;
        if (n > 10) {
            n = 10;
        }
        D_8009FA94->unk6C[1][0] = D_8009FA94->unkB0[0][0] = n;
        if (n < 10) {
            D_8009FA94->unk6C[1][1] = D_8009FA94->unkB0[0][1] = 10 - n;
        }
    } else {
        D_8009FA94->unk6C[1][0] = D_8009FA94->unkB0[0][0] = 0;
        D_8009FA94->unk6C[1][1] = D_8009FA94->unkB0[0][1] = 0;
    }
    D_8009FA94->unk64[1] = 0;
    obj->unk134->unkC = obj->unk0.unk0.unk28.unk4.unk24;
    obj->unk134->unk0 = D_8009FA58[0]->unk0.unk28.unk4.unk24;
    func_800330E8(obj);
    for (i = 0; i < 0x10; i++) {
        obj->unk134->unk28[i] = 0;
    }
    obj->unk134->unk48[0] = 0;
    obj->unk134->unk48[1] = 0;
    D_8009F9EC = obj;
    func_8005A09C(&obj->unk134->unkA0);
    func_8005A0C4(&obj->unk134->unkA0, obj->unk0.unk0.unk1C, obj->unk0.unk0.unk1E);
    return 0;
}

void func_80033608(UnkStruct_800357C0 *obj, UnkStruct_8002AD58 *actor) {
    if (actor != NULL) {
        if (obj->unk0.unkA0.unk18 != actor) {
            obj->unk0.unkA0.unk18 = obj->unk134->unk50.unk18 = obj->unk134->unk78.unk18 = actor;
            obj->unk0.unkA0.unk1C = obj->unk134->unk50.unk1C = obj->unk134->unk78.unk1C = actor->unk8;
        }
    } else {
        obj->unk0.unkA0.unk16 = obj->unk134->unk50.unk16 = obj->unk134->unk78.unk16 = obj->unk0.unkA0.unk14;
        if (obj->unk0.unkA0.unk6 != 4) {
            obj->unk0.unkA0.unk6 = obj->unk134->unk50.unk6 = obj->unk134->unk78.unk6 = 4;
            obj->unk0.unkA0.unk8 = obj->unk134->unk50.unk8 = obj->unk134->unk78.unk8 = obj->unk134->unk1B;
        }
    }
}

void func_800336A8(UnkStruct_800357C0 *obj, UnkStruct_8002AD58 *actor) {
    if (actor != NULL) {
        if (obj->unk0.unkC8 != actor) {
            obj->unk0.unkC8 = actor;
            obj->unk0.unkCC = actor->unk8;
        }
        obj->unk0.unkFA = 0;
    }
}

/* The opponent thinks: what it does (unk1A), what it goes for and shoots
   at, and what it orders, from the actors near where it starts (`home`),
   near itself (`me`) and near where the player starts (`start`). */
void func_800336DC(UnkStruct_800357C0 *obj) {
    s32 taken;
    s32 home5Dist;
    s32 home1CDist;
    s32 me5Dist;
    s32 me1CDist;
    s32 start5Dist;
    s32 start1CDist;
    s32 home9Dist;
    s32 homeA9Dist;
    s32 me9Dist;
    s32 meA9Dist;
    s32 startA9Dist;
    s32 its24Dist;
    s32 other24Dist;
    s32 playerDist;
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 *me5;
    UnkStruct_8002AD58 *start5;
    UnkStruct_8002AD58 *me1C;
    UnkStruct_8002AD58 *start1C;
    UnkStruct_8002AD58 *startA9;
    UnkStruct_8002AD58 *its24;
    UnkStruct_8002AD58 *other24;
    UnkStruct_8002AD58 *home5;
    UnkStruct_8002AD58 *home1C;
    UnkStruct_8002AD58 *home9;
    UnkStruct_8002AD58 *homeA9;
    UnkStruct_8002AD58 *me9;
    UnkStruct_8002AD58 *meA9;
    UnkStruct_8002AD58 *player;
    s32 home8;
    s32 started;
    s32 dist;
    s32 x;
    s32 z;
    s32 mode;
    s32 far;
    s32 d;
    s32 dz;
    s32 min;
    s32 i;
    s32 n;
    s32 most;
    s32 place;

    home8 = 0;
    started = 0;
    home5 = NULL;
    home1C = NULL;
    meA9 = NULL;
    me9 = NULL;
    homeA9 = NULL;
    home9 = NULL;
    player = NULL;
    start5 = NULL;
    me5 = NULL;
    start1C = NULL;
    me1C = NULL;
    startA9 = NULL;
    other24 = NULL;
    its24 = NULL;
    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 == 0) {
            continue;
        }
        switch (actor->unk16) {
        case 1:
        case 5:
        case 6:
        case 8:
        case 9:
        case 0x1C:
        case 0x24:
            if (actor->unk18 == obj->unk134->unk1B || (actor->unk16 == 0x24 && actor->unk18 != obj->unk0.unk0.unk18) ||
                actor->unk16 == 8) {
                if (actor->unk16 == 0x1C || actor->unk16 == 5 || actor->unk16 == 9 || actor->unk16 == 8) {
                    GROUND_DIST(d, d, dz, min, actor->unk28.unk4.unk24, obj->unk134->unkC);
                    switch (actor->unk16) {
                    case 0x1C:
                        if (d <= 0x90000) {
                            if (home1C == NULL || d < home1CDist) {
                                home1C = actor;
                                home1CDist = d;
                            }
                        }
                        break;
                    case 5:
                        if (d <= 0x80000) {
                            if (home5 == NULL || d < home5Dist) {
                                home5 = actor;
                                home5Dist = d;
                            }
                        }
                        break;
                    case 9:
                        if (actor->unk19 >= 10) {
                            if (homeA9 == NULL || d < homeA9Dist) {
                                homeA9 = actor;
                                homeA9Dist = d;
                            }
                        } else {
                            if (home9 == NULL || d < home9Dist) {
                                home9 = actor;
                                home9Dist = d;
                            }
                        }
                        break;
                    case 8:
                        if (actor->unk18 == obj->unk0.unk0.unk18 && d < 0x200000) {
                            home8++;
                        }
                        break;
                    }
                }
                GROUND_DIST(d, d, dz, min, actor->unk28.unk4.unk24, obj->unk0.unk0.unk28.unk4.unk24);
                d += (9 - D_8009FA94->unk4C) << 12;
                switch (actor->unk16) {
                case 1:
                    if ((player == NULL || d < playerDist) && ((UnkStruct_80047088 *) actor)->unkAC->unk324 <= 0 &&
                        ((UnkStruct_80047088 *) actor)->unkAC->unk326 <= 0) {
                        player = actor;
                        playerDist = d;
                    }
                    break;
                case 0x1C:
                    if (me1C == NULL || d < me1CDist) {
                        me1C = actor;
                        me1CDist = d;
                    }
                    break;
                case 5:
                    if (me5 == NULL || d < me5Dist) {
                        me5 = actor;
                        me5Dist = d;
                    }
                    break;
                case 9:
                    if (actor->unk19 >= 10) {
                        if (meA9 == NULL || d < meA9Dist) {
                            meA9 = actor;
                            meA9Dist = d;
                        }
                    } else {
                        if (me9 == NULL || d < me9Dist) {
                            me9 = actor;
                            me9Dist = d;
                        }
                    }
                    break;
                default:
                    if (actor->unk16 == 0x24) {
                        if (actor->unk18 == obj->unk134->unk1B) {
                            if (its24 == NULL || d < its24Dist) {
                                its24 = actor;
                                its24Dist = d;
                            }
                        } else if (actor->unk18 != obj->unk0.unk0.unk18) {
                            other24Dist += (u32) func_80019668() & 0x3FFF;
                            if (other24 == NULL || d < other24Dist) {
                                other24 = actor;
                                other24Dist = d;
                            }
                        }
                    }
                    break;
                }
            } else if (actor->unk18 == obj->unk0.unk0.unk18) {
                GROUND_DIST(d, d, dz, min, actor->unk28.unk4.unk24, obj->unk134->unk0);
                switch (actor->unk16) {
                case 5:
                    if (d <= 0x68000) {
                        if (start5 == NULL || d < start5Dist) {
                            started++;
                            start5 = actor;
                            start5Dist = d;
                        }
                    }
                    break;
                case 0x1C:
                    if (d <= 0x78000) {
                        if (start1C == NULL || d < start1CDist) {
                            started += 10;
                            start1C = actor;
                            start1CDist = d;
                        }
                    }
                    break;
                case 9:
                    if (actor->unk19 >= 10) {
                        if (startA9 == NULL || d < startA9Dist) {
                            startA9 = actor;
                            startA9Dist = d;
                        }
                    }
                    break;
                }
            }
            break;
        }
    }
    mode = obj->unk134->unk1A;
    if (obj->unk134->unk1A != 2 &&
        (home1C != NULL || home5 != NULL || (home8 < 10 && obj->unk134->unk1A != 1))) {
        obj->unk134->unk1A = 2;
        D_8009FA94->unk9C = 2;
    }
    if (obj->unk134->unk1A == 2) {
        if (home1C != NULL) {
            if (home5 != NULL && home5Dist < home1CDist) {
                goto toHome5;
            }
            if (obj->unk0.unkC8 != home1C || obj->unk0.unkA0.unk18 != home1C) {
                if (obj->unk0.unkA0.unk18 != home1C) {
                    ACTORS_DIST(dist, x, z, home1C, &obj->unk0.unk0);
                    if (dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, home1C);
                    }
                }
                if (obj->unk0.unkC8 != home1C) {
                    func_800336A8(obj, home1C);
                }
            }
        } else if (home5 != NULL) {
        toHome5:
            if (obj->unk0.unkC8 != home5 || obj->unk0.unkA0.unk18 != home5) {
                if (obj->unk0.unkA0.unk18 != home5) {
                    ACTORS_DIST(dist, x, z, home5, &obj->unk0.unk0);
                    if (dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, home5);
                    }
                }
                if (obj->unk0.unkC8 != home5) {
                    func_800336A8(obj, home5);
                }
            }
        } else if (home8 < 10) {
            if (obj->unk0.unkC8 != &D_8009FA58[0]->unk0) {
                func_800336A8(obj, &D_8009FA58[0]->unk0);
            }
        } else {
            obj->unk134->unk1A = 0;
            D_8009FA94->unk9C = 0;
        }
    }
    if (obj->unk134->unk1A != 2) {
        if (obj->unk134->unk1A != 1 && started >= 2) {
            obj->unk134->unk1A = 1;
            D_8009FA94->unk9C = 1;
        }
        if (obj->unk134->unk1A == 1) {
            if (start1C != NULL && start1CDist < 0x78000) {
                if (obj->unk0.unkC8 != start1C) {
                    if (obj->unk0.unkA0.unk18 == NULL && other24 != NULL && other24Dist < 0x10000) {
                        if (obj->unk0.unkC8 != other24) {
                            func_800336A8(obj, other24);
                        }
                    } else {
                        func_800336A8(obj, start1C);
                    }
                }
            } else if (start5 != NULL && start5Dist < 0x68000) {
                if (obj->unk0.unkC8 != start5) {
                    func_80033608(obj, NULL);
                    func_800336A8(obj, start5);
                }
            } else {
                obj->unk134->unk1A = 0;
                D_8009FA94->unk9C = 0;
            }
        }
    }
    if (obj->unk134->unk1A == 0) {
        if (player != NULL && playerDist < 0x50000 && player->unk1C < player->unk1E >> 2) {
            if (obj->unk0.unkC8 != player || obj->unk0.unkA0.unk18 != player) {
                if (obj->unk0.unkA0.unk18 != player) {
                    ACTORS_DIST(dist, x, z, player, &obj->unk0.unk0);
                    if (dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, player);
                    }
                }
                if (obj->unk0.unkC8 != player) {
                    func_800336A8(obj, player);
                    D_8009FA94->unkE0 = 3;
                }
            }
        } else if (me1C != NULL && me1CDist < 0x50000) {
            if (obj->unk0.unkC8 != me1C || obj->unk0.unkA0.unk18 != me1C) {
                if (obj->unk0.unkA0.unk18 != me1C) {
                    ACTORS_DIST(dist, x, z, me1C, &obj->unk0.unk0);
                    if (dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, me1C);
                    }
                }
                if (obj->unk0.unkC8 != me1C) {
                    func_800336A8(obj, me1C);
                }
            }
        } else if (me5 != NULL && me5Dist < 0x40000) {
            if (obj->unk0.unkC8 != me5 || obj->unk0.unkA0.unk18 != me5) {
                if (obj->unk0.unkA0.unk18 != me5) {
                    ACTORS_DIST(dist, x, z, me5, &obj->unk0.unk0);
                    if (dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, me5);
                    }
                }
                if (obj->unk0.unkC8 != me5) {
                    func_800336A8(obj, me5);
                }
            }
        } else if (other24 != NULL && other24Dist < 0x60000) {
        toOther24:
            if (obj->unk0.unkC8 != other24) {
                func_800336A8(obj, other24);
            }
        } else if (me9 != NULL && me9Dist < 0x30000) {
            if (obj->unk0.unkC8 != me9 || obj->unk0.unkA0.unk18 != me9) {
                if (obj->unk0.unkA0.unk18 != me9) {
                    ACTORS_DIST(dist, x, z, me9, &obj->unk0.unk0);
                    if (dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, me9);
                    }
                }
                if (obj->unk0.unkC8 != me9) {
                    func_800336A8(obj, me9);
                }
            }
        } else if (its24 != NULL && its24Dist < 0x50000) {
        toIts24:
            if (obj->unk0.unkC8 != its24) {
                func_800336A8(obj, its24);
            }
        } else if (meA9 != NULL && meA9Dist < 0x30000) {
            if (obj->unk0.unkC8 != meA9 || obj->unk0.unkA0.unk18 != meA9) {
                if (obj->unk0.unkA0.unk18 != meA9) {
                    ACTORS_DIST(dist, x, z, meA9, &obj->unk0.unk0);
                    if (meA9Dist < obj->unk0.unkA0.unkA << 4) {
                        func_80033608(obj, meA9);
                    }
                }
                if (obj->unk0.unkC8 != meA9) {
                    func_800336A8(obj, meA9);
                }
            }
        } else if (other24 != NULL) {
            goto toOther24;
        } else if (its24 != NULL) {
            goto toIts24;
        } else if (obj->unk0.unkFA != 1) {
            obj->unk0.unkFA = 1;
            func_800330E8(obj);
        }
        if (player != NULL && obj->unk0.unkA0.unk18 != player &&
            (obj->unk0.unkA0.unk18 == NULL || (obj->unk0.unkA0.unk18 != me1C && obj->unk0.unkA0.unk18 != me5))) {
            ACTORS_DIST(dist, x, z, player, &obj->unk0.unk0);
            if (dist < obj->unk0.unkA0.unkA << 4) {
                func_80033608(obj, player);
                D_8009FA94->unkE0 = 2;
            }
        }
    }
    if (mode != obj->unk134->unk1A) {
        func_800330E8(obj);
    }
    if (obj->unk0.unkA0.unk18 == NULL && obj->unk0.unkA0.unk6 != 4) {
        func_80033608(obj, NULL);
    }
    if (obj->unk134->unk1A == 2) {
        if (D_8009FA94->unk4C >= 9 &&
            ((home1C != NULL && home1CDist < 0x24000) || (home5 != NULL && home5Dist < 0x20000)) &&
            D_8009FA94->unk6C[1][0] < 20 && D_8009FA94->unk64[1] > 0) {
            D_8009FA94->unkB0[0][0]++;
            D_8009FA94->unk64[1]--;
            D_8009FA94->unk6C[1][0]++;
        }
        GROUND_DIST(far, d, dz, min, obj->unk0.unk0.unk28.unk4.unk24, obj->unk134->unkC);
        far -= D_8009FA94->unk4C << 16;
        if (D_8009FA94->unk6C[1][1] < (D_8009FA94->unk4C >> 2) + 4) {
            if (far < 0x80000) {
                s32 r = (func_80019668() & 3) + 4;

                n = (D_8009FA94->unk4C >> 2) + r;
                most = 20 - D_8009FA94->unk6C[1][1];
                if (most < n) {
                    n = most;
                }
                most = D_8009FA94->unk64[1];
                if (most < n) {
                    n = most;
                }
                n -= (2 - (D_8009FA94->unk4C >> 2)) * 2;
                if (n > 0) {
                    D_8009FA94->unkB0[0][1] += n;
                    D_8009FA94->unk64[1] -= n;
                    D_8009FA94->unk6C[1][1] += n;
                }
            }
            if (far < 0x80000 || D_8009FA94->unk6C[1][1] < 10) {
                for (i = 2; i < 4; i++) {
                    if (D_8009FA94->unkA0[i] == obj->unk0.unk0.unk18) {
                        n = func_80019668() & 3;
                        most = 20 - D_8009FA94->unk6C[1][1];
                        if (most < n) {
                            n = most;
                        }
                        most = D_8009FA94->unk64[1];
                        most -= 5;
                        if (most < n * 2) {
                            n = most / 2;
                        }
                        if (n > 0) {
                            (&D_8009FA94->unkC0[1])[i * 2] += n;
                            D_8009FA94->unk64[1] -= n * 2;
                            D_8009FA94->unk6C[1][1] += n;
                        }
                    }
                }
            }
        }
        if (far < 0x80000 && startA9 == NULL && D_8009FA94->unk64[1] > ((u32) func_80019668() & 7) + 65) {
            D_8009FA94->unk64[1] -= 50;
            D_8009FA94->unkB0[1][1]++;
        }
    } else {
        taken = 0;
        for (i = 0; i < 4; i++) {
            place = obj->unk134->unk1C == 1 ? D_8009AC54[i] : D_8009AC50[i];
            if (D_8009FA94->unkA0[place] == 0) {
                if (D_8009FA94->unk64[1] >= 30) {
                    if (D_8009FA94->unk84[1] == 0) {
                        D_8009F9EC->unk134->unk48[1] = D_8009FAA4;
                    }
                    D_8009FA94->unkA0[place] = obj->unk0.unk0.unk18;
                    D_8009FA94->unk64[1] -= 30;
                    if (D_8009FA94->unk64[1] < 30) {
                        break;
                    }
                } else {
                    taken++;
                }
            }
        }
    }
    if (obj->unk134->unk1A == 1) {
        for (i = 0; i < 2; i++) {
            if (D_8009FA94->unkA0[i] == obj->unk0.unk0.unk18) {
                s32 r = (func_80019668() & 7) + 5;

                n = r + (D_8009FA94->unk4C >> 2);
                most = 20 - D_8009FA94->unk6C[1][0];
                if (most < n) {
                    n = most;
                }
                if (n >= 7 && D_8009FA94->unk64[1] >= n * 2) {
                    D_8009FA94->unkC0[i * 2] += n;
                    D_8009FA94->unk64[1] -= n * 2;
                    D_8009FA94->unk6C[1][0] += n;
                }
            }
        }
        if (D_8009FA94->unk6C[1][0] >= 12) {
            for (i = 0; i < 2; i++) {
                if (D_8009FA94->unkA0[i] == obj->unk0.unk0.unk18) {
                    s32 r = (func_80019668() & 3) + 2;

                    n = r + (D_8009FA94->unk4C >> 2);
                    most = 20 - D_8009FA94->unk6C[1][1];
                    if (most < n) {
                        n = most;
                    }
                    if (n >= 4 && D_8009FA94->unk64[1] >= n * 2) {
                        (&D_8009FA94->unkC0[1])[i * 2] += n;
                        D_8009FA94->unk64[1] -= n * 2;
                        D_8009FA94->unk6C[1][1] += n;
                    }
                }
            }
        }
    }
    if (obj->unk134->unk1A == 0) {
        if (start1C == NULL && D_8009FA94->unk64[1] >= 50) {
            D_8009FA94->unk64[1] -= 50;
            D_8009FA94->unkB0[1][0]++;
        }
        if (((obj->unk134->unk1C == 1 && D_8009FA94->unk4C < 8) || (obj->unk134->unk1C == 0 && D_8009FA94->unk4C < 6) ||
             (taken <= 0 && obj->unk134->unk28[5] > obj->unk134->unk28[4])) &&
            D_8009FA94->unk4C + 6 <= 20 - D_8009FA94->unk6C[1][0]) {
            for (i = 0; i < 2; i++) {
                if (D_8009FA94->unkA0[i] == obj->unk0.unk0.unk18) {
                    s32 r;

                    n = (func_80019668() & 7) + D_8009FA94->unk4C;
                    r = n + 4;
                    n = r + (D_8009FA94->unk4C >> 2);
                    most = 20 - D_8009FA94->unk6C[1][0];
                    if (most < n) {
                        n = most;
                    }
                    if (n >= D_8009FA94->unk4C + 6 && D_8009FA94->unk64[1] >= n * 2) {
                        D_8009FA94->unkC0[i * 2] += n;
                        D_8009FA94->unk64[1] -= n * 2;
                        D_8009FA94->unk6C[1][0] += n;
                    }
                }
            }
            if (((D_8009FA94->unk84[1] == 0 && D_8009FA94->unk4C < 5) ||
                 (D_8009FA94->unkA0[0] == obj->unk134->unk1B && D_8009FA94->unkA0[1] == D_8009FA94->unkA0[0])) &&
                D_8009FA94->unk6C[1][0] < 2) {
                s32 r = (func_80019668() & 3) + 6;

                n = D_8009FA94->unk4C + r;
                if (D_8009FA94->unk84[0] == 4) {
                    n += 6;
                }
                most = 20 - D_8009FA94->unk6C[1][0];
                if (most < n) {
                    n = most;
                }
                if (n >= D_8009FA94->unk4C + 6 && D_8009FA94->unk64[1] >= n) {
                    D_8009FA94->unkB0[0][0] += n;
                    D_8009FA94->unk64[1] -= n;
                    D_8009FA94->unk6C[1][0] += n;
                }
            }
        }
        if (obj->unk134->unk1C == 0 && D_8009FA94->unk6C[1][1] <= 0) {
            s32 r = (func_80019668() & 1) + 1;

            most = 20 - D_8009FA94->unk6C[1][1];
            if (most < r) {
                r = most;
            }
            most = D_8009FA94->unk64[1];
            if (most < r) {
                r = most;
            }
            if (r > 0) {
                D_8009FA94->unkB0[0][1] += r;
                D_8009FA94->unk64[1] -= r;
                D_8009FA94->unk6C[1][1] += r;
            }
        }
    }
}

UnkStruct_8003015C *func_80035184(UnkStruct_800357C0 *obj, s32 *dist) {
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 *found;
    s32 best;
    s32 dx;
    s32 dz;
    s32 min;

    found = NULL;
    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 != 0 && actor->unk16 == 0x10 && ((UnkStruct_8003015C *) actor)->unkC8 & 0x20000) {
            GROUND_DIST(dx, dx, dz, min, obj->unk0.unk0.unk28.unk4.unk24, actor->unk28.unk4.unk24);
            if (found == NULL || dx < best) {
                found = actor;
                best = dx;
            }
        }
    }
    if (found != NULL) {
        *dist = best;
    }
    return (UnkStruct_8003015C *) found;
}

void func_8003526C(UnkStruct_800357C0 *obj) {
    s32 old;

    old = obj->unk0.unk0.unk1C;
    obj->unk0.unk0.unk1C = obj->unk0.unk0.unk1E;
    if (obj->unk0.unk0.unk20 != 0 && !(obj->unk0.unk0.unk24 & 0x40000)) {
        func_8003BA50(&obj->unk0.unk0, old);
    }
    obj->unk134->unk1E = (obj->unk0.unk0.unk1E >> 1) - (func_80019668() & 0x3F);
    obj->unk0.unkFA = 0;
    func_800330E8(obj);
    obj->unk134->unk18 = 0;
    obj->unk0.unkF4 = obj->unk134->unk24;
    obj->unk0.unkF8 = obj->unk134->unk20;
    D_8009FA94->unkE0 = 4;
}

void func_8003532C(s32 msg, UnkStruct_800357C0 *obj, s32 dt) {
    UnkStruct_8003015C *actor;
    s32 near;
    s32 limit;
    s32 d;
    s32 dz;
    s32 min;
    s32 wait;

    obj->unk134->unkA0.unk4 = obj->unk0.unk0.unk1C;
    switch (obj->unk134->unk1A) {
    case 1:
    case 2:
        limit = obj->unk134->unk1E >> 1;
        break;
    default:
        limit = obj->unk134->unk1E;
        break;
    }
    if (obj->unk0.unk0.unk1C < limit) {
        GROUND_DIST(d, d, dz, limit, obj->unk0.unk0.unk28.unk4.unk24, obj->unk134->unkC);
        if (d < 0x4000) {
            func_8003526C(obj);
        } else if (obj->unk0.unkFA == 0) {
            obj->unk0.unkDC = obj->unk134->unkC;
            obj->unk0.unkFA = 1;
            obj->unk0.unkF4 += obj->unk0.unkF4 >> (4 - (D_8009FA94->unk4C >> 2));
            func_80033608(obj, NULL);
            goto end;
        } else if (obj->unk0.unkFA == 1) {
            actor = func_80035184(obj, &near);
            if (actor != NULL) {
                if (near < 0x14000 && obj->unk0.unkF8 == obj->unk134->unk20) {
                    obj->unk0.unkF8 = obj->unk134->unk20 << 2;
                }
                if (near < 0x1000) {
                    if (actor->unkC8 & 0x2000000) {
                        func_8004D958(&actor->unk0);
                    }
                    func_8003526C(obj);
                } else if (near < d) {
                    obj->unk0.unkDC = actor->unk0.unk28.unk4.unk24;
                    goto end;
                }
            } else {
                if (d < 0x14000 && obj->unk0.unkF8 == obj->unk134->unk20) {
                    obj->unk0.unkF8 = obj->unk134->unk20 << 2;
                }
                obj->unk0.unkDC = obj->unk134->unkC;
                goto end;
            }
        }
    }
    obj->unk134->unk18 -= dt;
    if (obj->unk134->unk18 < 0) {
        wait = (9 - D_8009FA94->unk4C) * 80 + 0x80;
        if (obj->unk134->unk1A != 2) {
            wait += func_80019668() & 0xFF;
        } else {
            wait -= func_80019668() & 0x1F;
        }
        obj->unk134->unk18 = wait;
        func_800336DC(obj);
    }
end:
    func_80060238(&obj->unk134->unk50, dt, &obj->unk0.unk0, NULL, 1);
    func_80060238(&obj->unk134->unk78, dt, &obj->unk0.unk0, NULL, 1);
    func_800324E0(msg, &obj->unk0, dt);
}

void func_80035698(UnkStruct_800357C0 *obj) {
    s32 facing[2]; /* a sine and a cosine */

    obj->unk0.unk0.unk1C = obj->unk0.unk0.unk1E;
    obj->unk134->unk1E = (obj->unk0.unk0.unk1E >> 1) - (func_80019668() & 0x3F);
    obj->unk0.unk0.unk19 &= 0xF;
    obj->unk0.unkF4 = obj->unk134->unk24;
    obj->unk0.unkF8 = obj->unk134->unk20;
    obj->unk0.unk0.unk24 &= ~0x2000035;
    obj->unk0.unkFA = 4;
    obj->unk134->unk18 = 0;
    func_80033608(obj, NULL);
    obj->unk134->unk1A = 0;
    func_800330E8(obj);
    func_8001846C(func_80019668() & 0xFFF, &facing[0], &facing[1]);
    obj->unk0.unk0.unk78.unk0 = facing[0];
    obj->unk0.unk0.unk78.unk8 = facing[1];
    obj->unk0.unk0.unk78.unk4 = 0;
    obj->unk0.unkE8.unk0 = obj->unk0.unkE8.unk8 = obj->unk0.unkE8.unk4 = 0;
    obj->unk0.unk0.unk28.unk4.unk24 = obj->unk0.unkD0;
    func_800193F8(&obj->unk0.unk0.unk78, &obj->unk0.unk0.unk28.unk4.unk0);
    obj->unk0.unkFA = obj->unk134->unk1D;
    D_8009FA94->unkE0 = 9;
}

s32 func_800357C0(s32 msg, UnkStruct_800357C0 *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
    case 1:
        return SIZES_OF(UnkStruct_800357C0);
    case 2:
        return func_800331CC(msg, obj, (UnkStruct_8003AA94 *) arg2, arg3);
    case 6:
        if (obj->unk0.unkFA != 5) {
            func_8003532C(msg, obj, arg2);
        }
        return 0;
    case 4:
        if (obj->unk0.unkFA == 5) {
            obj->unk0.unk100 -= D_8009F9FC;
            if (obj->unk0.unk100 <= 0) {
                func_80035698(obj);
            }
            return 0;
        }
        break;
    case 9:
        if (((UnkStruct_800410BC *) arg2)->unk8 != NULL &&
            ((UnkStruct_800410BC *) arg2)->unk8->unk14 == D_8009FA58[0]->unk0.unk14) {
            D_8009FA94->unkE0 = 5;
        }
        break;
    case 14:
        if (arg2 != 0 && D_8009FA58[0]->unk0.unk14 == ((UnkStruct_8003C9FC *) arg2)->unk0) {
            D_8009FA94->unkE0 = 5;
        }
        break;
    case 11:
        if (arg2 != 0 && ((UnkStruct_8002AD58 *) arg2)->unk14 == D_8009FA58[0]->unk0.unk14) {
            D_8009FA94->unkE0 = 5;
        }
        break;
    }
    return func_80032F3C(msg, &obj->unk0, arg2, arg3);
}

void func_80035904(UnkStruct_80036624 *obj, UnkStruct_8003AA94 *arg1, s32 arg2) {
    UnkStruct_8005E47C *def;

    func_8002AD58(2, &obj->unk0, (uintptr_t) arg1, arg2);
    def = (UnkStruct_8005E47C *) arg1->unk8.unk0;
    func_80013BD8(&obj->unk0.unk28, (UnkStruct_8003CDAC *) def->unk24, 0);
    obj->unkDC = def->unk4D;
    obj->unkDD = def->unk50;
    obj->unkD8 = def->unk4E;
    obj->unk0.unk20 = def->unk4C;
    obj->unk0.unk24 |= 0x40000;
    if (obj->unk0.unk28.unk0 != NULL && obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkE8, 1, 0);
    }
    obj->unkE0 = def->unk30;
    obj->unk0.unk28.unk4B = def->unk51;
    obj->unkD6 = func_80019668() & 0xFFF;
    obj->unkA0 = obj->unk0.unk28.unk4.unk24.unk0 >> 8;
    obj->unkA2 = obj->unk0.unk28.unk4.unk24.unk4 >> 8;
    obj->unkA4 = obj->unk0.unk28.unk4.unk24.unk8 >> 8;
    obj->unkA8 = obj->unk0.unk28.unk4.unk24;
    obj->unk0.unk28.unk34 = obj->unk0.unk28.unk4.unk24;
    obj->unk0.unk84 = def->unk2C;
    obj->unkD4 = def->unk48;
    obj->unkD2 = def->unk4A;
    obj->unkB4.unk0 = 0;
    obj->unkB4.unk4 = 0x10000;
    obj->unkB4.unk8 = 0;
    if (obj->unkDC == 0x15) {
        obj->unk0.unk1C = (s16) def->unk0.unk1A * 2;
    }
    obj->unk0.unk1A = def->unk0.unk1A;
    obj->unk0.unk21 = def->unk40;
    obj->unkC4 = def->unk34;
    obj->unkE4 = def->unk54;
    if (obj->unkC4 != NULL) {
        obj->unkC0 = obj->unkC4->unk8;
        if (obj->unkC0 <= 0) {
            obj->unkC4 = NULL;
        }
        if (obj->unkC4 != NULL && obj->unkDC == 0x13 && obj->unkE0 == 1) {
            obj->unkE0 = 2;
        }
    }
    obj->unkC8 = def->unk38;
    if (obj->unkC8 != NULL) {
        obj->unkCC = obj->unkC8->unk8;
        if (obj->unkCC <= 0) {
            obj->unkC8 = NULL;
        }
    }
    obj->unkA6 = def->unk3C >> 8;
    obj->unk0.unk78 = *def->unk28;
    obj->unkD0 = def->unk44 >> 8;
    obj->unkDA = 0x5DC;
    obj->unk0.unk24 = (obj->unk0.unk24 | 0x800002) & ~0x2000;
    func_800193F8(&obj->unk0.unk78, &obj->unk0.unk28.unk4.unk0);
}

/* What it goes for next: what 3D084 finds, or for a player's (unkDD 0xFF)
   what 5A31C does, not `not`. */
#define FIND_NEXT(obj, not, cosmin)                                                                             \
    ((obj)->unkDD != 0xFF                                                                                       \
         ? func_8004E80C((obj)->unkC8 != NULL ? (obj)->unkC8 : &(obj)->unk0, (obj)->unkDD, (s16) (obj)->unkD8,  \
                         1, (obj)->unkA6 << 8, -0x10000, 0)                                                     \
     : (obj)->unkC8 != NULL                                                                                     \
         ? func_8006C224((obj)->unkC8->unk16 == 0x12 ? &((UnkStruct_80052D7C *) (obj)->unkC8)->unkB4->unk0      \
                                                     : (obj)->unkC8,                                            \
                         not, (obj)->unkA6 << 8, cosmin)                                                        \
         : NULL)

/* The shot moves. */
void func_80035B7C(UnkStruct_80036624 *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_80044610 turn;
    UnkStruct_80044610 hit;
    UnkStruct_80044610 to;
    UnkStruct_80044610 dir;
    UnkStruct_80044610 pos;
    UnkStruct_800607B8 def;
    UnkStruct_80036624 *shots[3];
    UnkStruct_800188D0 m;
    UnkStruct_80044610 up;
    UnkStruct_8002AD58 *target;
    s32 dist;
    s32 speed;
    s32 top;
    s32 step;
    s32 i;
#ifdef TARGET_PC
    UnkStruct_80044610 way;
    UnkStruct_80044610 bank;
#endif

    if (obj->unkE0 == 4) {
        func_8003B898(obj->unk0.unk20, &obj->unk0, NULL, (obj->unk0.unk19 >> 3) & 0x1E, 2);
        target = FIND_NEXT(obj, obj->unkC4, -1);
        if (target != NULL) {
            obj->unkDA = 0x5DC;
            obj->unkE0 = 1;
            obj->unkC0 = target->unk8;
            obj->unkC4 = target;
            obj->unk0.unk84 = obj->unkD4;
        } else {
            obj->unkE0 = 0;
        }
    }
    if (obj->unk0.unk28.unk0 != NULL && obj->unk0.unk28.unk0->unk10 != NULL) {
        switch (obj->unkE8.unk4->unk1) {
        case 1:
            step = dt;
            break;
        case 2:
            step = obj->unk0.unk84 * dt;
            break;
        default:
            step = 0;
            break;
        }
        func_80044B34(&obj->unk0, &obj->unkE8, step, 0);
        func_800175F8(&obj->unk0.unk28, obj->unkE8.unkC);
    }
    if (obj->unkC8 != NULL && obj->unkCC != obj->unkC8->unk8) {
        obj->unkC8 = NULL;
    }
    d.unk0 = obj->unkA0 << 8;
    d.unk4 = obj->unkA2 << 8;
    d.unk8 = obj->unkA4 << 8;
    dist = func_8001A4E8(&d, &obj->unk0.unk28.unk4.unk24);
    if (obj->unkDC == 0x12 && dist > 0x3000) {
        def.unk6 = obj->unkD4;
        def.unk8 = obj->unkD2;
        def.unk0 = obj->unk0.unk1A;
        def.unkA = obj->unkA6 << 4;
        def.unk12 = 0;
        def.unkE = obj->unk0.unk20;
        def.unk2 = obj->unkD0 >> 4;
        for (i = 0; i < 3; i++) {
            UnkStruct_8002AD58 *next;

            next = FIND_NEXT(obj, i > 0 ? shots[i - 1]->unkC4 : obj->unkC4, 40000);
            if (next == NULL) {
                if (!(i & 1)) {
                    next = obj->unkC4;
                } else {
                    next = shots[i - 1]->unkC4;
                }
            }
            if (next == NULL) {
                break;
            }
            pos = obj->unk0.unk28.unk4.unk24;
            dir.unk0 = next->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
            dir.unk4 = next->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
            dir.unk8 = next->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
            switch (i) {
            case 0:
                dir.unk0 += 0x2000;
                dir.unk8 += 0x2000;
                break;
            case 1:
                dir.unk0 -= 0x2000;
                dir.unk8 -= 0x2000;
                break;
            case 2:
                dir.unk4 += 0x2000;
                break;
            }
            func_8001A180(&dir);
            if (func_8001AB00(&obj->unk0.unk28.unk4.unk0.unk0[2], &dir) <= -60547) {
                break;
            }
            shots[i] = (UnkStruct_80036624 *) func_8005E47C(&def, (UnkStruct_80019CA0 *) obj->unk0.unk28.unk0, &pos, &dir,
                                                            obj->unkC8, next, obj->unk0.unk24, 3, 0, 0, 0, obj->unkE4);
            if (shots[i] != NULL && obj->unk0.unk28.unk4B != 0) {
                func_800402DC(&shots[i]->unk0, obj->unk0.unk28.unk4B, NULL, 1, NULL);
            }
        }
        obj->unkDC = 3;
    }
    if (dist > obj->unkA6 << 8) {
        obj->unk0.unk1C = -1;
    }
    if (obj->unk0.unk1C >= 0) {
        obj->unkA8 = obj->unk0.unk28.unk4.unk24;
        top = obj->unkD4 << 4;
        if (obj->unkD2 != 0 && obj->unk0.unk84 < top) {
            obj->unk0.unk84 += obj->unkD2 * dt / 16;
            if (obj->unk0.unk84 > top) {
                obj->unk0.unk84 = top;
            }
        }
        speed = dt * obj->unk0.unk84;
        target = NULL;
        switch ((u32) obj->unkE0) {
        case 2:
            if (obj->unk0.unk28.unk4.unk24.unk4 - (obj->unkA2 << 8) > 0x4000) {
                obj->unkE0 = 1;
            }
            top = obj->unk0.unk78.unk4 * 3;
#ifdef TARGET_PC
            way = obj->unk0.unk78;
#endif
            obj->unk0.unk78.unk4 = (top + 0x18000) / 4;
            func_8001A180(&obj->unk0.unk78);
#ifdef TARGET_PC
            port_frame_turn(&way, &obj->unk0.unk78, 3, 4);
#endif
            func_80010974(&obj->unk0.unk78, &obj->unk0.unk28.unk4.unk0.unk0[0], &obj->unkB4);
            goto move;
        case 1:
        case 3:
            obj->unkDA -= dt;
            if (obj->unkDA < 0) {
                obj->unk0.unk84 /= 2;
                obj->unkD4 = obj->unk0.unk84 >> 4;
                obj->unkDA += 300;
                if (obj->unk0.unk84 < 0x10) {
                    obj->unk0.unk1C = -1;
                }
            }
            target = obj->unkC4;
            if (target != NULL && target->unk8 != obj->unkC0) {
                target = NULL;
            }
            if (target == NULL) {
                obj->unkE0 = 0;
            } else {
                to = target->unk28.unk34;
                if (target->unk8 > obj->unk0.unk8) {
                    func_8001ACA4(&to, &target->unk78, target->unk84 * dt, &to);
                }
                d.unk0 = to.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
                d.unk4 = to.unk4 - obj->unk0.unk28.unk4.unk24.unk4;
                d.unk8 = to.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
                dist = func_8001A314(&d);
                if (dist < 0x8000 &&
                    ((target->unk16 == 1 && ((UnkStruct_80047088 *) target)->unkAC->unk324 > 0) ||
                     (target->unk16 == 0x12 && ((UnkStruct_80052D7C *) target)->unkB4->unkAC->unk324 > 0))) {
                    obj->unkE0 = 0;
                }
                if (obj->unkE0 == 3) {
                    d.unk4 += 0xA000;
                    dist = func_8001A314(&d);
                }
                if (speed >= dist) {
                    speed = dist;
                    if (speed < 8) {
                        obj->unkE0 = 0;
                    } else {
                        obj->unk0.unk78 = d;
                    }
                } else {
                    turn.unk0 = d.unk0 - obj->unk0.unk78.unk0;
                    turn.unk4 = d.unk4 - obj->unk0.unk78.unk4;
                    turn.unk8 = d.unk8 - obj->unk0.unk78.unk8;
#ifdef TARGET_PC
                    way = obj->unk0.unk78;
                    bank = obj->unkB4;
#endif
                    func_8001A6F8(&d, &obj->unk0.unk78);
                    func_8001A180(&obj->unk0.unk78);
                    turn.unk4 += 0x2000;
                    func_8001A180(&turn);
                    func_8001A6F8(&turn, &obj->unkB4);
#ifdef TARGET_PC
                    port_frame_turn(&way, &obj->unk0.unk78, 3, 4);
                    port_frame_ease3(&bank, &obj->unkB4, 3, 4);
#endif
                }
            }
        case 0:
        move:
            func_8001ACA4(&obj->unk0.unk28.unk4.unk24, &obj->unk0.unk78, speed, &obj->unk0.unk28.unk4.unk24);
            if (PER_FRAME(1) && obj->unkDC == 0x15) {
                if (obj->unkE0 == 3) {
                    obj->unkE0 = 1;
                }
                if (target != NULL && func_8001A13C(&obj->unk0.unk28.unk4.unk24, &to) > 0x300 &&
                    obj->unk0.unk28.unk4.unk24.unk4 - func_80069A38(&obj->unk0.unk28.unk4.unk24) < 0x800) {
                    obj->unk0.unk28.unk4.unk24.unk4 += 0x200;
                    obj->unkE0 = 3;
                    obj->unk0.unk84 /= 2;
                }
            }
            if (func_800684AC(&obj->unkA8, &obj->unk0.unk28.unk4.unk24, &hit, 0, 0)) {
                obj->unk0.unk1C = -1;
                obj->unk0.unk28.unk4.unk24 = hit;
            } else if (obj->unk0.unk28.unk4.unk24.unk4 < func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0)) {
                obj->unk0.unk1C = -1;
                obj->unk0.unk28.unk4.unk24.unk0 = (obj->unk0.unk28.unk4.unk24.unk0 + obj->unkA8.unk0) >> 1;
                obj->unk0.unk28.unk4.unk24.unk4 = (obj->unk0.unk28.unk4.unk24.unk4 + obj->unkA8.unk4) >> 1;
                obj->unk0.unk28.unk4.unk24.unk8 = (obj->unk0.unk28.unk4.unk24.unk8 + obj->unkA8.unk8) >> 1;
            }
            break;
        }
    }
    up.unk0 = obj->unkB4.unk0;
    up.unk4 = obj->unkB4.unk4 + 0x20000;
    up.unk8 = obj->unkB4.unk8;
    if (obj->unkE4 & 2) {
        obj->unkD6 = (obj->unkD6 + ((dt << 12) >> 6)) & 0xFFF;
        func_800188D0(0, 0, obj->unkD6, &obj->unk0.unk28.unk4.unk0);
        func_80019310(&obj->unk0.unk78, &up, &m);
        func_80010820(&m);
        func_8001006C(obj->unk0.unk28.unk4.unk0.unk0, obj->unk0.unk28.unk4.unk0.unk0, 3);
    } else {
        func_80019310(&obj->unk0.unk78, &up, &obj->unk0.unk28.unk4.unk0);
    }
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
}

s32 func_80036624(s32 msg, UnkStruct_80036624 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8002AD58 *other;
    UnkStruct_8002AD58 *src;
    UnkStruct_80044610 d;
    s32 n;
    s16 power;

    switch ((u32) msg) {
    case 1:
        return SIZES_OF(UnkStruct_80036624);
    case 2:
        func_80035904(obj, (UnkStruct_8003AA94 *) arg2, arg3);
        return 0;
    case 5:
        return 0;
    case 6:
        func_80035B7C(obj, arg2);
        return 0;
    case 10:
        other = (UnkStruct_8002AD58 *) arg2;
        if (obj->unkC8 != NULL) {
            switch (obj->unkC8->unk16) {
            case 0x12:
                if (&((UnkStruct_80052D7C *) obj->unkC8)->unkB4->unk0 == other) {
                    return 0;
                }
                break;
            case 0x15:
                if (&((UnkStruct_80039298 *) obj->unkC8)->unkEC->unk0 == other) {
                    return 0;
                }
                break;
            }
        }
        if (other->unk16 == 2 && other->unk18 == obj->unk0.unk18) {
            return 0;
        }
        if (obj->unkC8 != NULL && (obj->unkC8->unk14 & 0x3FFF) == (other->unk14 & 0x3FFF)) {
            return 0;
        }
        return obj->unkC8 != other;
    case 11:
        if (((UnkStruct_8002AD58 *) arg2)->unk16 == 0xE && ((UnkStruct_8003151C *) arg2)->unkA0 & 8) {
            return 0;
        }
        if (obj->unkDC == 0x15) {
            n = MAX(((UnkStruct_8002AD58 *) arg2)->unk1C, (s16) ((UnkStruct_8002AD58 *) arg2)->unk1A);
            n = MAX(n, 2);
            obj->unkE0 = 4;
            obj->unk0.unk1C -= n;
        } else {
            obj->unk0.unk1C = -1;
        }
        return 0;
    case 9:
        src = ((UnkStruct_800410BC *) arg2)->unk8;
        if (src != NULL && (!(((UnkStruct_800410BC *) arg2)->unkC & 1) || src->unk18 != obj->unk0.unk18)) {
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
        }
        return 0;
    case 4:
        if (obj->unkD0 > 0) {
            if (obj->unkE4 & 1) {
                d.unk0 = (obj->unkA0 << 8) - obj->unk0.unk28.unk4.unk24.unk0;
                d.unk4 = (obj->unkA2 << 8) - obj->unk0.unk28.unk4.unk24.unk4;
                d.unk8 = (obj->unkA4 << 8) - obj->unk0.unk28.unk4.unk24.unk8;
                power = obj->unk0.unk1A - ((SquareRoot12(func_80019FCC((VECTOR *) &d)) * 4) >> 8) * (s16) obj->unk0.unk1A / obj->unkA6;
            } else {
                power = obj->unk0.unk1A;
            }
            if (power > 0) {
                func_800410BC(&obj->unk0.unk28.unk4.unk24, power, obj->unkD0 << 8, obj->unkC8);
            }
        }
        break;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

void func_80036940(UnkStruct_80036E6C *obj, UnkStruct_8003AA94 *arg1, s32 arg2) {
    UnkStruct_8005EB74 *def;

    func_8002AD58(2, &obj->unk0, (uintptr_t) arg1, arg2);
    def = (UnkStruct_8005EB74 *) arg1->unk8.unk0;
    obj->unk0.unk20 = def->unk48;
    obj->unk0.unk28.unk4.unk24 = def->unk0.unk8;
    func_80013BD8(&obj->unk0.unk28, (UnkStruct_8003CDAC *) def->unk24, 0);
    obj->unkB5 = def->unk4A;
    obj->unkB4 = def->unk49;
    if (obj->unkB4 == 0x14) {
        obj->unk0.unk24 |= 0x200000;
    }
    obj->unk0.unk1C = def->unk0.unk18;
    obj->unk0.unk1A = def->unk0.unk1A;
    obj->unkAC = def->unk34;
    obj->unkB0 = def->unk38;
    obj->unk0.unk21 = def->unk3C;
    obj->unkBC = def->unk40;
    obj->unkC0 = def->unk44;
    obj->unkC4 = obj->unkC0->unk8;
    obj->unkC8 = obj->unkC0->unk28.unk34;
    obj->unkA0 = def->unk28;
    if (obj->unkBC != NULL) {
        obj->unkB8 = obj->unkBC->unk8;
    } else {
        obj->unkB8 = 0;
    }
    obj->unk0.unk24 = (obj->unk0.unk24 | 0x840002) & ~0x2000;
}

void func_80036AB4(UnkStruct_80036E6C *obj, s32 arg1) {
    UnkStruct_8002AD58 *target;
    s32 d;

    if (obj->unkB0 > 0) {
        func_800410BC(&obj->unk0.unk28.unk4.unk24, (s16) obj->unk0.unk1A, obj->unkB0, obj->unkC0);
        return;
    }
    target = obj->unkBC;
    if (target != NULL && target->unk8 == obj->unkB8) {
        d = func_8001A4E8(&target->unk28.unk34, &obj->unk0.unk28.unk4.unk24);
        if (d < obj->unkB0) {
            obj->unk0.unk1A = (s32) (MULU_FIXED16(obj->unkB0 - d, 0x80000000U / (obj->unkB0 >> 1)) * (s16) obj->unk0.unk1A) >> 16;
            if (target->unk4(10, target, (uintptr_t) obj, arg1) != 0) {
                target->unk4(11, target, (uintptr_t) obj, arg1);
            }
        }
    }
}

void func_80036BD4(UnkStruct_80036E6C *obj, s32 dt, s32 arg2) {
    UnkStruct_80044610 to;
    UnkStruct_80036E6C *new;
    s32 id;
    UnkStruct_8002AD58 *next;
    s32 i;
    s32 old;
    s32 jitter;
    s32 v;
    s32 x;
    u8 top;

    if (obj->unkC0 != NULL && obj->unkC0->unk8 != obj->unkC4) {
        obj->unkC0 = NULL;
    }
    top = 0;
    old = obj->unkA0.unk4;
    obj->unkA0.unk4 = old - obj->unkAC * dt / 300;
    if (old >= 0) {
        top = obj->unkA0.unk4 < 0;
    }
    func_8001ACA4(&obj->unk0.unk28.unk4.unk24, &obj->unkA0, dt * 218, &to);
    if (func_800684AC(&obj->unk0.unk28.unk4.unk24, &to, NULL, 0, 1) != 0) {
        obj->unk0.unk1C = -1;
        obj->unk0.unk28.unk4A |= 8;
    } else {
        obj->unk0.unk28.unk4.unk24 = to;
    }
    obj->unk0.unk78 = obj->unkA0;
    obj->unk0.unk84 = func_8001A100(&obj->unk0.unk78) / 300;
    func_8001A180(&obj->unk0.unk78);
    if (obj->unkB4 == 0x14 && top) {
        for (i = 0; i < 4; i++) {
            new = (UnkStruct_80036E6C *) func_8004D3FC(SIZES_OF(UnkStruct_80036E6C));
            if (new != NULL) {
                id = new->unk0.unk8;
                next = new->unk0.unk0;
                *new = *obj;
                new->unkB4 = 4;
                new->unk0.unk8 = id;
                new->unk0.unk0 = next;
                new->unk0.unk22 = -1;
                jitter = (func_80019668() & 0x3FFF) - 0x2000;
                x = new->unkA0.unk0;
                v = i & 1 ? x + 0x2000 : x - 0x2000;
                new->unkA0.unk0 = v + jitter;
                new->unkA0.unk4 -= (func_80019668() & 0x1FFF) + (i << 13);
                jitter = (func_80019668() & 0x3FFF) - 0x2000;
                x = new->unkA0.unk8;
                v = i & 2 ? x + 0x2000 : x - 0x2000;
                new->unkA0.unk8 = v + jitter;
                if (obj->unkB5 != 0) {
                    func_800402DC(&new->unk0, obj->unkB5, NULL, 1, NULL);
                }
            }
        }
    }
}

s32 func_80036E6C(s32 msg, UnkStruct_80036E6C *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8002AD58 *other;
    UnkStruct_8002AD58 *src;

    switch ((u32) msg) {
    case 1:
        return SIZES_OF(UnkStruct_80036E6C);
    case 2:
        func_80036940(obj, (UnkStruct_8003AA94 *) arg2, arg3);
        return 0;
    case 5:
        return 0;
    case 6:
        func_80036BD4(obj, arg2, arg3);
        if (ABS(obj->unk0.unk78.unk0) + ABS(obj->unk0.unk78.unk4) < 0x10) {
            func_8001937C(&obj->unk0.unk78, &obj->unk0.unk28.unk4.unk0);
        } else {
            func_800193F8(&obj->unk0.unk78, &obj->unk0.unk28.unk4.unk0);
        }
        if (func_8001A750(&obj->unk0.unk28.unk4.unk24, &obj->unkC8) > 0x58000) {
            func_8004D958(&obj->unk0);
        }
        func_80010750(&obj->unk0.unk28.unk4);
        func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
        return 0;
    case 10:
        other = (UnkStruct_8002AD58 *) arg2;
        return obj->unk0.unk14 != other->unk14 && obj->unkC0 != other;
    case 11:
        obj->unk0.unk1C = -1;
        return 0;
    case 4:
        func_80036AB4(obj, arg3);
        break;
    case 9:
        src = ((UnkStruct_800410BC *) arg2)->unk8;
        if (src != NULL && (!(((UnkStruct_800410BC *) arg2)->unkC & 1) || src->unk18 != obj->unk0.unk18)) {
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
        }
        return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

void func_80037064(UnkStruct_80037708 *obj, UnkStruct_8003AA94 *arg1, s32 arg2) {
    UnkStruct_8005ECB8 *def;

    func_8002AD58(2, &obj->unk0, (uintptr_t) arg1, arg2);
    def = (UnkStruct_8005ECB8 *) arg1->unk8.unk0;
    obj->unk0.unk20 = def->unk48;
    obj->unk0.unk28.unk4.unk24 = def->unk0.unk8;
    func_80013BD8(&obj->unk0.unk28, (UnkStruct_8003CDAC *) def->unk24, 0);
    obj->unk0.unk1C = def->unk0.unk18;
    obj->unk0.unk1A = def->unk0.unk1A;
    obj->unkB8 = def->unk34;
    obj->unkBC = def->unk38;
    obj->unkC0 = def->unk3C;
    obj->unkC4 = def->unk40;
    obj->unkC8 = def->unk44;
    obj->unk0.unk21 = def->unk0.unk21;
    obj->unkD2 = def->unk4A;
    if (obj->unkC8 != NULL) {
        obj->unkCC = obj->unkC8->unk8;
        if (obj->unkCC <= 0) {
            obj->unkC8 = NULL;
        }
    }
    obj->unkD0 = 0;
    obj->unk0.unk24 = (obj->unk0.unk24 | 0x840002) & ~0x2000;
    obj->unkA0 = def->unk28;
    obj->unk0.unk78 = obj->unkA0;
    if (obj->unk0.unk78.unk0 == 0 && obj->unk0.unk78.unk4 == 0 && obj->unk0.unk78.unk8 == 0) {
        obj->unk0.unk78.unk8 = 0x10000;
    } else {
        func_8001A180(&obj->unk0.unk78);
    }
    func_800193F8(&obj->unk0.unk78, &obj->unk0.unk28.unk4.unk0);
}

void func_800371FC(UnkStruct_80037708 *obj, s32 dt) {
    UnkStruct_80044610 hit;
    UnkStruct_80044610 d;
    UnkStruct_8002AD58 *actor;
    s32 radius;
    s32 twice;
    s32 v;
    s32 i;
    s32 y;
    u8 side;

    if (obj->unkC8 != NULL && obj->unkC8->unk8 != obj->unkCC) {
        obj->unkC8 = NULL;
    }
    if (obj->unkD2 != 0) {
        side = 0xFF;
        radius = (obj->unkD2 * obj->unkD2) >> 12;
        twice = obj->unkD2 * 2;
        if (obj->unkC8 != NULL) {
            side = obj->unkC8->unk18;
        }
        for (i = 0; i < D_800A8F90.unk0; i++) {
            actor = NEAR_ACTORS[i];
            if (actor->unk8 > 0 && actor->unk16 != 0xB && actor->unk18 != side && !(actor->unk24 & 1)) {
                d.unk0 = actor->unk28.unk34.unk0 - obj->unk0.unk28.unk4.unk24.unk0;
                d.unk4 = actor->unk28.unk34.unk4 - obj->unk0.unk28.unk4.unk24.unk4;
                d.unk8 = actor->unk28.unk34.unk8 - obj->unk0.unk28.unk4.unk24.unk8;
                if (ABS(d.unk0) <= 0xFFFF && ABS(d.unk4) <= 0xFFFF && ABS(d.unk8) <= 0xFFFF) {
                    s32 x;
                    s32 yy;
                    s32 z;
                    s32 r;
                    s32 t;
                    s32 reach;

                    t = d.unk0 >> 4;
                    x = t * t;
                    t = d.unk4 >> 4;
                    yy = t * t;
                    t = d.unk8 >> 4;
                    z = t * t;
                    r = (s16) actor->unk28.unk46;
                    t = r + twice;
                    reach = t * r;
                    r = x >> 12;
                    t = yy >> 12;
                    r += t;
                    t = z >> 12;
                    r += t;
                    t = reach >> 12;
                    t = radius - -t; /* fake: radius + t adds them the other way round */
                    if (r < t) {
                        obj->unkC4 = 300;
                        obj->unkD2 = 0;
                        obj->unkA0.unk0 = 0;
                        obj->unkA0.unk4 = -0x8000;
                        obj->unkA0.unk8 = 0;
                        obj->unkB8 = 0x8000;
                        obj->unkD1 = 0;
                        obj->unkD0 &= ~1;
                        obj->unkD0 |= 2;
                        func_8003BC0C(&obj->unk0);
                    }
                }
            }
        }
    }
    if (!(obj->unkD0 & 1)) {
        if (obj->unkD0 & 2) {
            obj->unkD1 += dt;
            func_800188D0(obj->unkD1 << 4, 0, 0, &obj->unk0.unk28.unk4.unk0);
        }
        y = obj->unk0.unk28.unk40 + func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0);
        v = obj->unk0.unk28.unk4.unk24.unk4;
        if (y >= v) {
            if (ABS(obj->unkA0.unk4) < 0x1800 && ABS(obj->unkA0.unk0) < 0x1800 && ABS(obj->unkA0.unk8) < 0x1800) {
                obj->unkA0.unk0 = 0;
                obj->unkA0.unk4 = 0;
                obj->unkA0.unk8 = 0;
                obj->unk0.unk28.unk4.unk24.unk4 = y;
                obj->unk0.unk1C = -1;
                obj->unkD0 |= 1;
                goto stopped;
            }
            obj->unk0.unk28.unk4.unk24.unk4 = y;
            {
                s32 w = obj->unkA0.unk4;

                if (w != 0) {
                    w = w * 5 / 8;
                    obj->unkA0.unk4 = -w;
                }
            }
            {
                s32 w = obj->unkA0.unk0;

                if (w != 0) {
                    w = w * 7 / 8;
                    obj->unkA0.unk0 = w;
                }
            }
            {
                s32 w = obj->unkA0.unk8;

                if (w != 0) {
                    w = w * 7 / 8;
                    obj->unkA0.unk8 = w;
                }
            }
        } else {
            s32 pull = obj->unkB8 * dt / 300;
            v = obj->unkA0.unk4;
            if (v > 0 && v < pull) {
                obj->unkA0.unk4 = 0;
            } else {
                obj->unkA0.unk4 = v - pull;
            }
        }
        obj->unkAC = obj->unk0.unk28.unk4.unk24;
        func_8001ACA4(&obj->unk0.unk28.unk4.unk24, &obj->unkA0, dt * 218, &obj->unk0.unk28.unk4.unk24);
        if ((u8) func_800684AC(&obj->unkAC, &obj->unk0.unk28.unk4.unk24, &hit, 0, 0) != 0) {
            obj->unk0.unk1C = -1;
            obj->unk0.unk28.unk4.unk24 = hit;
            return;
        }
    stopped:
        obj->unk0.unk78 = obj->unkA0;
        obj->unk0.unk84 = func_8001A100(&obj->unk0.unk78) / 300;
        func_8001A180(&obj->unk0.unk78);
    }
    obj->unkC4 -= dt;
    if (obj->unkC4 <= 0) {
        obj->unk0.unk1C = -1;
    }
}

s32 func_80037708(s32 msg, UnkStruct_80037708 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8002AD58 *other;
    UnkStruct_8002AD58 *src;

    switch ((u32) msg) {
    case 1:
        return SIZES_OF(UnkStruct_80037708);
    case 2:
        func_80037064(obj, (UnkStruct_8003AA94 *) arg2, arg3);
        return 0;
    case 5:
        return 0;
    case 6:
        func_800371FC(obj, arg2);
        func_80010750(&obj->unk0.unk28.unk4);
        func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
        return 0;
    case 10:
        other = (UnkStruct_8002AD58 *) arg2;
#ifdef TARGET_PC
        /* (whoever shot it has gone: the PlayStation reads the kernel's RAM) */
        if (obj->unkC8 == NULL) {
            return other->unk16 != 0xF;
        }
#endif
        if (obj->unkC8->unk14 == other->unk14 || other->unk16 == 0xF) {
            return 0;
        }
        return 1;
    case 11:
        obj->unk0.unk1C = -1;
        return 0;
    case 9:
        src = ((UnkStruct_800410BC *) arg2)->unk8;
        if (src != NULL && (!(((UnkStruct_800410BC *) arg2)->unkC & 1) || src->unk18 != obj->unk0.unk18)) {
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
        }
        return 0;
    case 4:
        func_800410BC(&obj->unk0.unk28.unk4.unk24, (s16) obj->unk0.unk1A, obj->unkBC, obj->unkC8);
        obj->unk0.unk28.unk40 = obj->unkBC >> 1;
        func_8002AD58(msg, &obj->unk0, arg2, arg3);
        return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}
