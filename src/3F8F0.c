#include "common.h"
#include "psyq/libgte.h"
#include "game/fixed.h"
#include "game/model.h"
#include "game/object.h"
#include "1ADB4.h"
#include "280BC.h"
#include "3D084.h"
#include "3F8F0.h"
#include "4214.h"
#include "550BC.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"

#define TAG_AAPH 0x61415048 /* "aAPH" */
#define TAG_TAPH 0x74415048 /* "tAPH" */

/* (a << 16) / b, by way of 1 / b. */
#define DIV_FIXED16(a, b)                                                           \
    ((a) > 0 ? ((b) > 0 ? MULU_FIXED16(a, 0x80000000U / ((b) >> 1))                 \
                        : -MULU_FIXED16(a, 0x80000000U / (-(b) >> 1)))              \
             : ((b) > 0 ? -MULU_FIXED16(-(a), 0x80000000U / ((b) >> 1))             \
                        : MULU_FIXED16(-(a), 0x80000000U / (-(b) >> 1))))
#define ABS_SHIFT(x) ((((x) >> 31) + (x)) ^ ((x) >> 31))

static s32 D_8009F7B8; /* how many of D_800A2210 */
static UnkStruct_800A2210 *D_800A2210[0x20]; /* the paths (func_800511E4) */

/* 0x10000 / x, 0 for less than 2. */
static inline s32 reciprocal(s32 x) {
    if (ABS_SHIFT(x) >= 2) {
        x = 0x80000000U / (x >> 1);
    } else {
        x = 0;
    }
    return x;
}

/* The length of (x, y), roughly (as A874's func_8001A074). */
#define LENGTH2(x, y)                                                               \
    ({                                                                              \
        s32 __x, __y, __s;                                                          \
        __x = (x);                                                                  \
        if (__x < 0) {                                                              \
            __x = -__x;                                                             \
        }                                                                           \
        __y = (y);                                                                  \
        if (__y < 0) {                                                              \
            __y = -__y;                                                             \
        }                                                                           \
        if (__x < __y) {                                                            \
            __x ^= __y;                                                             \
            __y ^= __x;                                                             \
            __x ^= __y;                                                             \
        }                                                                           \
        if ((__x >> 1) < __y) {                                                     \
            __s = __x + __y;                                                        \
            __s = (__s << 6) + (__s << 3) + (__s << 1) + __x + (__y << 5);          \
            __y = __x - __y;                                                        \
            __x = __s >> 7;                                                         \
        }                                                                           \
        __x + (__y >> 2) - (__y >> 6);                                              \
    })

/* Opens (what 0) or closes (1) a node of a path. */
void func_8004F0F0(s32 index, u32 what, s32 node) {
    UnkStruct_800A2210 *path;

    if (what >= 0x100 || index < 0 || index >= D_8009F7B8) {
        return;
    }
    path = D_800A2210[index];
    switch (what) {
        case 0: {
            UnkStruct_80050DAC *p = &path->unk4[node];

            p->unk0.unk1[0] &= ~2;
            break;
        }
        case 1: {
            UnkStruct_80050DAC *p = &path->unk4[node];

            p->unk0.unk1[0] |= 2;
            break;
        }
    }
}

/* The actor's commands about its path: 1 to 7 and 0xA to 0xF, how it picks
   the next node; 0x13, stop (0) or go; 0x14 and 0x15, open or close a
   node; 0x16, its speed. */
void func_8004F188(UnkStruct_8005027C *walk, UnkStruct_8002AD58 *actor) {
    s32 i;
    s32 cmd;
    s32 value;
    UnkStruct_80050DAC *node;

    for (i = 0; i < 4;) {
        cmd = actor->unkC[i].unk0;
        if (cmd == 0) {
            break;
        }
        value = actor->unkC[i].unk1;
        switch (cmd) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0xF:
                walk->unk42 = value;
                walk->unk3C.unk0 = (walk->unk3C.unk0 & 0xF0FFFFFF) | ((cmd - 1) << 24);
                break;
            case 0x13:
                if (value == 0) {
                    walk->unk3C.unk0 |= 0x40;
                    actor->unk84 = 0;
                } else {
                    walk->unk3C.unk0 &= ~0x40;
                    walk->unk32 = walk->unk30;
                }
                break;
            case 0x14:
            case 0x15:
                if (cmd == 0x15) {
                    node = &walk->unk0->unk4[value];
                    node->unk0.unk1[0] |= 2;
                } else {
                    node = &walk->unk0->unk4[value];
                    node->unk0.unk1[0] &= ~2;
                }
                break;
            case 0x16:
                value *= 41;
                walk->unk30 = ((value << 8) / 300) >> 4;
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(actor, i);
    }
}

/* The node to go to after node `index`; -1 or -2: none.  Each of its four
   gets a score by unk3C's bits 24 to 27: 0, at random; 1 to 5 and 9 to
   0xD, by the way to an actor (3D084's func_8004E80C finds it) or from
   it; 6 and 0xE, by the way to node unk42; less by how many are on their
   way there. */
s32 func_8004F330(UnkStruct_8005027C *walk, UnkStruct_8002AD58 *actor, s32 index) {
    s32 next[4];
    s32 score[4];
    UnkStruct_80050DAC *nodes;
    UnkStruct_80050DAC *node;
    UnkStruct_80050DAC *to;
    UnkStruct_80050DAC *after;
    u32 links;
    s32 how;
    s32 what;
    s32 best;
    s32 bestscore;
    s32 value;
    s32 dx;
    s32 dz;
    s32 i;
    s32 n;

    how = walk->unk3C.unk1[3] & 0xF;
    if (how != 0) {
        if (walk->unk3A > 0 && (func_80019668() & 0xFFF) < walk->unk3A) {
            how = 0;
        } else {
            what = how;
            if (how >= 9) {
                what = how - 8;
            }
            if (what != 6) {
                if (walk->unk5C != NULL) {
                    if (walk->unk60 == walk->unk5C->unk8) {
                        func_8004E5F0(actor, walk->unk5C, walk->unk2E << 4, -0x10000);
                        walk->unk5C = NULL;
                    }
                }
                if (walk->unk5C == NULL) {
                    walk->unk5C = func_8004E80C(actor, what, walk->unk42, 1, walk->unk2E << 4, -0x10000, 0);
                    if (walk->unk5C != NULL) {
                        walk->unk60 = walk->unk5C->unk8;
                    } else {
                        how = 0;
                    }
                }
            }
        }
    }
    node = &walk->unk0->unk4[index];
    links = node->unk0.unk0;
    next[0] = links >> 22;
    next[1] = (links >> 12) & 0x3FF;
    next[2] = (links >> 2) & 0x3FF;
    next[3] = node->unk4.unk0 >> 6;
    nodes = walk->unk0->unk4;
    for (i = 0; i < 4; i++) {
        if (next[i] == 0x3FF) {
            score[i] = -4;
        } else if (next[i] == walk->unk48 && !(walk->unk3C.unk0 & 1)) {
            score[i] = -2;
        } else if (next[i] == walk->unk4A && !(walk->unk3C.unk0 & 1)) {
            score[i] = -1;
        } else if (nodes[next[i]].unk0.unk1[0] & 2) {
            score[i] = -3;
        } else {
            switch (how) {
                case 0:
                    value = func_80019668() & 0xFFFF;
                    break;
                case 6:
                case 0xE:
                    to = &nodes[walk->unk42];
                    dx = to->unk6 - node->unk6;
                    dz = to->unkA - node->unkA;
                    goto dot;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                    dx = (walk->unk5C->unk28.unk4.unk24.unk0 >> 8) - node->unk6;
                    dz = (walk->unk5C->unk28.unk4.unk24.unk8 >> 8) - node->unkA;
                dot:
                    after = &nodes[next[i]];
                    value = dx * (after->unk6 - node->unk6) + dz * (after->unkA - node->unkA);
                    if (how >= 9 && how <= 0xD) {
                        value = -value;
                    }
                    if (value < 0) {
                        value = Lzc(-value);
                    } else if (value != 0) {
                        value = 0x3F - Lzc(value);
                    } else {
                        value = 0x20;
                    }
                    break;
                default:
                    value = -4;
                    break;
            }
            n = nodes[next[i]].unk4.unk1[0] & 0xF;
            if (n > 0 && value > 0) {
                value >>= n;
            }
            score[i] = value;
        }
    }
    bestscore = -4;
    best = -1;
    for (i = 3; i >= 0; i--) {
        if (score[i] >= -1 && score[i] >= bestscore) {
            if (score[i] != bestscore || !(func_80019668() & 1)) {
                bestscore = score[i];
                best = i;
            }
        }
    }
    if (best < 0) {
        return bestscore == -4 ? -2 : -1;
    }
    return next[best];
}

/* Picks the node after the one it goes to, and sets the corner up there
   (corner 0: turns to the next at once). */
void func_8004F764(UnkStruct_8005027C *walk, UnkStruct_8002AD58 *actor, u8 corner) {
    UnkStruct_800A2210 *path;
    UnkStruct_80050DAC *node;
    UnkStruct_80044610 *dir;
    s32 sine;
    s32 len;
    s32 yaw;
    s32 pitch;
    s32 r;
    s32 left;
    s32 lean;
    s32 t;
    s32 a;
    s32 b;

    path = walk->unk0;
    walk->unk46 = func_8004F330(walk, actor, walk->unk44);
    if (walk->unk46 < 0) {
        return;
    }
    dir = &walk->unk70;
    node = &path->unk4[walk->unk46];
    walk->unk10.unk0 = node->unk6 - (walk->unk4.unk0 + walk->unkA.unk0);
    walk->unk10.unk2 = node->unk8 - (walk->unk4.unk2 + walk->unkA.unk2);
    walk->unk10.unk4 = node->unkA - (walk->unk4.unk4 + walk->unkA.unk4);
    walk->unk70.unk0 = walk->unk10.unk0 << 8;
    walk->unk70.unk4 = walk->unk10.unk2 << 8;
    walk->unk70.unk8 = walk->unk10.unk4 << 8;
    len = func_8001A100(dir);
    walk->unk22 = len >> 8;
    func_8001AB78(0x80000000U / (len >> 1), dir);
    if (walk->unk46 != walk->unk48 || !(walk->unk3C.unk0 & 0x400)) {
        if (walk->unk4E != walk->unk50 && !(walk->unk3C.unk0 & 0x1000)) {
            walk->unk4E = walk->unk50;
        }
        walk->unk50 = ratan2(walk->unk70.unk0, walk->unk70.unk8) & 0xFFF;
    }
    walk->unk56 = (0x1000 - ((ratan2(walk->unk70.unk4, LENGTH2(walk->unk70.unk0, walk->unk70.unk8)) << 12) >> 12)) & 0xFFF;
    walk->unk3C.unk0 &= 0xCFFFFFFF;
    if (walk->unk3C.unk0 & 0x20) {
        walk->unk58 = walk->unk5A = 0;
    }
    if (!corner) {
        if (!(walk->unk3C.unk0 & 0x100)) {
            walk->unk54 = walk->unk52 = walk->unk56;
            func_8001846C(walk->unk54, &sine, &walk->unk68);
        }
        if (!(walk->unk3C.unk0 & 0x1000)) {
            walk->unk4E = walk->unk4C = walk->unk50;
            func_8001846C(walk->unk4E, &walk->unk64, &walk->unk6C);
        }
        return;
    }
    if (walk->unk3C.unk0 & 0x800) {
        return;
    }
    if (walk->unk48 == walk->unk46 && (walk->unk3C.unk0 & 0x400)) {
        walk->unk28 = 0;
        walk->unk2C = 0;
        return;
    }
    yaw = (walk->unk50 - walk->unk4C) & 0xFFF;
    if (yaw == 0) {
        walk->unk28 = 0;
    }
    pitch = 0;
    if (!(walk->unk3C.unk0 & 0x100)) {
        pitch = (walk->unk56 - walk->unk52) & 0xFFF;
    }
    if (pitch == 0) {
        walk->unk2C = 0;
    }
    if (yaw == 0 && pitch == 0) {
        return;
    }
    if (pitch != 0) {
        if (pitch > 0x800) {
            pitch -= 0x1000;
        }
        walk->unk2C = pitch;
    }
    r = walk->unk20 / 2;
    left = walk->unk20 - (walk->unk1C >> 8);
    if (left < r) {
        r = left;
    }
    left = walk->unk22 / 2;
    if (left < r) {
        r = left;
    }
    if (r < 0) {
        r = 0;
    }
    walk->unk24 = r;
    if (r > 0) {
        walk->unk2A = (0x80000000U / ((r << 8) >> 1)) >> 10;
    } else {
        walk->unk2A = 0x7FFF;
    }
    if (yaw != 0) {
        if (yaw > 0x800) {
            yaw -= 0x1000;
        }
        walk->unk28 = yaw;
        if (walk->unk3C.unk0 & 0x20) {
            t = walk->unk50 - walk->unk4C;
            if (t > 0x800) {
                t -= 0x1000;
            } else if (t < -0x800) {
                t += 0x1000;
            }
            t = t < -0x800 ? -0x800 : t > 0x800 ? 0x800 : t;
            lean = -(t * 0x300) / 0x800;
            t = DIV_FIXED16(actor->unk84, walk->unk30);
            if (t > 0x10000) {
                t = 0x10000;
            }
            lean = MUL_FIXED16(lean << 16, t) >> 16;
            walk->unk58 = lean;
        }
    }
    a = DIV_FIXED16(walk->unk24 << 8, walk->unk20 << 8);
    b = DIV_FIXED16(walk->unk24 << 8, walk->unk22 << 8);
    walk->unk16.unk0 = (MUL_FIXED16(walk->unk10.unk0 << 8, b) - MUL_FIXED16(walk->unkA.unk0 << 8, a)) >> 10;
    walk->unk16.unk2 = (MUL_FIXED16(walk->unk10.unk2 << 8, b) - MUL_FIXED16(walk->unkA.unk2 << 8, a)) >> 10;
    walk->unk16.unk4 = (MUL_FIXED16(walk->unk10.unk4 << 8, b) - MUL_FIXED16(walk->unkA.unk4 << 8, a)) >> 10;
    walk->unk3C.unk0 = (walk->unk3C.unk0 & 0xCFFFFFFF) | 0x10000000;
}

/* In a corner, dist past the node (before it: negative). */
void func_8004FFD0(UnkStruct_8005027C *walk, s32 dist, UnkStruct_8002AD58 *actor) {
    s32 r;
    s32 t;

    r = walk->unk24 << 8;
    if (walk->unk58 != 0 && ((walk->unk3C.unk0 >> 28) & 3)) {
        t = DIV_FIXED16(r - ABS_SHIFT(dist), r);
        walk->unk5A = (MUL_FIXED16(walk->unk58 << 16, t) >> 16) & 0xFFF;
    }
    if (walk->unk28 != 0) {
        if (!(walk->unk3C.unk0 & 0x1000)) {
            t = (((walk->unk2A << 2) * walk->unk28) >> 9) * (r + dist);
            walk->unk4E = (walk->unk4C + (t >> 16)) & 0xFFF;
        }
        t = MUL_FIXED16(walk->unk2A << 10, r - ABS_SHIFT(dist));
        t >>= 2;
        t *= t;
        t >>= 12;
        actor->unk28.unk4.unk24.unk0 += MUL_FIXED16(walk->unk16.unk0 << 8, t);
        actor->unk28.unk4.unk24.unk4 += MUL_FIXED16(walk->unk16.unk2 << 8, t);
        actor->unk28.unk4.unk24.unk8 += MUL_FIXED16(walk->unk16.unk4 << 8, t);
    }
    if (walk->unk2C != 0) {
        t = MUL_FIXED16((r + dist) >> 1, walk->unk2A << 10);
        t = MUL_FIXED16(walk->unk2C << 16, t) >> 16;
        walk->unk54 = (walk->unk52 + t) & 0xFFF;
    }
}

/* A step of dt along the path: what changed (1, the place; 2, the
   directions). */
s32 func_8005027C(UnkStruct_8005027C *walk, s32 dt, UnkStruct_8002AD58 *actor) {
    s32 changed;
    s32 left;
    s32 frac;
    s32 turn;
    s32 t;
    s32 y;
    s32 z;
    s32 slow;
    s32 step;
    s32 speed;
    s32 target;

    if (walk->unk40 != 0) {
        left = ABS_SHIFT(walk->unk40);
        left -= dt;
        if (left < 0) {
            if (walk->unk3C.unk0 & 0x10000) {
                walk->unk32 = MUL_FIXED16(walk->unk30, walk->unk34 << 4);
            } else {
                walk->unk32 = walk->unk30;
            }
            left = 0;
        }
        if (walk->unk40 < 0) {
            walk->unk40 = -left;
        } else {
            walk->unk40 = left;
        }
    }
    speed = actor->unk84;
    target = walk->unk32;
    if (speed < target && walk->unk40 == 0) {
        speed += dt * walk->unk36 / 16;
        if (speed > target) {
            speed = target;
        }
    }
    if (speed > target) {
        speed -= dt * walk->unk38 / 16;
        if (speed < target) {
            speed = target;
        }
        if (speed < 0) {
            speed = 0;
        }
    }
    actor->unk84 = speed;
    step = speed * dt;
    if (step <= 0) {
        return 0;
    }
    changed = 0;
    do {
        walk->unk1C += step;
        if ((walk->unk1C >> 8) >= walk->unk20) {
            if (walk->unk46 < 0) {
                func_8004F764(walk, actor, 0);
                if (walk->unk46 < 0) {
                    if (walk->unk46 == -2 && (walk->unk3C.unk0 & 0x8000)) {
                        func_8004D958(actor);
                    } else {
                        walk->unk3C.unk0 |= 0x40;
                        actor->unk84 = 0;
                        walk->unk1C = walk->unk20 << 8;
                    }
                    return 0;
                }
                changed |= 2;
            } else {
                if (walk->unk3C.unk0 & 0x800) {
                    if (walk->unk54 != walk->unk56 && !(walk->unk3C.unk0 & 0x100)) {
                        s32 sine;

                        walk->unk54 = walk->unk52 = walk->unk56;
                        func_8001846C(walk->unk54, &sine, &walk->unk68);
                        changed |= 2;
                    }
                    if (walk->unk4E != walk->unk50 && !(walk->unk3C.unk0 & 0x1000)) {
                        walk->unk4E = walk->unk4C = walk->unk50;
                        func_8001846C(walk->unk4E, &walk->unk64, &walk->unk6C);
                        changed |= 2;
                    }
                }
                if (((walk->unk3C.unk0 >> 28) & 3) == 1) {
                    walk->unk3C.unk0 = (walk->unk3C.unk0 & 0xCFFFFFFF) | 0x20000000;
                }
            }
            walk->unk4.unk0 += walk->unkA.unk0;
            walk->unk4.unk2 += walk->unkA.unk2;
            walk->unk4.unk4 += walk->unkA.unk4;
            actor->unk78 = walk->unk70;
            walk->unkA.unk0 = walk->unk10.unk0;
            walk->unkA.unk2 = walk->unk10.unk2;
            walk->unkA.unk4 = walk->unk10.unk4;
            if (walk->unk48 == walk->unk46 && (walk->unk3C.unk0 & 0x400)) {
                func_800188D0((walk->unk50 + 0x800) & 0xFFF, 0, 0, &actor->unk28.unk4.unk0);
                func_80010750(&actor->unk28.unk4);
                func_80010234(&actor->unk28.unk0->unk34->unk8[actor->unk28.unk48].unk0, &actor->unk28.unk34, 1);
                func_80037EB4(actor);
                if (!(walk->unk3C.unk0 & 0x1000)) {
                    walk->unk4E = walk->unk4C = walk->unk50 = ratan2(actor->unk78.unk0, actor->unk78.unk8) & 0xFFF;
                }
                changed |= 3;
            }
            if (walk->unk44 >= 0 && walk->unk44 < walk->unk0->unk2) {
                s32 n = (walk->unk0->unk4 + walk->unk44)->unk4.unk1[0] & 0xF;

                if (n > 0) {
                    UnkStruct_80050DAC *node = &walk->unk0->unk4[walk->unk44];

                    node->unk4.unk1[0] = (node->unk4.unk1[0] & 0xF0) | (n - 1);
                }
            }
            if (walk->unk46 >= 0 && walk->unk46 < walk->unk0->unk2) {
                s32 n = (walk->unk0->unk4 + walk->unk46)->unk4.unk1[0] & 0xF;

                if (n < 0xF) {
                    UnkStruct_80050DAC *node = &walk->unk0->unk4[walk->unk46];

                    node->unk4.unk1[0] = (node->unk4.unk1[0] & 0xF0) | (n + 1);
                }
            }
            walk->unk4A = walk->unk48;
            walk->unk48 = walk->unk44;
            walk->unk44 = walk->unk46;
            walk->unk46 = -1;
            step = walk->unk1C - (walk->unk20 << 8);
            walk->unk1C = 0;
            walk->unk20 = walk->unk22;
        } else {
            changed |= 1;
            frac = MULU_FIXED16(walk->unk1C, 0x80000000U / (walk->unk20 >> 1));
            t = MUL_FIXED16(walk->unkA.unk0, frac);
            actor->unk28.unk4.unk24.unk0 = (walk->unk4.unk0 << 8) + t;
            t = MUL_FIXED16(walk->unkA.unk2, frac);
            y = (walk->unk4.unk2 << 8) + t;
            if (!(walk->unk3C.unk0 & 0x10)) {
                y += walk->unk26 << 4;
            }
            actor->unk28.unk4.unk24.unk4 = y;
            z = MUL_FIXED16(walk->unkA.unk4, frac);
            actor->unk28.unk4.unk24.unk8 = (walk->unk4.unk4 << 8) + z;
            if (((walk->unk3C.unk0 >> 28) & 3) == 2) {
                if ((walk->unk1C >> 8) >= walk->unk24) {
                    if (!(walk->unk3C.unk0 & 0x800)) {
                        if (!(walk->unk3C.unk0 & 0x1000)) {
                            walk->unk4E = walk->unk4C = walk->unk50;
                        }
                        if (!(walk->unk3C.unk0 & 0x100)) {
                            walk->unk54 = walk->unk52 = walk->unk56;
                        }
                    }
                    walk->unk3C.unk0 &= 0xCFFFFFFF;
                    if (walk->unk3C.unk0 & 0x20) {
                        walk->unk58 = walk->unk5A = 0;
                    }
                } else {
                    changed |= 3;
                    if (!(walk->unk3C.unk0 & 0x800)) {
                        func_8004FFD0(walk, walk->unk1C, actor);
                    }
                }
                if (!(walk->unk3C.unk0 & 0x800)) {
                    if (!(walk->unk3C.unk0 & 0x100)) {
                        s32 sine;

                        func_8001846C(walk->unk54, &sine, &walk->unk68);
                    }
                    if (!(walk->unk3C.unk0 & 0x1000)) {
                        func_8001846C(walk->unk4E, &walk->unk64, &walk->unk6C);
                    }
                }
            } else {
                step = (walk->unk20 << 8) - walk->unk1C;
                if (((walk->unk3C.unk0 >> 28) & 3) == 1 && (step >> 8) < walk->unk24) {
                    if (!(walk->unk3C.unk0 & 0x800)) {
                        func_8004FFD0(walk, -step, actor);
                        changed |= 3;
                        if (!(walk->unk3C.unk0 & 0x1000)) {
                            s32 sine;

                            func_8001846C(walk->unk54, &sine, &walk->unk68);
                            func_8001846C(walk->unk4E, &walk->unk64, &walk->unk6C);
                        }
                    }
                } else if (walk->unk46 < 0) {
                    func_8004F764(walk, actor, 1);
                }
            }
            break;
        }
    } while (step > 0 && !(walk->unk3C.unk0 & 0x40));
    if (!(walk->unk3C.unk0 & 0x10000)) {
        if ((walk->unk3C.unk0 >> 28) & 3) {
            turn = (walk->unk50 - walk->unk4C) & 0xFFF;
            if (turn != 0) {
                if (walk->unk3C.unk0 & 2) {
                    walk->unk32 = walk->unk30 >> 2;
                } else {
                    if (turn > 0x7EC) {
                        turn -= 0x1000;
                    }
                    turn = ABS_SHIFT(turn);
                    if (turn > 0x400) {
                        turn = 0x400;
                    }
                    slow = 0x1000 - walk->unk34;
                    if (slow > 0) {
                        slow = 0x10000 - ((slow * turn) >> 6);
                        walk->unk32 = MUL_FIXED16(walk->unk30, slow);
                    }
                }
                walk->unk3C.unk0 |= 0x10000;
            }
        }
    } else if (!((walk->unk3C.unk0 >> 28) & 3)) {
        walk->unk3C.unk0 &= ~0x10000;
        walk->unk32 = walk->unk30;
    }
    if (walk->unk32 < (walk->unk30 >> 3) && walk->unk40 == 0) {
        walk->unk32 = walk->unk30;
    }
    return changed;
}

#ifdef NON_MATCHING
/* 89 differing words (us 89, eu 89, de 89): one instruction short: the nop before the second product (a load between mflo and multu), which ASPSX adds and maspsx does not, moves the rest */
/* Up from the ground (flag 0x10) or, stopped (0x40), down to it: 1 while
   it moves. */
u8 func_80050B54(UnkStruct_8005027C *walk, s32 dt, UnkStruct_8002AD58 *actor) {
    s32 y;
    s32 to;
    s32 flags;
    s32 t;
    UnkStruct_800175F8 *frame;

    flags = walk->unk3C.unk0;
    if ((flags & 0x50) == 0x10) {
        y = actor->unk28.unk4.unk24.unk4;
        t = MULU_FIXED16(walk->unk1C, 0x80000000U / ((walk->unk20 << 8) >> 1));
        t = MUL_FIXED16(walk->unkA.unk2 << 8, t);
        to = (walk->unk26 << 4) + (walk->unk4.unk2 << 8) + t;
        if (y < to) {
            y += (walk->unk30 * dt) >> 1;
            if (y < to) {
                goto store;
            }
        }
        walk->unk3C.unk0 = flags & ~0x10;
        walk->unk40 = 0;
        walk->unk32 = walk->unk30;
        actor->unk84 = 1;
        goto done;
    } else if ((flags & 0x50) == 0x40) {
        y = actor->unk28.unk4.unk24.unk4;
        to = func_80067684(&actor->unk28.unk4.unk24, -1);
        if (actor->unk28.unk0 != NULL) {
            frame = &actor->unk28.unk0->unk34->unk8[actor->unk28.unk48];
            to += ((s16) frame->unk8 - frame->unk0.vy) << 4;
        }
        if (y > to) {
            y -= (walk->unk30 * dt) >> 1;
            if (y > to) {
                goto store;
            }
        }
        y = to;
        walk->unk3C.unk0 |= 0x10;
    store:
        actor->unk28.unk4.unk24.unk4 = y;
    done:
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/3F8F0", func_80050B54);
#endif

/* A step of dt: what changed (func_8005027C), or 1 or 0. */
s32 func_80050D14(UnkStruct_8005027C *walk, s32 dt, UnkStruct_8002AD58 *actor) {
    if (actor->unkC[0].unk0 != 0) {
        func_8004F188(walk, actor);
    }
    if (walk->unk3C.unk0 & 0x50) {
        if (walk->unk26 > 0) {
            return func_80050B54(walk, dt, actor);
        }
        return 0;
    }
    return func_8005027C(walk, dt, actor);
}

/* The node at pos, or -1. */
s32 func_80050DAC(UnkStruct_800A2210 *path, UnkStruct_80044610 *pos) {
    UnkStruct_80050DAC *node;
    s32 x;
    s32 z;
    s32 i;

    x = pos->unk0 >> 8;
    z = pos->unk8 >> 8;
    node = path->unk4;
    for (i = 0; i < path->unk2; i++, node++) {
        if (node->unk6 == x && node->unkA == z) {
            return i;
        }
    }
    return -1;
}

void func_80050E0C(UnkStruct_80050E0C *def, UnkStruct_8005027C *walk, UnkStruct_80019C38 *entry,
                   UnkStruct_8002AD58 *actor, UnkStruct_80044610 *pos) {
    UnkStruct_800A2210 *path;
    UnkStruct_80050DAC *node;
    s32 len;
    s32 t;

    if (entry == NULL) {
        walk->unk0 = NULL;
        return;
    }
    actor->unk24 |= 0x80000000;
    path = &((UnkStruct_800511E4 *) entry->unk0)->unkC;
    walk->unk0 = path;
    walk->unk48 = walk->unk4A = func_80050DAC(path, pos);
    node = &path->unk4[walk->unk48];
    walk->unk4.unk0 = node->unk6;
    walk->unk4.unk2 = node->unk8;
    walk->unk4.unk4 = node->unkA;
    walk->unk1C = 0;
    walk->unk5C = NULL;
    walk->unk42 = def->unk10;
    walk->unk3C.unk0 = def->unk0;
    walk->unk3C.unk0 |= def->unk12 << 24;
    walk->unk44 = func_8004F330(walk, actor, walk->unk48);
    walk->unk46 = -1;
    if (walk->unk44 < 0) {
        walk->unk3C.unk0 |= 0x40;
    }
    node = &path->unk4[walk->unk44];
    walk->unkA.unk0 = node->unk6;
    walk->unkA.unk2 = node->unk8;
    walk->unkA.unk4 = node->unkA;
    walk->unkA.unk0 -= walk->unk4.unk0;
    walk->unkA.unk2 -= walk->unk4.unk2;
    walk->unkA.unk4 -= walk->unk4.unk4;
    actor->unk78.unk0 = walk->unkA.unk0 << 8;
    actor->unk78.unk4 = walk->unkA.unk2 << 8;
    actor->unk78.unk8 = walk->unkA.unk4 << 8;
    len = func_8001A100(&actor->unk78);
    walk->unk20 = len >> 8;
    func_8001AB78(reciprocal(len), &actor->unk78);
    walk->unk4C = walk->unk4E = walk->unk50 = ratan2(actor->unk78.unk0, actor->unk78.unk8) & 0xFFF;
    func_8001846C(walk->unk50, &walk->unk64, &walk->unk6C);
    walk->unk52 = walk->unk54 = walk->unk56 =
        (0xFFF - ((ratan2(actor->unk78.unk4, LENGTH2(actor->unk78.unk0, actor->unk78.unk8)) << 12) >> 12)) & 0xFFF;
    walk->unk68 = actor->unk78.unk4;
    walk->unk26 = def->unk4;
    t = walk->unk26 << 4;
    if (t > 0 && (walk->unk3C.unk0 & 0x10)) {
        t = 0;
    }
    actor->unk28.unk4.unk24.unk4 = t + (walk->unk4.unk2 << 8);
    actor->unk84 = 0;
    walk->unk30 = walk->unk32 = ((def->unk2 << 8) / 300) >> 4;
    walk->unk36 = (def->unk8 << 8) / 300;
    walk->unk38 = (def->unkA << 8) / 300;
    walk->unk34 = def->unk6;
    walk->unk3A = def->unkC;
    walk->unk2E = def->unkE;
    walk->unk40 = 0;
    walk->unk58 = walk->unk5A = 0;
}

/* The loader of a path's chunk: its nodes' heights from the ground (or as
   the file has them), and it goes in D_800A2210. */
void func_800511E4(UnkStruct_80019C38 *entry) {
    UnkStruct_80044610 pos;
    UnkStruct_800A2210 *path;
    UnkStruct_80050DAC *node;
    s32 n;
    s32 y;
    s32 how;

    if (func_80019AA8(entry) == 0) {
        entry->unk8 = NULL;
        func_80019A74(entry);
        path = &((UnkStruct_800511E4 *) entry->unk0)->unkC;
        D_800A2210[D_8009F7B8++] = path;
        node = path->unk4;
        for (n = path->unk2; n > 0; n--, node++) {
            pos.unk0 = node->unk8 << 8;
            pos.unk8 = node->unk6 << 8;
            how = node->unkA & 0xF;
            if (how == 5) {
                y = node->unkA << 4;
            } else {
                y = func_80067684(&pos, how == 0 ? -1 : how == 1 ? -2 : how - 2);
            }
            node->unk6 = pos.unk0 >> 8;
            node->unk8 = (y + 0x7F) >> 8;
            node->unkA = pos.unk8 >> 8;
            node->unk4.unk1[0] &= 0xF0;
        }
    } else {
        func_80019D00(entry);
    }
}

void func_8005130C(void) {
    D_8009F7B8 = 0;
}

void func_80051318(UnkStruct_80051318 *walk, UnkStruct_80019C38 *entry, UnkStruct_80044610 *pos) {
    walk->unk0 = entry;
    if (entry != NULL) {
        walk->unk1C = (UnkStruct_80051580 *) func_80019A20(TAG_AAPH, entry->unk0, entry->unk20);
        walk->unk28 =
            ((UnkStruct_80051580_2 *) func_80019A20(TAG_TAPH, walk->unk0->unk0, walk->unk0->unk20))->unk8;
        walk->unk24 = 0;
        walk->unk20 = walk->unk1C;
    }
    walk->unk4 = -1;
    walk->unk8 = 0;
    walk->unkC = 0;
    walk->unk10.unk0 = 0;
    walk->unk10.unk4 = 0;
    walk->unk10.unk8 = 0x10000;
    walk->unk2C = *pos;
}

s32 func_800513D0(UnkStruct_80051318 *walk, UnkStruct_80044610 *pos, s32 dt, s32 *count) {
    UnkStruct_80044610 move;
    s32 again;
    s32 n;

    again = 0;
    if (walk->unk0 != NULL) {
        while (dt > 0) {
            if (dt + walk->unkC > walk->unk8) {
                n = walk->unk8 - walk->unkC;
                dt -= n;
            } else {
                n = dt;
                dt = 0;
            }
            walk->unkC += n;
            move = walk->unk10;
            func_8001AB78(n, &move);
            pos->unk0 += move.unk0;
            pos->unk4 += move.unk4;
            pos->unk8 += move.unk8;
            if (dt > 0) {
                walk->unk10.unk8 = walk->unk20->unk0;
                walk->unk10.unk0 = walk->unk20->unk4;
                walk->unk8 = walk->unk20->unk8;
                walk->unkC = 0;
                walk->unk24++;
                if (count != NULL) {
                    ++*count;
                }
                walk->unk20++;
                if (walk->unk24 == walk->unk28) {
                    again = 1;
                    walk->unk24 = 0;
                    walk->unk20 = walk->unk1C;
                    if (func_8001A13C(pos, &walk->unk2C) < 0x2000) {
                        *pos = walk->unk2C;
                    }
                }
            }
        }
    }
    return again;
}

#ifdef NON_MATCHING
/* 16 differing words (us 16, eu 16, de 16): entry in $s0 and out in $s1, the other way round in the original */
s32 func_80051580(UnkStruct_80019C38 *entry, s32 n, UnkStruct_80044610 *out) {
    UnkStruct_80051580 *step;

    if (entry != NULL
        && ((UnkStruct_80051580_2 *) func_80019A20(TAG_TAPH, entry->unk0, entry->unk20))->unk8 >= n && n > 0) {
        step = (UnkStruct_80051580 *) func_80019A20(TAG_AAPH, entry->unk0, entry->unk20);
        step = &step[n - 1];
        out->unk0 = step->unk4;
        out->unk4 = 0;
        out->unk8 = step->unk0;
        func_8001AB78(step->unk8, out);
        return 1;
    }
    out->unk0 = 0;
    out->unk4 = 0;
    out->unk8 = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/3F8F0", func_80051580);
#endif

/* The loader of a path of steps: it stays in A16C's list. */
void func_80051650(UnkStruct_80019C38 *entry) {
    if (func_80019AA8(entry) == 0) {
        entry->unk8 = NULL;
        func_80019A74(entry);
    } else {
        func_80019D00(entry);
    }
}
