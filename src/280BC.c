#include "common.h"
#include "psyq/libgte.h"
#include "game/fixed.h"
#include "game/model.h"
#include "game/object.h"
#include "game/player.h"
#include "1ADB4.h"
#include "280BC.h"
#include "2B10C.h"
#include "2FD70.h"
#include "34DB0.h"
#include "356F8.h"
#include "3D084.h"
#include "3F8F0.h"
#include "4214.h"
#include "48F14.h"
#include "51FD8.h"
#include "550BC.h"
#include "A16C.h"
#include "A874.h"
#ifdef TARGET_PC
#include "port_game.h"
#endif
#include "text0.h"

UnkStruct_8002AD58 *D_8009F9A0;

/* A model's point (its unk34) from its frame's. */
#define MODEL_POINT(model)                                                          \
    {                                                                               \
        func_80010750(&(model).unk4);                                               \
        func_80010234(&(model).unk0->unk34->unk8[(model).unk48].unk0, &(model).unk34, 1);\
    }

/* The actor from its record (message 2). */
void func_800378BC(s32 msg, UnkStruct_800382B4 *obj, UnkStruct_8004D444 *def, s32 arg3) {
    UnkStruct_800378BC *rec;
    s32 frame;

    func_8002AD58(msg, &obj->unk0, (uintptr_t) def, arg3);
    rec = (UnkStruct_800378BC *) def->unk8;
    func_80060668(&rec->unk24, &obj->unkA0);
    func_80050E0C(&rec->unk34, &obj->unkDC, def->unk4->unk4[2].unk4.unk1, &obj->unk0, &obj->unk0.unk28.unk4.unk24);
    func_80037EB4(obj);
    obj->unk158.unk0.unk2 = 0;
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        frame = 0;
        if (obj->unk0.unk16 == 5) {
            obj->unk158.unk0.unk0 = rec->unk4A;
            obj->unk158.unk0.unk1 = rec->unk49 | 1;
            frame = rec->unk48;
        }
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkC8, 1, frame);
    }
    MODEL_POINT(obj->unk0.unk28);
    if (obj->unkDC.unk3C.unk0 & 0x4000) {
        func_8006314C(&obj->unk0, 0);
    }
}

/* It ran into another (message 0xB): the one behind on the path stops for a
   while, the one ahead takes half its speed. */
void func_800379D4(s32 msg, UnkStruct_800382B4 *obj, UnkStruct_800382B4 *other, s32 arg3) {
    UnkStruct_800382B4 *ahead;
    UnkStruct_800382B4 *t;
    u32 flags;

    flags = obj->unkDC.unk3C.unk0;
    if (flags >> 30 == 1) {
        obj->unk0.unk1C = -1;
        obj->unkDC.unk3C.unk0 |= 0xC0000000;
    }
    ahead = other;
    if (!(flags & 8)) {
        if (other->unk0.unk24 < 0) {
            if (!(flags & 0x40) && other->unkDC.unk40 >= 0) {
                if (other->unkDC.unk44 == obj->unkDC.unk44) {
                    if ((other->unkDC.unk20 << 8) - other->unkDC.unk1C < (obj->unkDC.unk20 << 8) - obj->unkDC.unk1C) {
                        goto swap;
                    }
                    goto slow;
                }
                if (other->unkDC.unk48 == obj->unkDC.unk44) {
                swap:
                    t = ahead;
                    ahead = obj;
                    obj = t;
                }
                if (ahead->unkDC.unk44 == obj->unkDC.unk44 || obj->unkDC.unk48 == ahead->unkDC.unk44) {
                slow:
                    obj->unk0.unk84 += ahead->unk0.unk84 >> 1;
                    if (obj->unk0.unk84 > obj->unkDC.unk30 * 2) {
                        obj->unk0.unk84 = obj->unkDC.unk30 * 2;
                    }
                    obj->unkDC.unk40 = -300;
                    ahead->unkDC.unk40 = 300;
                    ahead->unk0.unk84 >>= 1;
                }
            }
            if (!(flags & 0x80)) {
                return;
            }
        }
    }
    func_8002AD58(msg, &obj->unk0, (uintptr_t) other, arg3);
}

/* An actor is in its way (message 0xD): it slows down. */
void func_80037B28(s32 msg, UnkStruct_800382B4 *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_800382B4 *other;
    UnkStruct_8005027C *walk;
    UnkStruct_8005027C *owalk;
    u32 flags;
    s32 dot;
    s32 dist;

    flags = obj->unkDC.unk3C.unk0;
    if (obj->unk0.unk90 < 0x4000 && !(flags & 0x48) && flags >> 30 != 1) {
        other = (UnkStruct_800382B4 *) obj->unk0.unk88;
        d.unk0 = other->unk0.unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
        d.unk4 = other->unk0.unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
        d.unk8 = other->unk0.unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
        dist = ABS_SHIFT(d.unk4);
        dist -= ((s16) other->unk0.unk28.unk44 - (s16) obj->unk0.unk28.unk44) << 4;
        if (dist <= 0x1400) {
            dot = func_8001AB00(&obj->unk0.unk78, &d);
            dist = func_8001A100(&d);
            if (dist >= 0x10) {
                dot = DIV_FIXED16(dot, dist);
            } else {
                dot = 0x10000;
            }
            walk = &obj->unkDC;
            if (dot > 0xF600 || (obj->unk0.unk90 < 0x2000 && dot > 0x8000)) {
                owalk = &other->unkDC;
                if (other->unk0.unk24 < 0) {
                    if (owalk->unk0 == walk->unk0) {
                        if (owalk->unk44 == walk->unk44) {
                            if ((owalk->unk20 << 8) - owalk->unk1C < (walk->unk20 << 8) - walk->unk1C) {
                                goto slow;
                            }
                            return;
                        }
                        if (walk->unk44 != owalk->unk48 && walk->unk46 != owalk->unk44) {
                            walk->unk40 = 1;
                            return;
                        }
                    }
                slow:
                    walk->unk32 = other->unk0.unk84 >> 1;
                    if (walk->unk30 < walk->unk32) {
                        walk->unk32 = walk->unk30;
                    }
                    walk->unk40 = 300;
                    if (owalk->unk40 > 0) {
                        owalk->unk40 = 1;
                    }
                } else {
                    if (dot < 0xF600 || dist >= 0x4000) {
                        walk->unk32 = (obj->unk0.unk84 >> 1) + (walk->unk30 >> 2);
                    } else if (obj->unk0.unk16 == 0x1A) {
                        walk->unk32 = walk->unk30 >> 2;
                    } else {
                        walk->unk32 = 0;
                    }
                    walk->unk40 = 300;
                }
            }
        }
    }
}

/* A model's matrix from its path's heading alone. */
static inline void upright(UnkStruct_800382B4 *obj, s32 c, s32 s) {
#define M obj->unk0.unk28.unk4.unk0
    s32 n;

    M.unk0[0].unk4 = M.unk0[1].unk0 = M.unk0[1].unk8 = M.unk0[2].unk4 = 0;
    M.unk0[1].unk4 = 0x10000;
    M.unk0[2].unk8 = c;
    M.unk0[0].unk0 = c;
    M.unk0[2].unk0 = s;
    n = s;
    /* fake: keeps the copy from its negation, and s and c live past it; the
       do .. while (0) keeps its store the last */
    __asm__("" : "=r"(n) : "0"(n), "r"(s), "r"(c));
    n = -n;
    do {
        M.unk0[0].unk8 = n;
    } while (0);
#undef M
}

void func_80037EB4(UnkStruct_800382B4 *obj) {
    UnkStruct_80044610 up;
    s32 rx;
    s32 rz;

    if (obj->unkDC.unk3C.unk0 & 0x200) {
        if (obj->unkDC.unk3C.unk0 & 0x100) {
            obj->unk0.unk28.unk4.unk24.unk4 = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0);
            upright(obj, obj->unkDC.unk64.unk8, obj->unkDC.unk64.unk0);
        } else {
            func_80066F78(&obj->unk0.unk28.unk4.unk24, &up, 0, 0);
            up.unk0 = (up.unk0 + obj->unk0.unk28.unk4.unk0.unk0[1].unk0 * 3) >> 2;
            up.unk4 = (up.unk4 + obj->unk0.unk28.unk4.unk0.unk0[1].unk4 * 3) >> 2;
            up.unk8 = (up.unk8 + obj->unk0.unk28.unk4.unk0.unk0[1].unk8 * 3) >> 2;
#ifdef TARGET_PC
            port_frame_ease3(&obj->unk0.unk28.unk4.unk0.unk0[1], &up, 3, 4);
#endif
            func_800192AC(&up, &obj->unkDC.unk64, &obj->unk0.unk28.unk4.unk0);
        }
    } else if (obj->unkDC.unk3C.unk0 & 0x100) {
        upright(obj, obj->unkDC.unk64.unk8, obj->unkDC.unk64.unk0);
    } else {
        rx = obj->unkDC.unk54;
        rz = obj->unkDC.unk5A;
        if (obj->unkDC.unk3C.unk0 >> 30 != 0) {
            rx = obj->unkA0.unk10;
            rz = obj->unkA0.unk14;
        }
        func_800188D0(obj->unkDC.unk4E, rx, rz, &obj->unk0.unk28.unk4.unk0);
        MODEL_POINT(obj->unk0.unk28);
    }
}

/* Along its path, or down (message 6). */
void func_8003802C(s32 msg, UnkStruct_800382B4 *obj, s32 dt) {
    s32 moved;
    s32 y;
    s32 dy;
    u32 flags;

    moved = func_80050D14(&obj->unkDC, dt, &obj->unk0);
    flags = obj->unkDC.unk3C.unk0;
    if (flags >> 30 == 1) {
        obj->unkA0.unk4 |= 0x100;
        obj->unkA0.unk10 = (obj->unkA0.unk10 + dt * 2) & 0xFFF;
        if (obj->unkA0.unk10 > 1000 && obj->unkA0.unk10 < 3072) {
            obj->unkA0.unk10 = 1000;
        }
        obj->unkA0.unkC += dt >> 1;
        obj->unkA0.unk14 = (obj->unkA0.unk14 + dt * obj->unkA0.unkA) & 0xFFF;
        y = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0) + (obj->unk0.unk28.unk40 >> 1);
        dy = obj->unkA0.unkC * dt;
        if (obj->unk0.unk28.unk4.unk24.unk4 - dy < y) {
            dy = obj->unk0.unk28.unk4.unk24.unk4 - y;
            obj->unk0.unk1C = -1;
            obj->unkDC.unk3C.unk0 |= 0xC0000000;
        }
        if (moved == 0) {
            obj->unk0.unk28.unk4.unk24.unk4 -= dy;
        }
        moved = 2;
        obj->unkDC.unk26 -= dy >> 4;
    }
    if (moved != 0) {
        if ((moved & 2) || (flags & 0x200)) {
            func_80037EB4(obj);
        }
        if (moved != 0) {
            MODEL_POINT(obj->unk0.unk28);
        }
    }
}

/* It has nothing left (its unk1C is below 0) in the air: 3 times of 4, it
   starts to fall. */
void func_800381D4(UnkStruct_800382B4 *obj) {
    s32 r;

    switch (obj->unkDC.unk3C.unk0 >> 30) {
        case 0:
            if ((u32) (func_80019668() & 0xF) < 0xC) {
                obj->unkDC.unk3C.unk0 |= 0x40000000;
                obj->unkA0.unkC = 0;
                obj->unkA0.unk14 = obj->unkDC.unk5A;
                obj->unkA0.unk4 |= 0x100;
                obj->unkA0.unk10 = obj->unkDC.unk54;
                r = (func_80019668() & 3) + 1;
                if (obj->unkDC.unk5A != 0) {
                    if (obj->unkDC.unk5A > 0x800) {
                        r = -r;
                    }
                } else if (r & 1) {
                    r = -r;
                } else {
                    obj->unkA0.unkA = r;
                }
                obj->unkA0.unkA = r;
                obj->unkDC.unk3C.unk0 &= ~5;
            } else {
                break;
            }
            /* fallthrough */
        case 1:
            obj->unk0.unk1C = 0;
            break;
    }
}

/* The handler of the kinds on a path. */
s32 func_800382B4(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3) {
    s32 i;
    s32 step;
    s32 n;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_800382B4);
        case 2:
            func_800378BC(msg, obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 9:
        case 14:
            if (obj->unk0.unk16 == 5 && obj->unk158.unk0.unk2 == 1) {
                return 0;
            }
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            goto hit;
        case 11:
            if (obj->unk0.unk16 == 5 && obj->unk158.unk0.unk2 == 1) {
                return 0;
            }
            func_800379D4(msg, obj, (UnkStruct_800382B4 *) arg2, arg3);
        hit:
            if ((obj->unkDC.unk3C.unk0 & 0x2000) && obj->unk0.unk1C < 0 && obj->unkDC.unk26 > 0) {
                func_800381D4(obj);
            }
            return 0;
        case 4:
            if (obj->unk0.unk16 == 5 && obj->unk0.unk28.unk0->unk10 != NULL && obj->unk158.unk0.unk0 != 0xFF) {
                if (obj->unk158.unk0.unk2 == 0) {
                    obj->unk0.unk1C = 1;
                    obj->unk158.unk0.unk2 = 1;
                    obj->unkDC.unk3C.unk0 |= 0x40;
                    obj->unk0.unk24 |= 1;
                    func_800448D8(&obj->unkC8, obj->unk158.unk0.unk0, 1, 1);
                    func_8003B898(obj->unk0.unk20, &obj->unk0, NULL, (obj->unk0.unk19 >> 3) & 0x1E, 0);
                    return 0;
                } else if (obj->unk158.unk0.unk2 == 1) {
                    obj->unk0.unk1C = 1;
                    return 0;
                }
            }
            break;
        case 13:
            func_80037B28(msg, obj, arg2);
            return 0;
        case 6:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                if (obj->unkC8.unk4->unk1 == 1) {
                    step = arg2;
                } else {
                    step = obj->unk0.unk84 * (s32) arg2;
                }
                if (obj->unk0.unk16 == 5 && obj->unk158.unk0.unk2 == 1) {
                    for (i = 0; i < 4;) {
                        if (obj->unk0.unkC[i].unk0 == 0) {
                            break;
                        }
                        if (obj->unk0.unkC[i].unk0 >= 0x32 && obj->unk0.unkC[i].unk0 <= 0x34) {
                            func_8002A5B4(&obj->unk0, i);
                        } else {
                            i++;
                        }
                    }
                }
                n = func_80044B34(&obj->unk0, &obj->unkC8, step, 0);
                func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
                n >>= 1;
                if (obj->unk0.unk16 == 5 && n == 3 && obj->unk158.unk0.unk2 == 1) {
                    obj->unk0.unk1C = -1;
                    obj->unk158.unk0.unk2 = 2;
                    return 0;
                }
            }
            if (obj->unkA0.unk0 != NULL) {
                func_80060238(&obj->unkA0, arg2, &obj->unk0, NULL, 1);
            }
            func_8003802C(msg, obj, arg2);
            return 0;
        case 12:
            if (arg2 == 6) {
                return obj->unkDC.unk42;
            }
            break;
        case 3:
            if (obj->unk0.unk16 == 5 && obj->unk0.unk28.unk0->unk10 != NULL) {
                return func_8002ACB4(&obj->unk0, obj->unk158.unk0.unk1);
            }
            break;
        case 5:
            if (obj->unkDC.unk44 >= 0) {
                UnkStruct_800A2210 *path = obj->unkDC.unk0;

                if (obj->unkDC.unk44 < path->unk2) {
                    s32 count = (path->unk4 + obj->unkDC.unk44)->unk4.unk1[0] & 0xF;

                    if (count > 0) {
                        UnkStruct_80050DAC *node = &path->unk4[obj->unkDC.unk44];

                        node->unk4.unk1[0] = (node->unk4.unk1[0] & 0xF0) | (count - 1);
                    }
                }
            }
            if (obj->unkDC.unk3C.unk0 & 0x4000) {
                func_80063194(&obj->unk0);
            }
            break;
        case 16:
            if (obj->unk0.unk16 == 5 && obj->unk0.unk28.unk0->unk10 != NULL) {
                return obj->unk158.unk0.unk1;
            }
            return 1;
        case 15:
            return obj->unkDC.unk4E;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

/* A turret from its record (message 2). */
void func_80038754(UnkStruct_80039298 *obj, UnkStruct_8004D444 *def, s32 arg3) {
    UnkStruct_80038754 *rec;
    UnkStruct_800382B4 *owner;
    s32 angle;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg3);
    rec = (UnkStruct_80038754 *) def->unk8;
    obj->unkE8 = rec->unk2B;
    owner = obj->unkEC = rec->unk30;
    if (rec->unk2C != NULL) {
        func_80013BD8(&obj->unk0.unk28, (UnkStruct_8003CDAC *) rec->unk2C->unk0, 0);
        if (obj->unk0.unk28.unk0->unk10 != NULL) {
            func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkC8, 1, 0);
        }
    } else {
        obj->unk0.unk28.unk0 = NULL;
        obj->unk0.unk28.unk34 = rec->unk0.unk8;
        obj->unk0.unk28.unk40 = 0;
    }
    obj->unkE7 = 0;
    obj->unk0.unk74 = 0;
    angle = rec->unk28;
    if (angle < -2) {
        angle = -angle;
        obj->unkE8 |= 0x4000;
    }
    obj->unkE4 = angle;
    obj->unkE6 = rec->unk2A;
    if (obj->unkE8 & 0x20) {
        if (obj->unkEC->unkDC.unk3C.unk0 & 0x1000) {
            obj->unkDC = obj->unkE4 = (obj->unkE4 + owner->unkDC.unk4E) & 0xFFF;
        } else {
            obj->unkDC = obj->unkE4;
        }
    } else {
        obj->unkDC = 0;
    }
    obj->unkDE = 0;
    obj->unkE0 = rec->unk24 / 218 >> 4;
    obj->unk0.unk28.unk4.unk24 = rec->unk0.unk8;
    if (!(obj->unkE8 & 4)) {
        obj->unkA0 = owner->unkA0;
        obj->unk0.unk9C = owner->unk0.unk9C;
    } else {
        obj->unkA0.unk6 = 0;
    }
    obj->unk0.unk24 |= 0x800000;
    if (!(obj->unkE8 & 1)) {
        obj->unk0.unk24 |= 0x200000;
    }
    if (!(obj->unkE8 & 1) && !(obj->unkE8 & 0x40)) {
        obj->unk0.unk24 |= 1;
    } else {
        obj->unk0.unk24 &= ~1;
        obj->unk0.unk24 &= ~0x20000;
    }
    MODEL_POINT(obj->unk0.unk28);
}

/* An angle on its way to another, at most `step`. */
#define TURN(angle, to, step)                                                       \
    if ((angle) != (to)) {                                                          \
        s32 __n;                                                                    \
        off = ((to) - (angle)) & 0xFFF;                                             \
        if (off > 0x800) {                                                          \
            off -= 0x1000;                                                          \
        }                                                                           \
        n = (step);                                                                 \
        __n = ABS_SHIFT(off);                                                       \
        if (__n < n) {                                                              \
            n = __n;                                                                \
        }                                                                           \
        if (off < 0) {                                                              \
            n = -n;                                                                 \
        }                                                                           \
        (angle) = ((angle) + n) & 0xFFF;                                            \
    }

/* Row f of the owner's matrix, tilted about its x axis. */
#define TILT(f)                                                                                     \
    {                                                                                               \
        s32 a = owner->unk0.unk28.unk4.unk0.unk0[1].f;                                              \
        s32 b = owner->unk0.unk28.unk4.unk0.unk0[2].f;                                              \
                                                                                                    \
        obj->unk0.unk28.unk4.unk0.unk0[1].f = MUL_FIXED16(cosine, a) - MUL_FIXED16(sine, b);        \
        obj->unk0.unk28.unk4.unk0.unk0[2].f = MUL_FIXED16(cosine, b) + MUL_FIXED16(sine, a);        \
    }

/* A turret: it aims, and fires. */
void func_80038A00(UnkStruct_80039298 *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_800382B4 *owner;
    UnkStruct_8002AD58 *target;
    s32 pitch;
    s32 heading;
    s32 off;
    s32 n;
    s32 events;
    s32 q;
    s32 sine;
    s32 cosine;

    owner = obj->unkEC;
    if (owner->unk0.unk8 <= 0) {
        return;
    }
    func_80017668(&owner->unk0.unk28, obj->unkE6, &obj->unk0.unk28.unk4.unk24);
    if (!(obj->unkE8 & 2)) {
        if (obj->unkE8 & 0x20) {
            obj->unkDC = obj->unkE4;
        } else {
            pitch = 0;
            if (obj->unkA0.unk6 == 0 || obj->unkE4 < 0) {
                heading = (obj->unkDC + 0x800) & 0xFFF;
            } else {
                target = obj->unkA0.unk18;
                if (obj->unkE8 & 0x8000) {
                    heading = obj->unkDC;
                } else if (target != NULL && target->unk8 == obj->unkA0.unk1C) {
                    d.unk0 = target->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
                    d.unk4 = target->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
                    d.unk8 = target->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
                    heading = ratan2(d.unk0, d.unk8) & 0xFFF;
                    if (!(obj->unkEC->unkDC.unk3C.unk0 & 0x1000)) {
                        heading = (heading - owner->unkDC.unk4E) & 0xFFF;
                    }
                    if (obj->unkE8 & 0x10) {
                        pitch = -(ratan2(d.unk4, LENGTH2(d.unk0, d.unk8)) << 12) >> 12;
                        pitch = pitch < -0x200 ? -0x200 : pitch > 0x200 ? 0x200 : pitch;
                    }
                } else {
                    heading = obj->unkE4;
                }
            }
            TURN(obj->unkDE, pitch, dt * obj->unkE0);
            if (obj->unkDC != heading) {
                if (obj->unkE8 & 0x4000) {
                    off = (heading - obj->unkE4) & 0xFFF;
                    if (off > 0x800) {
                        off -= 0x1000;
                    }
                    if (off < -0x300) {
                        heading = (obj->unkE4 - 0x300) & 0xFFF;
                    } else if (off > 0x300) {
                        heading = (obj->unkE4 + 0x300) & 0xFFF;
                    }
                }
                TURN(obj->unkDC, heading, dt * obj->unkE0);
            }
        }
        func_800188D0(obj->unkDC, obj->unkDE, 0, &obj->unk0.unk28.unk4.unk0);
        if (!(obj->unkEC->unkDC.unk3C.unk0 & 0x1000)) {
            func_80010820(&owner->unk0.unk28.unk4.unk0);
            func_8001006C(obj->unk0.unk28.unk4.unk0.unk0, obj->unk0.unk28.unk4.unk0.unk0, 3);
        }
    } else {
        q = owner->unkDC.unk30 >> 2;
        if (owner->unk0.unk84 > owner->unkDC.unk30 - q) {
            pitch = 0;
        } else if (owner->unk0.unk84 < q) {
            pitch = 0x400;
        } else {
            pitch = 0x400 - ((owner->unk0.unk84 - q) << 10) / (owner->unkDC.unk30 >> 1);
        }
        TURN(obj->unkDE, pitch, dt * obj->unkE0);
        if (obj->unkDE == 0) {
            obj->unk0.unk28.unk4.unk0.unk0[0].unk0 = owner->unk0.unk28.unk4.unk0.unk0[0].unk0;
            obj->unk0.unk28.unk4.unk0.unk0[0].unk4 = owner->unk0.unk28.unk4.unk0.unk0[0].unk4;
            obj->unk0.unk28.unk4.unk0.unk0[0].unk8 = owner->unk0.unk28.unk4.unk0.unk0[0].unk8;
            obj->unk0.unk28.unk4.unk0.unk0[1].unk0 = owner->unk0.unk28.unk4.unk0.unk0[1].unk0;
            obj->unk0.unk28.unk4.unk0.unk0[1].unk4 = owner->unk0.unk28.unk4.unk0.unk0[1].unk4;
            obj->unk0.unk28.unk4.unk0.unk0[1].unk8 = owner->unk0.unk28.unk4.unk0.unk0[1].unk8;
            obj->unk0.unk28.unk4.unk0.unk0[2].unk0 = owner->unk0.unk28.unk4.unk0.unk0[2].unk0;
            obj->unk0.unk28.unk4.unk0.unk0[2].unk4 = owner->unk0.unk28.unk4.unk0.unk0[2].unk4;
            obj->unk0.unk28.unk4.unk0.unk0[2].unk8 = owner->unk0.unk28.unk4.unk0.unk0[2].unk8;
        } else {
            func_8001846C(obj->unkDE, &sine, &cosine);
            obj->unk0.unk28.unk4.unk0.unk0[0] = owner->unk0.unk28.unk4.unk0.unk0[0];
            TILT(unk0);
            TILT(unk4);
            TILT(unk8);
        }
    }
    MODEL_POINT(obj->unk0.unk28);
    obj->unk0.unk78 = obj->unk0.unk28.unk4.unk0.unk0[2];
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        events = func_80044B34(&obj->unk0, &obj->unkC8, dt, 0) >> 1;
        while (events != 0) {
            switch (events & 0x3F) {
                case 2:
                    obj->unkE8 |= 0x8000;
                    /* fallthrough */
                case 1:
                    if (obj->unkE7 == 1) {
                        obj->unkE7 = 2;
                    }
                    break;
                case 3:
                    obj->unkE8 &= 0x7FFF;
                    break;
            }
            events >>= 6;
        }
        func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
    }
    if (!(obj->unkE8 & 4)) {
        if (obj->unkE8 & 8) {
            func_80060238(&obj->unkA0, dt, &owner->unk0, NULL, 1);
        } else if (obj->unkE7 == 0) {
            if (!(obj->unkE8 & 0x8000)) {
                if (func_80060238(&obj->unkA0, dt, &obj->unk0, &owner->unk0, !(obj->unkE8 & 0x80))
                    && (obj->unkE8 & 0x80)) {
                    obj->unkE7 = 1;
                    func_800448D8(&obj->unkC8, 1, 1, 1);
                }
            }
        } else if (obj->unkE7 == 2) {
            obj->unkE7 = 0;
            func_8005F6E8(&obj->unkA0, &obj->unk0, &owner->unk0, 1);
        }
    }
}
#undef TILT

/* The turrets' handler. */
s32 func_80039298(s32 msg, UnkStruct_80039298 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_800382B4 *owner;
    s32 i;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_80039298);
        case 2:
            func_80038754(obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 3:
        case 6:
            return 0;
        case 10:
            return obj->unkEC != (UnkStruct_800382B4 *) arg2;
        case 9:
            if (obj->unkE8 & 1) {
                break;
            }
            return 0;
        case 5:
            owner = obj->unkEC;
            if (owner->unk0.unk16 == 0x1C) {
                if (owner->unk0.unk8 != 0) {
                    for (i = 0; i < owner->unk0.unk28.unk4B; i++) {
                        if (owner->unk158.unk1[i] == obj) {
                            owner->unk158.unk1[i] = NULL;
                            break;
                        }
                    }
                }
            } else {
                owner->unk158.unk1[0] = NULL;
            }
            if (!(obj->unkE8 & 1)) {
                obj->unkEC->unk0.unk1C = -1;
            }
            break;
        case 11:
        case 14:
            if (!(obj->unkE8 & 1)) {
                switch (obj->unkEC->unk0.unk16) {
                    case 0x14:
                        func_800395A8(msg, obj->unkEC, arg2, arg3);
                        break;
                    case 0x1C:
                        func_800398EC(msg, obj->unkEC, arg2, arg3);
                        break;
                }
                return 0;
            }
            break;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

UnkStruct_80039298 *func_80039418(UnkStruct_800382B4 *owner, s32 speed, s32 angle, s32 vertex, s32 flags, s32 arg5,
                                  UnkStruct_80019C38 *model) {
    UnkStruct_8004D444 def;
    UnkStruct_80038754 rec;

    def.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_80039298;
    def.unk4 = NULL;
    def.unk8 = &rec.unk0;
    def.unkC = NULL;
    rec.unk0.unk4 = 0x15;
    rec.unk2C = model;
    rec.unk2B = flags;
    rec.unk0.unk0.unk1 = owner->unk0.unk14;
    rec.unk0.unk1D = owner->unk0.unk17;
    rec.unk0.unk1C = owner->unk0.unk18;
    rec.unk0.unk1E = 0;
    rec.unk0.unk14 = owner->unk0.unk24 & 0x7FFFDFFF;
    rec.unk0.unk18 = owner->unk0.unk1C;
    rec.unk0.unk1A = owner->unk0.unk1A;
    rec.unk24 = speed;
    rec.unk30 = owner;
    rec.unk28 = angle;
    rec.unk2A = vertex;
    rec.unk0.unk20 = arg5;
    rec.unk0.unk21 = 0;
    rec.unk0.unk1F = owner->unk0.unk19 & 0xF;
    rec.unk0.unk22 = owner->unk0.unk92;
    rec.unk0.unk23 = owner->unk0.unk93;
    func_80017668(&owner->unk0.unk28, vertex, &rec.unk0.unk8);
    return (UnkStruct_80039298 *) func_8004D444(&def);
}

/* A kind 0x14 actor from its record (message 2): one turret. */
void func_80039504(s32 msg, UnkStruct_800382B4 *obj, UnkStruct_8004D444 *def, s32 arg3) {
    UnkStruct_80039504 *rec;
    UnkStruct_80039298 *turret;
    s32 vertex;

    func_800382B4(msg, obj, (uintptr_t) def, arg3);
    rec = (UnkStruct_80039504 *) def->unk8;
    vertex = (rec->unk4C & 2) && !(rec->unk4C & 4) ? 2 : 0;
    turret = func_80039418(obj, rec->unk48 << 8, rec->unk4A, vertex, rec->unk4C,
                           rec->unk4D, def->unk4->unk4[3].unk4.unk1);
    obj->unk158.unk1[0] = turret;
    obj->unkA0.unk0 = NULL;
    obj->unk158.unk1[0]->unk0.unk24 |= 0x10;
    func_8003FA34(&obj->unk158.unk1[0]->unk0);
}

/* A turret's share of what happened to its owner: its flag 0x2000000, and
   what is left. */
#define SHARE(turret, obj)                                                          \
    if ((obj)->unk0.unk24 & 0x2000000) {                                            \
        (turret)->unk0.unk24 |= 0x2000000;                                          \
    } else {                                                                        \
        (turret)->unk0.unk24 &= ~0x2000000;                                         \
    }                                                                               \
    if ((turret)->unk0.unk20 != 0 && !((turret)->unk0.unk24 & 0x40000)) {           \
        s32 __old = (turret)->unk0.unk1C;                                           \
        (turret)->unk0.unk1C = (obj)->unk0.unk1C;                                   \
        func_8003BA50(&(turret)->unk0, __old);                                      \
    } else {                                                                        \
        (turret)->unk0.unk1C = (obj)->unk0.unk1C;                                   \
    }

/* Kind 0x14's handler. */
s32 func_800395A8(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_800382B4);
        case 2:
            func_80039504(msg, obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 3:
            if (!(obj->unk0.unk24 & 0x20)) {
                func_8002AD58(msg, &obj->unk0, arg2, arg3);
                if (obj->unk158.unk1[0] != NULL) {
                    func_8002AD58(msg, &obj->unk158.unk1[0]->unk0, arg2, arg3);
                }
            }
            return 0;
        case 6:
            func_800382B4(msg, obj, arg2, arg3);
            if (obj->unk158.unk1[0] != NULL) {
                obj->unk158.unk1[0]->unk0.unk1C = obj->unk0.unk1C;
                func_80038A00(obj->unk158.unk1[0], arg2);
            }
            return 0;
        case 9:
        case 11:
        case 14:
            func_800382B4(msg, obj, arg2, arg3);
            if (obj->unk158.unk1[0] != NULL) {
                SHARE(obj->unk158.unk1[0], obj);
            }
            return 0;
        case 5:
            if (obj->unk158.unk1[0] != NULL) {
                obj->unk158.unk1[0]->unk0.unk1C = -1;
            }
            break;
    }
    return func_800382B4(msg, obj, arg2, arg3);
}

/* A kind 0x1C actor from its record (message 2): up to four turrets. */
s32 func_800397AC(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8004D444 *def;
    UnkStruct_800397AC *rec;
    s32 i;

    func_800382B4(2, obj, arg2, arg3);
    def = (UnkStruct_8004D444 *) arg2;
    rec = (UnkStruct_800397AC *) def->unk8;
    for (i = 0; i < 4; i++) {
        if (((UnkStruct_800397AC_2 *) def->unk4)->unk1C[i].unk4.unk1 != NULL) {
            if (i > 0 && !(rec->unk4C[i] & 4)) {
                func_80060668(&rec->unk54[i - 1], &obj->unkA0);
            }
            obj->unk158.unk1[i] = func_80039418(obj, rec->unk48 << 8, rec->unk4A, i, rec->unk4C[i], rec->unk50[i],
                                                ((UnkStruct_800397AC_2 *) def->unk4)->unk1C[i].unk4.unk1);
            obj->unk158.unk1[i]->unk0.unk24 |= 0x10;
        } else {
            obj->unk158.unk1[i] = NULL;
        }
    }
    obj->unk0.unk28.unk4B = i;
    obj->unkA0.unk0 = NULL;
    return 0;
}

/* Kind 0x1C's handler. */
s32 func_800398EC(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3) {
    s32 i;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_800382B4) + 3 * SIZES_OF_POINTER;
        case 2:
            return func_800397AC(msg, obj, arg2, arg3);
        case 3:
            if (!(obj->unk0.unk24 & 0x20)) {
                func_8002AD58(msg, &obj->unk0, arg2, arg3);
                for (i = 0; i < obj->unk0.unk28.unk4B; i++) {
                    if (obj->unk158.unk1[i] != NULL) {
                        func_8002AD58(msg, &obj->unk158.unk1[i]->unk0, arg2, arg3);
                    }
                }
            }
            return 0;
        case 6:
            func_800382B4(msg, obj, arg2, arg3);
            for (i = 0; i < obj->unk0.unk28.unk4B; i++) {
                if (obj->unk158.unk1[i] != NULL) {
                    func_80038A00(obj->unk158.unk1[i], arg2);
                }
            }
            goto share;
        case 5:
            for (i = 0; i < obj->unk0.unk28.unk4B; i++) {
                if (obj->unk158.unk1[i] != NULL) {
                    if (obj->unk158.unk1[i]->unk0.unk8 != 0) {
                        func_8004D958(&obj->unk158.unk1[i]->unk0);
                    }
                    obj->unk158.unk1[i] = NULL;
                }
            }
            break;
        case 9:
        case 11:
        case 14:
            func_800382B4(msg, obj, arg2, arg3);
        share:
            for (i = 0; i < obj->unk0.unk28.unk4B; i++) {
                if (obj->unk158.unk1[i] != NULL && !(obj->unk158.unk1[i]->unkE8 & 1)) {
                    SHARE(obj->unk158.unk1[i], obj);
                }
            }
            return 0;
    }
    return func_800382B4(msg, obj, arg2, arg3);
}

/* The commands of func_80039C58's kind: 0x73. */
void func_80039BD0(UnkStruct_80039C58 *obj) {
    s32 i;
    s32 cmd;
    s32 value;

    for (i = 0; i < 4;) {
        cmd = obj->unk0.unkC[i].unk0;
        if (cmd == 0) {
            break;
        }
        value = obj->unk0.unkC[i].unk1;
        switch (cmd) {
            case 0x73:
                obj->unk11E = value;
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}

/* The handler of the kind the view goes with while it moves. */
s32 func_80039C58(s32 msg, UnkStruct_80039C58 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_80039CA4 *rec;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_80039C58);
        case 2:
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            rec = (UnkStruct_80039CA4 *) ((UnkStruct_8004D444 *) arg2)->unk8;
            obj->unk11C = rec->unk38;
            obj->unk11D = rec->unk39;
            obj->unk11E = rec->unk3A;
            obj->unk11F = rec->unk3B;
            func_80050E0C(&rec->unk24, &obj->unkA0, ((UnkStruct_8004D444 *) arg2)->unk4->unk4[2].unk4.unk1, &obj->unk0,
                          &obj->unk0.unk28.unk4.unk24);
            obj->unk0.unk24 &= 0x7FFFFFFF;
            if (obj->unk0.unk28.unk0 != NULL) {
                MODEL_POINT(obj->unk0.unk28);
            } else {
                obj->unk0.unk28.unk34 = obj->unk0.unk28.unk4.unk24;
            }
            if (!(obj->unkA0.unk3C.unk0 & 0x40)) {
                D_8009F9A0 = &obj->unk0;
            }
            return 0;
        case 6:
            if (obj->unk0.unkC[0].unk0 != 0) {
                func_80039BD0(obj);
            }
            if (func_80050D14(&obj->unkA0, arg2, &obj->unk0) != 0) {
                if (obj->unk0.unk28.unk0 != NULL) {
                    MODEL_POINT(obj->unk0.unk28);
                } else {
                    obj->unk0.unk28.unk34 = obj->unk0.unk28.unk4.unk24;
                }
            }
            if (D_8009F9A0 == &obj->unk0) {
                if (obj->unkA0.unk3C.unk0 & 0x40) {
                    D_8009F9A0 = NULL;
                }
            } else if (!(obj->unkA0.unk3C.unk0 & 0x40)) {
                D_8009F9A0 = &obj->unk0;
            }
            return 0;
        case 5:
            if (D_8009F9A0 == &obj->unk0) {
                D_8009F9A0 = NULL;
            }
            break;
        case 3:
        case 4:
        case 10:
        case 11:
        case 13:
        case 14:
            return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

/* What pushes the players, from its record (message 2). */
void func_80039E8C(s32 msg, UnkStruct_8003A844 *obj, UnkStruct_8004D444 *def, s32 arg3) {
    UnkStruct_80039E8C *rec;
    s32 i;

    func_8002AD58(msg, &obj->unk0, (uintptr_t) def, arg3);
    rec = (UnkStruct_80039E8C *) def->unk8;
    obj->unk0.unk28.unk4.unk24.unk4 = obj->unk0.unk28.unk34.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, -1);
    func_80050E0C(&rec->unk24, &obj->unkA0, def->unk4->unk4[2].unk4.unk1, &obj->unk0, &obj->unk0.unk28.unk4.unk24);
    obj->unk0.unk24 &= 0x7FFFFFFF;
    if (def->unk4->unk4[2].unk4.unk1 == NULL) {
        obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, -1) + (rec->unk24.unk4 << 4);
    }
    obj->unk134 = rec->unk38;
    obj->unk136 = (rec->unk3A << 8) / 300;
    obj->unk138 = rec->unk3C * 300 / 256;
    obj->unk13A = rec->unk3E * 300 / 256;
    obj->unk13C = rec->unk40;
    obj->unk13D = rec->unk41;
    obj->unk140 = rec->unk42;
    obj->unk13E = obj->unk138;
    if (obj->unk138 != 0 && obj->unk13A != 0) {
        obj->unk140 |= 0xC0;
    } else {
        obj->unk140 |= 0x80;
    }
    for (i = 0; i < 2; i++) {
        obj->unk11C[i].unk0 = 0;
        obj->unk11C[i].unk4 = 0;
        obj->unk11C[i].unk8 = 0;
    }
    obj->unk144 = 0x10000000 / obj->unk134;
    obj->unk141 = obj->unk0.unk21;
    obj->unk0.unk21 = 0;
}

/* Its commands: 0x6E, on or off. */
void func_8003A09C(UnkStruct_8003A844 *obj) {
    s32 i;
    s32 j;
    s32 cmd;
    s32 value;

    for (i = 0; i < 4;) {
        cmd = obj->unk0.unkC[i].unk0;
        if (cmd == 0) {
            break;
        }
        value = obj->unk0.unkC[i].unk1;
        switch (cmd) {
            case 0x6E:
                if (value == 0) {
                    obj->unk140 &= ~1;
                } else {
                    obj->unk140 |= 1;
                }
                for (j = 0; j < 2; j++) {
                    obj->unk11C[j].unk0 = 0;
                    obj->unk11C[j].unk4 = 0;
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}

/* Pushes the players within its reach, and goes along its path. */
void func_8003A160(UnkStruct_8003A844 *obj, s32 dt) {
    UnkStruct_80044610 push;
    UnkStruct_80044610 d;
    UnkStruct_80047088 *player;
    s32 i;
    s32 dist;
    s32 scale;
    s32 most;
    s32 moved;
#ifdef TARGET_PC
    UnkStruct_80044610 was;
#endif

    if (obj->unk0.unkC[0].unk0 != 0) {
        func_8003A09C(obj);
    }
    if (obj->unk140 & 0x40) {
        obj->unk13E -= dt;
        if (obj->unk13E < 0) {
            obj->unk140 ^= 0x80;
            obj->unk13E = (obj->unk140 & 0x80) ? obj->unk138 : obj->unk13A;
            if (obj->unk140 & 0x80) {
                for (i = 0; i < 2; i++) {
                    obj->unk11C[i].unk0 = 0;
                    obj->unk11C[i].unk4 = 0;
                    obj->unk11C[i].unk8 = 0;
                }
            }
        }
    }
    if ((obj->unk140 & 0x81) == 0x81) {
        obj->unk0.unk21 = obj->unk141;
        for (i = D_8009FA0C - 1; i >= 0; i--) {
            player = D_8009FA58[i];
            if (player == NULL || ((obj->unk140 & 4) && player->unkAC->unkBC != 0x10000)) {
                push.unk0 = push.unk4 = push.unk8 = 0;
            } else {
                d.unk0 = obj->unk0.unk28.unk4.unk24.unk0 - player->unk0.unk28.unk4.unk24.unk0;
                d.unk8 = obj->unk0.unk28.unk4.unk24.unk8 - player->unk0.unk28.unk4.unk24.unk8;
                d.unk4 = (obj->unk140 & 2) ? obj->unk0.unk28.unk4.unk24.unk4 - player->unk0.unk28.unk4.unk24.unk4 : 0;
                switch (obj->unk13D) {
                    case 1:
                        dist = func_8001A100(&d);
                        if (dist >= 4) {
                            s32 inv = 0x80000000U / (dist >> 1);

                            push.unk8 = MUL_FIXED16(d.unk8, inv);
                            push.unk0 = MUL_FIXED16(d.unk0, inv);
                            push.unk4 = MUL_FIXED16(d.unk4, inv);
                        } else if (obj->unk136 > 0) {
                            push.unk0 = 0;
                            push.unk4 = 0;
                            push.unk8 = 0;
                        } else {
                            push.unk0 = 0x10000;
                            push.unk4 = 0x10000;
                            push.unk8 = 0;
                        }
                        break;
                    case 2:
                        dist = 0x40000000;
                        if (ABS_SHIFT(d.unk0) >> 4 <= obj->unk134) {
                            push.unk0 = 0;
                            push.unk4 = 0;
                            dist = ABS_SHIFT(d.unk8);
                            push.unk8 = d.unk8 > 0 ? 0x10000 : -0x10000;
                        }
                        break;
                    case 3:
                        dist = 0x40000000;
                        if (ABS_SHIFT(d.unk8) >> 4 <= obj->unk134) {
                            dist = ABS_SHIFT(d.unk0);
                            push.unk0 = d.unk0 > 0 ? 0x10000 : -0x10000;
                            push.unk4 = 0;
                            push.unk8 = 0;
                        }
                        break;
                }
                if (dist >> 4 > obj->unk134) {
                    push.unk0 = 0;
                    push.unk4 = 0;
                    push.unk8 = 0;
                } else {
                    switch (obj->unk13C) {
                        case 0:
                            scale = 0x10000;
                            break;
                        case 1:
                            scale = 0x10000 - MUL_FIXED16(dist, obj->unk144);
                            break;
                        case 2:
                            scale = 0x10000 - MUL_FIXED16(dist, obj->unk144);
                            goto square;
                        case 3:
                            scale = MUL_FIXED16(dist, obj->unk144);
                            break;
                        case 4:
                            scale = MUL_FIXED16(dist, obj->unk144);
                        square:
                            scale = MUL_FIXED16(scale, scale);
                            break;
                    }
                    scale = MUL_FIXED16(scale, obj->unk136);
                    scale *= dt;
                    scale >>= 4;
                    func_8001AB78(scale, &push);
                }
            }
#ifdef TARGET_PC
            was = obj->unk11C[i];
#endif
            func_8001A6F8(&push, &obj->unk11C[i]);
#ifdef TARGET_PC
            port_frame_ease3(&was, &obj->unk11C[i], 3, 4);
#endif
            if (obj->unk136 > 0) {
                scale = obj->unk11C[i].unk8;
                most = d.unk8;
                if (ABS_SHIFT(scale) > ABS_SHIFT(most)) {
                    obj->unk11C[i].unk8 = most;
                }
                scale = obj->unk11C[i].unk0;
                most = d.unk0;
                if (ABS_SHIFT(scale) > ABS_SHIFT(most)) {
                    obj->unk11C[i].unk0 = most;
                }
                scale = obj->unk11C[i].unk4;
                most = d.unk4;
                if (ABS_SHIFT(scale) > ABS_SHIFT(most)) {
                    obj->unk11C[i].unk4 = most;
                }
            }
            player->unkAC->unkE0.unk0 += obj->unk11C[i].unk0;
            player->unkAC->unkE0.unk8 += obj->unk11C[i].unk8;
            if (obj->unk140 & 2) {
                player->unkAC->unkE0.unk4 += obj->unk11C[i].unk4;
            }
        }
    } else if (obj->unk141 != 0 && (obj->unk0.unk24 & 0x400000)) {
        func_800457B8(obj->unk0.unk8, obj->unk0.unk22);
        obj->unk0.unk21 = 0;
        obj->unk0.unk24 &= ~0x400000;
    }
    moved = 0;
    if (obj->unkA0.unk0 != NULL) {
        moved = func_80050D14(&obj->unkA0, dt, &obj->unk0);
    }
    if (moved != 0) {
        if (obj->unk0.unk28.unk0 != NULL) {
            MODEL_POINT(obj->unk0.unk28);
        } else {
            obj->unk0.unk28.unk34 = obj->unk0.unk28.unk4.unk24;
        }
    }
}

s32 func_8003A844(s32 msg, UnkStruct_8003A844 *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 1:
            return SIZES_OF(UnkStruct_8003A844);
        case 2:
            func_80039E8C(2, obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 6:
            func_8003A160(obj, arg2);
            return 0;
        default:
            return func_8002AD58(msg, &obj->unk0, arg2, arg3);
    }
}

void func_8003A8C0(UnkStruct_8002AD58 *actor, s8 arg1, struct UnkStruct_8004C324 *arg2,
                   struct UnkStruct_8003D680 *arg3) {
    UnkStruct_8004D444 def;
    UnkStruct_8003AAC8 what;

    def.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_8003B2D0;
    def.unk4 = NULL;
    def.unkC = NULL;
    def.unk8 = (UnkStruct_8002A5F4 *) &what;
    what.unk0 = actor;
    what.unkC = arg1;
    what.unk4 = arg2;
    what.unk8 = arg3;
    func_8004D4D4(&def);
}
