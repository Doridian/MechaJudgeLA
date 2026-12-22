#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "1ADB4.h"
#include "51FD8.h"
#include "13B14.h"
#include "14FA8.h"
#include "228E4.h"
#include "280BC.h"
#include "2B10C.h"
#include "2FD70.h"
#include "30BD0.h"
#include "34DB0.h"
#include "356F8.h"
#include "3D084.h"
#include "3F8F0.h"
#include "4214.h"
#include "41EA0.h"
#include "48F14.h"
#include "550BC.h"
#include "game/fixed.h"
#include "5A31C.h"
#include "73BA8.h"
#include "A874.h"
#include "text0.h"
#ifdef TARGET_PC
#include "port_game.h"
#endif

static UnkStruct_800319D4 *D_8009F6F8; /* the boxes that run a text */

/* Takes a command out of the actor's unkC. */
void func_8002A5B4(UnkStruct_8002AD58 *arg0, s32 index) {
    s32 i;

    for (i = index + 1; i < 4; i++) {
        arg0->unkC[i - 1] = arg0->unkC[i];
    }
    arg0->unkC[3].unk0 = 0;
}

/* Message 2: the base from what the actor is made from. */
void func_8002A5F4(UnkStruct_8002AD58 *obj, UnkStruct_8004D444 *def) {
    s32 i;
    s32 v;
    UnkStruct_80060F34 *list;
    UnkStruct_80019C38 *chunk;
    UnkStruct_8002A5F4 *rec;

    for (i = 3; i >= 0; i--) {
        obj->unkC[i].unk0 = 0;
    }
    rec = def->unk8;
    chunk = def->unkC;
    if (chunk != NULL) {
        obj->unk94 = chunk->unk24;
        obj->unk98 = chunk->unk28;
        obj->unk9C = chunk->unk2C;
    } else {
        obj->unk9C = obj->unk94 = obj->unk98 = NULL;
    }
    obj->unk92 = rec->unk22;
    obj->unk93 = rec->unk23;
    obj->unk18 = rec->unk1C;
    obj->unk14 = rec->unk0.unk0;
    obj->unk17 = rec->unk1D;
    obj->unk16 = rec->unk4;
    v = rec->unk1F;
    v -= 0xF;
    obj->unk19 = ((v >> 31) & v) + 0xF;
    obj->unk20 = rec->unk20;
    obj->unk21 = rec->unk21;
    obj->unk22 = -1;
    obj->unk1C = rec->unk18;
    obj->unk1A = rec->unk1A;
    obj->unk23 = rec->unk1E;
    obj->unk24 = rec->unk14;
    obj->unk1E = obj->unk1C;
    obj->unk24 &= ~0x400000;
    if (obj->unk24 & 0x80) {
        obj->unk24 |= 0x1000000;
    }
    list = def->unk4;
    if (list != NULL) {
        chunk = list->unk4[0].unk4.unk1;
        func_80013BD8(&obj->unk28, chunk != NULL ? (UnkStruct_8003CDAC *) chunk->unk0 : NULL, obj->unk24);
        chunk = list->unk4[1].unk4.unk1;
        if (chunk != NULL) {
            obj->unk74 = (UnkStruct_8003CDAC *) chunk->unk0;
        } else {
            obj->unk74 = NULL;
        }
    } else {
        obj->unk74 = NULL;
        obj->unk28.unk0 = NULL;
        obj->unk28.unk40 = 0;
        obj->unk28.unk44 = 0;
        obj->unk28.unk46 = 0;
        obj->unk28.unk4A = 0;
    }
    obj->unk28.unk4.unk24 = rec->unk8;
    obj->unk28.unk34 = rec->unk8;
    obj->unk78.unk0 = 0;
    obj->unk78.unk4 = 0;
    obj->unk78.unk8 = 0;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk90 = 0x7F00;
#ifdef TARGET_PC
    obj->unk8C = port_unset("hit", 0); /* (never set, but a player's) */
#endif
    func_8003FA34(obj);
}

/* The actor goes (message 4): 0 if it was going already.  arg2: what its
   unk20 makes; arg1: its text (3D084's func_8004D958). */
s32 func_8002A810(UnkStruct_8002AD58 *obj, u8 arg1, u8 arg2) {
    UnkStruct_8003D680 desc;
    UnkStruct_8003D680 *p;
    UnkStruct_8002AD58 *by;
    s32 kind;

    if (obj->unk24 & 0x1000000) {
        return 0;
    }
    obj->unk24 |= 0x1000010;
    by = NULL;
    if (obj->unk8C != 0) {
        by = func_8004D664(obj->unk8C & 0x3FFFFFFF);
    }
    if (obj->unk20 != 0) {
        p = NULL;
        if (by != NULL && (kind = by->unk16) == 2) {
            s32 x;

            desc.unk49 = kind;
            x = by->unk78.unk0;
            /* fake: a use of kind as late as this keeps it out of $v1, x's register */
            __asm__("" : "=r"(x) : "0"(x), "r"(kind));
            desc.unk4.unk4 = by->unk78.unk4;
            desc.unk4.unk8 = by->unk78.unk8;
            desc.unk40 = by->unk1A;
            desc.unk4.unk0 = x;
            p = &desc;
        }
        if (arg2) {
            func_8003B898(obj->unk20, obj, p, (obj->unk19 >> 3) & 0x1E, 2);
        }
    }
    if (obj->unk74 != NULL) {
        func_80031690(obj);
    }
    if (arg1) {
        func_8004D958(obj);
    }
    return 1;
}

/* Message 9: hit by what went off near it; how much. */
s32 func_8002A940(UnkStruct_8002AD58 *obj, UnkStruct_800410BC *msg) {
    s32 hit;
    s32 old;

    hit = msg->unkE;
    if (hit > 0) {
        old = obj->unk1C;
        obj->unk1C -= hit;
        if (obj->unk1C < 0) {
            if (msg->unk8 != NULL) {
                obj->unk8C = msg->unk8->unk8;
            }
        } else if (obj->unk20 != 0 && !(obj->unk24 & 0x40000)) {
            func_8003BA50(obj, old);
        }
        obj->unk24 |= 0x2000000;
        if (obj->unk94 != NULL) {
            func_80069D68(obj->unk94, obj->unk1C < 0, msg->unk0 & 0x7FFF, obj);
        }
    }
    return hit;
}

/* Messages 0xB (hit by an actor) and 0xE (`hit` is an UnkStruct_8003C9FC
   then). */
s32 func_8002AA1C(s32 msg, UnkStruct_8002AD58 *obj, UnkStruct_8002AD58 *hit) {
    s32 power;
    s32 key;
    s32 old;
    s32 kind;

    if (obj->unk24 & 0x80) {
        return 0;
    }
    if (msg == 0xE) {
        power = (s16) ((UnkStruct_8003C9FC *) hit)->unk4;
        key = ((UnkStruct_8003C9FC *) hit)->unk0;
    } else {
        power = (s16) hit->unk1A;
        key = hit->unk14;
    }
    key &= 0x7FFF;
    if (power > 0) {
        obj->unk24 |= 0x2000000;
        old = obj->unk1C;
        obj->unk1C -= power;
        if (msg == 0xE) {
            kind = (u8) ((UnkStruct_8003C9FC *) hit)->unk6;
            if (kind >= 2) {
                obj->unk19 |= (kind << 3) & 0x7F0;
            }
        } else {
            obj->unk19 &= 0xF;
        }
        if (obj->unk1C < 0) {
            if (msg == 0xE) {
                hit = ((UnkStruct_8003C9FC *) hit)->unk8;
                if (hit != NULL) {
                    obj->unk8C = hit->unk8 | 0x40000000;
                }
            } else {
                obj->unk8C = hit->unk8;
            }
        } else if (obj->unk20 != 0 && !(obj->unk24 & 0x40000)) {
            func_8003BA50(obj, old);
        }
        if (obj->unk94 != NULL) {
            func_80069D68(obj->unk94, obj->unk1C < 0, key, obj);
        }
    }
    return 0;
}

/* Message 0xC: a value of the actor's, by number. */
s32 func_8002AB8C(UnkStruct_8002AD58 *obj, u32 what) {
    s32 i;
    s32 d;
    s32 best;

    switch (what) {
    case 0:
        return obj->unk1C;
    case 1:
        return obj->unk28.unk4.unk24.unk0;
    case 2:
        return obj->unk28.unk4.unk24.unk4;
    case 3:
        return obj->unk28.unk4.unk24.unk8;
    case 4:
        return obj->unk84;
    case 5:
        best = 0x7FFFFFFF;
        for (i = 0; i < 2; i++) {
            d = func_8001A4E8(&obj->unk28.unk34, &D_8009FA58[i]->unk0.unk28.unk34)
                - (obj->unk28.unk40 + D_8009FA58[i]->unk0.unk28.unk40);
            if (d < best) {
                best = d;
            }
        }
        return best - ((best >> 31) & best);
    case 7:
        return obj->unk17;
    case 8:
        return obj->unk18;
    case 6:
    case 9:
    default:
        return 0;
    }
}

/* Message 3: draws the actor's model; whether it shows. */
s32 func_8002ACB4(UnkStruct_8002AD58 *obj, u8 arg1) {
    u8 shows;

    if (obj->unk28.unk0 != NULL) {
        if (obj->unk92 != 0 || obj->unk93 != 0) {
            func_80013AA0(obj->unk92, obj->unk93);
        }
        shows = func_80017508(&obj->unk28, (u32 *) &obj->unk24, arg1);
        if (obj->unk92 != 0 || obj->unk93 != 0) {
            func_80013AA0(0, 0);
        }
        return shows;
    }
    return 0;
}

s32 func_8002AD58(s32 msg, UnkStruct_8002AD58 *obj, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002AD58);
        case 2:
            func_8002A5F4(obj, (UnkStruct_8004D444 *) arg2);
            /* fall through */
        case 5:
        case 6:
        case 7:
        case 8:
        case 0xD:
        none:
            return 0;
        case 3:
            if (obj->unk24 & 0x20) {
                goto none;
            }
            return func_8002ACB4(obj, 1);
        case 4:
            return func_8002A810(obj, 1, 1);
        case 9:
            return func_8002A940(obj, (UnkStruct_800410BC *) arg2);
        case 0xB:
        case 0xE:
            return func_8002AA1C(msg, obj, (UnkStruct_8002AD58 *) arg2);
        case 0xC:
            return func_8002AB8C(obj, arg2);
        case 0xA:
        case 0x10:
            return 1;
        case 0xF:
            return ratan2(obj->unk78.unk0, obj->unk78.unk8) & 0xFFF;
    }
    return -1;
}

ActorHandler func_8002AE54(s32 kind) {
    switch (kind) {
        case 0x50:
            return (ActorHandler) func_80039C58;
        case 9:
            return (ActorHandler) func_80032F3C;
        case 0x25:
            return (ActorHandler) func_800357C0;
        case 1:
            return (ActorHandler) func_8005908C;
        case 5:
            return (ActorHandler) func_800382B4;
        case 6:
        case 8:
        case 0x1E:
        case 0x21:
        case 0x24:
            return (ActorHandler) func_8002D664;
        case 0xA:
            return (ActorHandler) func_80041B6C;
        case 0xB:
            return (ActorHandler) func_8002DEA8;
        case 0xC:
            return (ActorHandler) func_80041C6C;
        case 0xD:
            return (ActorHandler) func_8002DB9C;
        case 0x10:
            return (ActorHandler) func_8003015C;
        case 0x20:
            return (ActorHandler) func_80030960;
        case 0x14:
            return (ActorHandler) func_800395A8;
        case 0x19:
            return (ActorHandler) func_8002F7C8;
        case 0x1B:
            return (ActorHandler) func_8002ED7C;
        case 0x1A:
            return (ActorHandler) func_8002C3F0;
        case 0x1C:
            return (ActorHandler) func_800398EC;
        case 0x1D:
            return (ActorHandler) func_80030D3C;
        case 0x1F:
            return (ActorHandler) func_8003A844;
        case 0x22:
            return (ActorHandler) func_80042330;
        case 0x23:
            return (ActorHandler) func_800426A8;
        case 0xE:
        case 0x26:
            return (ActorHandler) func_8003151C;
    }
    return NULL;
}

void func_8002AF94(s32 msg, UnkStruct_8002C3F0 *obj, UnkStruct_8004D444 *def, s32 arg3) {
    UnkStruct_8002AF94 *rec;

    func_800382B4(msg, (UnkStruct_800382B4 *) obj, (uintptr_t) def, arg3);
    obj->unk15E = 0;
    func_800448D8(&obj->unkC8, 0, 1, 0);
    rec = (UnkStruct_8002AF94 *) def->unk8;
    obj->unk160 = rec->unk4F;
    obj->unk15F = rec->unk48;
    obj->unk162 = 0;
    obj->unk163 = rec->unk49 | 1;
    obj->unk164 = rec->unk4A;
    obj->unk165 = rec->unk4B;
    obj->unk166 = rec->unk4C;
    obj->unk167 = rec->unk4E;
    obj->unk158 = obj->unkDC.unk30;
#ifdef TARGET_PC
    obj->unk15C = port_unset("turn", 0); /* (never set; 0 of most on the PlayStation) */
#endif
    obj->unk15A = obj->unkA0.unkA - (u32) func_80019668() % (u32) (obj->unkA0.unkA >> 1);
    switch (obj->unk15F) {
        case 0:
        case 3:
            if (!(obj->unk160 & 1)) {
                obj->unkDC.unk30 >>= 2;
            }
            if (obj->unkDC.unk32 > obj->unkDC.unk30) {
                obj->unkDC.unk32 = obj->unkDC.unk30;
            }
            break;
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
    }
}

/* Another animation; 0x3A, one of ten at random (0x43 is 0x44): with
   0x40, 0x41, 0x42 or 0x44 nothing is left of it. */
void func_8002B0EC(UnkStruct_8002C3F0 *obj, s32 index) {
    if (obj->unk15E != index) {
        obj->unk15E = index;
        obj->unk162 = index == obj->unk164;
        if (index == 0x3A) {
            index = (u32) func_80019668() % 10 + 0x3A;
            if (index == 0x43) {
                index = 0x44;
            }
            if ((index >= 0x40 && index <= 0x42) || index == 0x44) {
                obj->unk0.unk74 = NULL;
            }
        }
        func_800448D8(&obj->unkC8, index, 1, 1);
    }
}

void func_8002B1AC(UnkStruct_8002C3F0 *obj) {
    if (obj->unkDC.unk30 != obj->unk158) {
        obj->unkDC.unk30 = obj->unk158;
    }
    obj->unkDC.unk32 = obj->unkDC.unk30;
}

void func_8002B1D0(UnkStruct_8002C3F0 *obj) {
    obj->unkDC.unk32 = obj->unkDC.unk30;
}

/* Another state (unk15F): whether it is in it now. */
u8 func_8002B1DC(UnkStruct_8002C3F0 *obj, s32 state, UnkStruct_8002AD58 *other) {
    UnkStruct_800A2210 *path;
    UnkStruct_80050DAC *at;
    UnkStruct_80050DAC *node;
    s32 least;
    s32 best;
    s32 i;
    s32 d;
    s32 dz;
    s32 dx;
    s32 dist;

    if (obj->unk15F == 7 || obj->unk15F == 8) {
        return 0;
    }
    switch (state) {
        case 0:
            obj->unk15F = 0;
            if (!(obj->unk160 & 1)) {
                obj->unkDC.unk30 = obj->unk158 >> 2;
            }
            if (obj->unkDC.unk32 > obj->unkDC.unk30) {
                obj->unkDC.unk32 = obj->unkDC.unk30;
            }
            obj->unkDC.unk3C.unk0 &= 0xF0FFFFFF;
            break;
        case 1:
            if (other == NULL) {
                return 0;
            }
            if (obj->unk15F == 2) {
                return 0;
            }
            if (obj->unk0.unk1C < 5) {
                return 0;
            }
            if (obj->unkA0.unk18 == NULL || (obj->unkA0.unk18 != other && obj->unk15F != 1)) {
                obj->unkA0.unk18 = other;
                obj->unkA0.unk1C = other->unk8;
                switch (obj->unkDC.unk3C.unk1[3] & 0xF) {
                    case 1:
                    case 2:
                        break; /* (two groups: with one there is no table) */
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        break;
                    case 0:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                        obj->unkDC.unk3C.unk0 = (obj->unkDC.unk3C.unk0 & 0xF0FFFFFF) | 0x2000000;
                        obj->unkDC.unk42 = other->unk14 & 0x7FFF;
                        break;
                }
            }
            obj->unk15F = 1;
            func_8002B1AC(obj);
            return 1;
        case 5:
            obj->unkDC.unk32 = 0;
            break;
        case 6:
            least = 0x7FFF0000;
            best = -1;
            path = obj->unkDC.unk0;
            at = &path->unk4[obj->unkDC.unk44];
            for (i = path->unk2 - 1; i >= 0; i--) {
                if ((path->unk4[i].unk0.unk1[0] & 1) && !(path->unk4[i].unk0.unk1[0] & 2)) {
                    node = &path->unk4[i];
                    d = node->unk6 - at->unk6;
                    dx = node->unkA - at->unkA;
                    dz = ABS_SHIFT(d);
                    dist = dz + ABS_SHIFT(dx);
                    if (dist < least) {
                        least = dist;
                        best = i;
                    }
                }
            }
            if (best < 0) {
                return 0;
            }
            obj->unkDC.unk42 = best;
            obj->unk15F = 6;
            obj->unkDC.unk3C.unk0 = (obj->unkDC.unk3C.unk0 & 0xF0FFFFFF) | 0x6000000;
            func_8002B1AC(obj);
            return 1;
        case 7:
            obj->unk15F = 7;
            func_8002B0EC(obj, 0x3A);
            obj->unk0.unk24 |= 1;
            func_8003B898(obj->unk0.unk20, &obj->unk0, NULL, (obj->unk0.unk19 >> 3) & 0x1E, 0);
            break;
    }
    return 1;
}

/* Its commands: 0x5A, a state; 0x5B, whether it goes at its whole speed. */
void func_8002B4B4(UnkStruct_8002C3F0 *obj) {
    s32 i;
    s32 what;
    s32 arg;

    i = 0;
    while (i < 4) {
        what = obj->unk0.unkC[i].unk0;
        if (what == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (what) {
            case 0x5A:
                obj->unk15F = arg;
                func_8002B1DC(obj, arg, NULL);
                break;
            case 0x5B:
                if (arg != 0) {
                    obj->unk160 &= ~1;
                } else {
                    obj->unk160 |= ~1; /* (sic) */
                    func_8002B1AC(obj);
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}

/* Turns it towards an angle, further than 0x40. */
void func_8002B588(UnkStruct_8002C3F0 *obj, s32 angle, s32 dt) {
    s32 now;
    s32 diff;
    s32 step;
    s32 size, dt2;

    now = obj->unk15C;
    angle -= now;
    diff = ABS_SHIFT(angle);
    if (diff > 0x40) {
        diff = angle & 0xFFF;
        if (diff > 0x800) {
            diff -= 0x1000;
        }
        step = (dt * 0x600) >> 8;
        size = ABS_SHIFT(diff);
        if (size < step) {
            step = size;
        }
        if (diff < 0) {
            step = -step;
        }
        now = (now + step) & 0xFFF;
        obj->unk15C = now;

        func_800188D0(obj->unk15C, 0, 0, &obj->unk0.unk28.unk4.unk0);
        func_80010750(&obj->unk0.unk28.unk4);
        func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
        obj->unk0.unk78 = obj->unk0.unk28.unk4.unk0.unk0[2];
        if (obj->unk162 == 0) {
            func_8002B0EC(obj, obj->unk167);
            func_80044B34(&obj->unk0, &obj->unkC8, dt, 0);
            func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
        }
    }
}

/* Turns it towards an actor; once it faces it, it stands. */
void func_8002B6C8(UnkStruct_8002C3F0 *obj, UnkStruct_8002AD58 *other, s32 dt) {
    UnkStruct_80044610 d;
    s32 angle;
    s32 diff;

    d.unk0 = other->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
    d.unk4 = other->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
    d.unk8 = other->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
    angle = ratan2(d.unk0, d.unk8) & 0xFFF;
    diff = angle - obj->unk15C;
    if (ABS_SHIFT(diff) > 0x40) {
        func_8002B588(obj, angle, dt);
    } else if (obj->unk15E != obj->unk164) {
        func_8002B0EC(obj, obj->unk164);
    }
}

void func_8002B784(UnkStruct_8002C3F0 *obj, s32 dt, s32 arg2) {
    UnkStruct_80044610 d;
    UnkStruct_8002AD58 *target;
    s32 time;
    s32 got;
    s32 dist;
    s32 diff;
    u8 seen;
    u8 stop;
    u32 flags;
    s32 how;

    func_8002B4B4(obj);
    if (obj->unk162 != 0 && obj->unk15E != obj->unk164 && obj->unk15E != obj->unk164 + 1) {
        obj->unk162 = 0;
    }
    if (obj->unk15E == obj->unk167) {
        time = dt * 21;
    } else if (obj->unk162 != 0 || obj->unk15F == 7 || obj->unk15F == 8) {
        time = dt;
    } else {
        time = obj->unk0.unk84 * dt;
    }
    got = func_80044B34(&obj->unk0, &obj->unkC8, time, 0) >> 1;
    while (got != 0) {
        switch (got) {
            case 1:
                if (func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 0)) {
                    obj->unk162 = 2;
                    func_800448D8(&obj->unkC8, obj->unk164 + 1, 1, 1);
                }
                break;
            case 2:
                obj->unk162 = 1;
                func_8005F6E8(&obj->unkA0, &obj->unk0, &obj->unk0, 1);
                break;
            case 3:
                func_8002A810(&obj->unk0, 1, 1);
                return;
        }
        got >>= 6;
    }
    func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
    if (obj->unk162 == 0 && !(obj->unk15F == 7 || obj->unk15F == 8)) {
        func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 1);
    }
    if (obj->unk15F == 7 || obj->unk15F == 8) {
        if (obj->unk15F == 7) {
            return;
        }
    }
    func_8003802C(6, (UnkStruct_800382B4 *) obj, dt);
    if (obj->unk15F != 6 && obj->unkA0.unk20 == 0) {
        func_8002B1DC(obj, 6, NULL);
    }
    target = obj->unkA0.unk18;
    seen = 0;
    if (target != NULL) {
        seen = target->unk8 == obj->unkA0.unk1C;
    }
    if (seen) {
        d.unk0 = target->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
        d.unk4 = target->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
        d.unk8 = target->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
        dist = func_8001A100(&d) - (target->unk28.unk40 + obj->unk0.unk28.unk40);
    }
    if (obj->unkDC.unk3C.unk0 & 0x40) {
        if (obj->unkDC.unk46 < -1) {
            if (obj->unk15F != 5) {
                func_8002B1DC(obj, 5, target);
            }
            if (seen) {
                func_8002B6C8(obj, target, dt);
            } else {
                func_8002B0EC(obj, 0);
            }
        } else if (obj->unkDC.unk32 > 0) {
            if (obj->unk15C != obj->unkDC.unk4E) {
                func_8002B588(obj, obj->unkDC.unk4E, dt);
                diff = obj->unk15C - obj->unkDC.unk4E;
                if (ABS_SHIFT(diff) <= 0x40) {
                    obj->unk15C = obj->unkDC.unk4E;
                }
            } else {
                obj->unkDC.unk3C.unk0 &= ~0x40;
                obj->unk0.unk84 = 0;
                func_80037EB4((UnkStruct_800382B4 *) obj);
                func_8002B0EC(obj, obj->unk165);
            }
        } else if (obj->unk15F != 5) {
            if (!seen || dist > obj->unkA0.unkA << 4) {
                if (obj->unk15F == 1) {
                    func_8002B1DC(obj, 0, target);
                }
                func_8002B1D0(obj);
            } else if (obj->unk162 != 2) {
                func_8002B6C8(obj, target, dt);
            }
        }
    } else {
        stop = 0;
        if ((obj->unk15F == 1 || obj->unk15F == 4 || obj->unk15F == 0) && seen && dist <= obj->unk15A << 4
            && !(obj->unkDC.unk3C.unk0 & 0x40) && !(obj->unk160 & 0x80)) {
            if (obj->unk0.unk84 == 0) {
                if (obj->unk15F == 0) {
                    func_8002B1DC(obj, 1, target);
                }
                obj->unk0.unk84 = 0;
                obj->unkDC.unk32 = 0;
                obj->unkDC.unk3C.unk0 |= 0x40;
                obj->unk15C = obj->unkDC.unk4E;
                func_8002B6C8(obj, target, dt);
            } else {
                obj->unkDC.unk32 = 0;
            }
            stop = 1;
        }
        if (!stop && obj->unkDC.unk32 == 0) {
            obj->unkDC.unk32 = obj->unkDC.unk30;
        }
    }
    if (!(obj->unk160 & 2) && obj->unk0.unk1C < 5 && obj->unk15F != 7 && obj->unk15F != 4 && obj->unk15F != 6) {
        if (!func_8002B1DC(obj, 6, NULL)) {
            flags = obj->unkDC.unk3C.unk0;
            how = (flags >> 24) & 0xF;
            if (how >= 1 && how <= 6) {
                obj->unkDC.unk3C.unk0 = (flags & 0xF0FFFFFF) | ((how + 8) << 24);
            }
            obj->unk15F = 2;
            func_8002B1AC(obj);
        }
    }
    switch (obj->unk15F) {
        case 0:
            if (seen) {
                func_8002B1DC(obj, 1, target);
            }
            if (obj->unkDC.unk32 == 0) {
                obj->unkDC.unk32 = obj->unkDC.unk30;
            }
            break;
        case 1:
            if (!seen) {
                func_8002B1DC(obj, 0, NULL);
            }
            break;
        case 2:
            if (obj->unkDC.unk5C == NULL) {
                func_8002B1DC(obj, 0, NULL);
            } else if (obj->unk0.unk84 < obj->unk158) {
                func_8002B1AC(obj);
            }
            break;
        case 3:
            if ((obj->unkDC.unk3C.unk0 >> 24) & 0xF) {
                obj->unkDC.unk3C.unk0 &= 0xF0FFFFFF;
            }
            break;
        case 4:
            break;
        case 5:
            if (seen) {
                func_8002B1DC(obj, 1, target);
            } else if (!(obj->unkDC.unk3C.unk0 & 0x40)) {
                if (obj->unk0.unk84 == 0) {
                    obj->unkDC.unk3C.unk0 |= 0x40;
                }
                if (obj->unkDC.unk32 != 0) {
                    obj->unkDC.unk32 = 0;
                }
            }
            break;
        case 6:
            if (obj->unkDC.unk48 == obj->unkDC.unk42) {
                if (obj->unkA0.unk20 >= 0) {
                    obj->unkA0.unk20 = obj->unkA0.unk0->unk0.unk4;
                }
                obj->unk0.unk1C = obj->unk0.unk1E;
                func_8002B1DC(obj, 0, NULL);
            }
            break;
    }
    if (obj->unkDC.unk3C.unk0 & 0x40) {
        if (obj->unk15E != obj->unk167) {
            if (seen) {
                if (obj->unk15E != obj->unk164) {
                    func_8002B0EC(obj, obj->unk164);
                }
            } else if (obj->unk15E != 0) {
                func_8002B0EC(obj, 0);
            }
        }
    } else if (!(obj->unk160 & 1) && obj->unk0.unk84 <= (obj->unk158 >> 2) + 2) {
        if (obj->unk15E != obj->unk165) {
            func_8002B0EC(obj, obj->unk165);
        }
    } else if (obj->unk15E != obj->unk166) {
        func_8002B0EC(obj, obj->unk166);
    }
}

/* An actor hit it: it runs, or goes for it if it matters more (unk19). */
void func_8002BFB4(UnkStruct_8002C3F0 *obj, UnkStruct_8002AD58 *other) {
    if (obj == NULL || obj->unk0.unk1C < 0 || other == NULL || other->unk8 < 0 || other->unk18 == obj->unk0.unk18
        || obj->unkA0.unk20 == 0) {
        return;
    }
    if (obj->unk15F == 4 && obj->unkA0.unk18 != NULL) {
        return;
    }
    if (!(obj->unk160 & 2) && obj->unk0.unk1C < 5 && obj->unk15F != 4) {
        if (obj->unk15F != 2 || obj->unkDC.unk5C == NULL || (obj->unkDC.unk5C->unk19 & 0xF) < (other->unk19 & 0xFU)) {
            func_8002B1DC(obj, 1, other);
            obj->unk15F = 2;
            obj->unkDC.unk3C.unk0 = (obj->unkDC.unk3C.unk0 & 0xF0FFFFFF) | 0xA000000;
            obj->unkDC.unk42 = other->unk14 & 0x7FFF;
            obj->unkDC.unk5C = other;
            obj->unkDC.unk60 = other->unk8;
            func_8002B1AC(obj);
        }
    } else if (obj->unk15F == 0) {
        func_8002B1DC(obj, 1, other);
    } else if (obj->unk15F == 1) {
        if (obj->unkA0.unk18 != NULL && (obj->unkA0.unk18->unk19 & 0xF) < (other->unk19 & 0xFU)) {
            obj->unkA0.unk18 = other;
            obj->unkA0.unk1C = other->unk8;
        }
    }
}

/* It dies: in pieces, away from a player that hit it, or falling down. */
void func_8002C174(UnkStruct_8002C3F0 *obj) {
    UnkStruct_8003D680 desc;
    UnkStruct_8002AD58 *by;
    s32 how;
    s32 dz;
    u8 index;
    s32 fall;

    if (obj->unk0.unk8C != 0) {
        by = func_8004D664(obj->unk0.unk8C & 0x3FFFFFFF);
    } else {
        by = NULL;
    }
    if (by != NULL && (by->unk16 == 1 || by->unk16 == 0x12) && !(obj->unk0.unk8C & 0x40000000)) {
        desc.unk49 = 2;
        dz = obj->unk0.unk28.unk34.unk0 - by->unk28.unk34.unk0;
        desc.unk4.unk4 = obj->unk0.unk28.unk34.unk4 - by->unk28.unk34.unk4;
        desc.unk4.unk8 = obj->unk0.unk28.unk34.unk8 - by->unk28.unk34.unk8;
        desc.unk4.unk0 = dz;
        func_8001A180(&desc.unk4);
        desc.unk40 = 50;
        index = func_8003B7D8(&obj->unk0);
        if (index == 0) {
            index = 0x5B;
        }
        func_800402DC(&obj->unk0, index, &desc, 0, NULL);
        obj->unk0.unk20 = 0;
        func_8002A810(&obj->unk0, 1, 1);
        return;
    }
    how = (obj->unk0.unk19 >> 3) & 0x1E;
    if (how >= 2 || obj->unk0.unk1C > -(obj->unk0.unk1E * 4)) {
        switch (how) {
            case 4:
                fall = 0x41;
                switch (func_80019668() & 3) {
                    case 0:
                        fall = 0x42;
                        break;
                    case 1:
                        fall = 0x44;
                        break;
                }
                func_8002B0EC(obj, fall);
                func_8002B1DC(obj, 7, NULL);
                break;
            case 8:
                obj->unk15F = 7;
                obj->unk0.unk24 |= 1;
                func_8002B0EC(obj, 0x2A);
                func_800402DC(&obj->unk0, 0xD2, NULL, 0, NULL);
                break;
            default:
                func_8002B1DC(obj, 7, NULL);
                break;
        }
    } else {
        index = func_8003B7D8(&obj->unk0);
        if (index == 0) {
            index = 0x5B;
        }
        obj->unk0.unk20 = 0;
        func_800402DC(&obj->unk0, index, NULL, 0, NULL);
        func_8002A810(&obj->unk0, 1, 1);
    }
}

void func_8002C3B0(s32 msg, UnkStruct_8002C3F0 *obj, UnkStruct_8002AD58 *other, s32 arg3) {
    func_800379D4(msg, (UnkStruct_800382B4 *) obj, (UnkStruct_800382B4 *) other, arg3);
    func_8002BFB4(obj, other);
}

s32 func_8002C3F0(s32 msg, UnkStruct_8002C3F0 *obj, uintptr_t arg2, s32 arg3) {
    s32 r;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002C3F0);
        case 2:
            func_8002AF94(msg, obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 0xD:
            func_80037B28(msg, (UnkStruct_800382B4 *) obj, arg2);
            return 0;
        case 0xB:
            if (obj->unk15F != 7) {
                func_8002C3B0(msg, obj, (UnkStruct_8002AD58 *) arg2, arg3);
            }
            return 0;
        case 0xE:
            if (obj->unk15F != 7) {
                func_8002AD58(msg, &obj->unk0, arg2, arg3);
                func_8002BFB4(obj, ((UnkStruct_8003C9FC *) arg2)->unk8);
            }
            return 0;
        case 9:
            if (obj->unk15F != 7) {
                r = func_8002AD58(msg, &obj->unk0, arg2, arg3);
                if (r > 0) {
                    func_8002BFB4(obj, ((UnkStruct_800410BC *) arg2)->unk8);
                }
            }
            return r;
        case 4:
            if (obj->unk15F != 7) {
                func_8002C174(obj);
            }
            return 0;
        case 6:
            func_8002B784(obj, arg2, arg3);
            return 0;
        case 3:
            return func_8002ACB4(&obj->unk0, obj->unk163);
        case 0xC:
            if (arg2 == 6) {
                return obj->unkDC.unk42;
            }
            break;
        case 0x10:
            return obj->unk163;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

void func_8002C584(UnkStruct_8002D664 *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_8004D444 base;
    struct {
        u32 unk0;
        UnkStruct_80060FAC unk4[2];
    } list;
    UnkStruct_80060FAC saved[2];
    UnkStruct_8002C584 *rec;
    UnkStruct_8004D444 *d;
    s32 i;
    s32 j;
    s32 k;
    u8 bar;
    u8 unk21;
    u8 kind;
    s32 angle;

    rec = (UnkStruct_8002C584 *) def->unk8;
    d = def;
    bar = rec->unk0.unk20;
    if (rec->unk40 & 0x80) {
        rec->unk0.unk20 = 0;
    }
    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    if (rec->unk0.unk4 == 8 || rec->unk0.unk4 == 0x21 || rec->unk0.unk4 == 0x24) {
        UnkStruct_80060F34 *models = d->unk4;
        UnkStruct_80060F34 *own;

        base.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_8002DEA8;
        base.unk4 = (UnkStruct_80060F34 *) &list;
        base.unkC = NULL;
        base.unk8 = &rec->unk0;
        unk21 = rec->unk0.unk21;
        rec->unk0.unk20 = rec->unk40 & 0x40 ? 0 : bar;
        rec->unk0.unk21 = 0;
        list.unk4[0] = models->unk4[2];
        list.unk4[1] = models->unk4[3];
        obj->unk104 = (UnkStruct_8002DEA8 *) func_8004D444(&base);
        obj->unk104->unkB4 = obj;
        obj->unk104->unk0.unk24 |= 0x200000;
        obj->unk104->unk0.unk24 |= 0x800000;
        obj->unk0.unk24 |= 0x800000;
        kind = rec->unk0.unk4;
        if (kind == 0x21) {
            angle = rec->unk38;
            rec->unk38 = rec->unk42;
            own = d->unk4;
            saved[0] = own->unk4[0];
            saved[1] = own->unk4[1];
            own->unk4[0] = own->unk4[4];
            own->unk4[1] = own->unk4[5];
            rec->unk0.unk4 = 6;
            obj->unk100 = (UnkStruct_8002D664 *) func_8004D444(d);
            rec->unk38 = angle;
            rec->unk0.unk4 = kind;
            obj->unk100->unk100 = obj;
            obj->unk100->unk104 = obj->unk104;
            obj->unk100->unk0.unk24 |= 0x800000;
            func_80017668(&obj->unk104->unk0.unk28, 1, &obj->unk100->unk0.unk28.unk4.unk24);
            func_80010750(&obj->unk100->unk0.unk28.unk4);
            func_80010234(&obj->unk100->unk0.unk28.unk0->unk34->unk8[obj->unk100->unk0.unk28.unk48].unk0,
                          &obj->unk100->unk0.unk28.unk34, 1);
        } else {
            obj->unk100 = NULL;
        }
        rec->unk0.unk21 = unk21;
        if (rec->unk0.unk4 == 0x24) {
            obj->unkF6 = rec->unk48;
            obj->unkF7 = rec->unk49;
            obj->unkF8 = rec->unk4A;
            obj->unkF9 = rec->unk4B;
            obj->unkFA = rec->unk4C;
            obj->unkFB = rec->unk4D;
            obj->unkFC = rec->unk4E;
            obj->unkFE = 0;
            obj->unk0.unk24 |= 1;
        }
    } else {
        obj->unk104 = NULL;
        obj->unk100 = NULL;
        if (rec->unk0.unk4 == 0x1E) {
            UnkStruct_8002C584_108 *models = (UnkStruct_8002C584_108 *) def->unk4;

            obj->unk108[0] = models->unk4.unk4.unk1 != NULL ? (UnkStruct_8003CDAC *) models->unk4.unk4.unk1->unk0 : NULL;
            for (i = 1; i < 4; i++) {
                obj->unk108[i] = models->unk14[i - 1].unk4.unk1 != NULL
                                     ? (UnkStruct_8003CDAC *) models->unk14[i - 1].unk4.unk1->unk0 : NULL;
            }
        }
    }
    rec->unk0.unk20 = bar;
    obj->unkDF = 0;
    if (rec->unk40 & 1) {
        obj->unkDF = 0x10;
    }
    if (rec->unk40 & 2) {
        obj->unkDF |= 8;
    }
    func_800188D0(rec->unk38, 0, 0, &obj->unk0.unk28.unk4.unk0);
    obj->unkF2 = obj->unkEC = rec->unk38;
    obj->unkF4 = 0;
    if (rec->unk40 & 4 || rec->unk40 & 1) {
        obj->unkE8 = ((rec->unk3C << 4) / 218) >> 4;
        obj->unkEA = rec->unk3E;
        obj->unkDF |= 1;
        obj->unkF0 = 0;
        obj->unkE0 = NULL;
        obj->unkDE = rec->unk35;
        obj->unkDC = rec->unk36;
    }
    if (rec->unk40 & 8) {
        obj->unkE8 = ((rec->unk3C << 4) / 300) >> 4;
        obj->unkF0 = rec->unk38;
        obj->unkDF |= 2;
    }
    if (obj->unk104 != NULL) {
        func_80017668(&obj->unk104->unk0.unk28, 0, &obj->unk0.unk28.unk4.unk24);
    } else {
        k = GROUND_KIND(rec->unk34);
        obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + (rec->unk3A << 4);
    }
    func_80060668(&rec->unk24, &obj->unkA0);
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkC8, 1, 0);
    }
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    if (rec->unk40 & 0x10) {
        func_8006314C(&obj->unk0, 0);
        obj->unkDF |= 0x20;
    }
    if (rec->unk40 & 0x20) {
        obj->unkDF |= 0x40;
    }
}

/* Its commands: 0x29 to 0x2C, what it looks for; 0x2D, whether it turns;
   0x2E, a kind 0x1E's model. */
void func_8002CB20(UnkStruct_8002D664 *obj) {
    s32 i;
    s32 what;
    s32 arg;

    i = 0;
    while (i < 4) {
        what = obj->unk0.unkC[i].unk0;
        if (what == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (what) {
            case 0x29:
            case 0x2A:
            case 0x2B:
            case 0x2C:
                obj->unkDE = what - 0x28;
                obj->unkDC = arg;
                break;
            case 0x2D:
                if (arg != 0) {
                    obj->unkDF &= ~4;
                } else {
                    obj->unkDF |= 4;
                }
                break;
            case 0x2E:
                if (obj->unk0.unk16 == 0x1E && (u32) arg < 4) {
                    func_80013AF0(&obj->unk0.unk28, obj->unk108[arg], obj->unk0.unk24);
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}

s32 func_8002CC30(UnkStruct_8002D664 *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_8002AD58 *at;
    s32 to;
    s32 up;
    s32 diff;
    s32 step;
    s32 most;
    s32 dist;

    if (obj->unk0.unkC[0].unk0 != 0) {
        func_8002CB20(obj);
    }
    if (obj->unk0.unk28.unk0 == NULL) {
        return 0;
    }
    if (obj->unkA0.unk0 != NULL) {
        func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 1);
    }
    if (!(obj->unkDF & 4)) {
        if (obj->unkDF & 2) {
            obj->unkF2 = (obj->unkF2 + dt * obj->unkE8) & 0xFFF;
            func_800188D0(obj->unkF0, 0, obj->unkF2, &obj->unk0.unk28.unk4.unk0);
            func_80010750(&obj->unk0.unk28.unk4);
            func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
        } else if (obj->unkDF & 1) {
            if (obj->unkDF & 0x10) {
                if (obj->unkA0.unk18 != NULL && obj->unkA0.unk1C == obj->unkA0.unk18->unk8) {
                    d.unk0 = obj->unkA0.unk18->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
                    d.unk4 = obj->unkA0.unk18->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
                    d.unk8 = obj->unkA0.unk18->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
                    goto aim;
                }
                goto rest;
            } else if (obj->unkDE == 0) {
                to = (obj->unkF2 + 0x800) & 0xFFF;
                up = 0;
            } else {
                obj->unkF0 -= dt;
                if (obj->unkF0 <= 0) {
                    obj->unkE0 = func_8004E80C(&obj->unk0, obj->unkDE, obj->unkDC, 1, obj->unkEA << 4, -0x10000, 0);
                    obj->unkF0 = 1500;
                    if (obj->unkE0 != NULL) {
                        obj->unkE4 = obj->unkE0->unk8;
                    }
                }
                at = obj->unkE0;
                if (at != NULL && at->unk8 == obj->unkE4) {
                    d.unk0 = at->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
                    d.unk4 = at->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
                    d.unk8 = at->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
                    dist = func_8001A100(&d) - (at->unk28.unk40 + obj->unk0.unk28.unk40);
                    if (dist < obj->unkEA << 4) {
                    aim:
                        to = ratan2(d.unk0, d.unk8) & 0xFFF;
                        if (obj->unkDF & 8) {
                            dist = LENGTH2(d.unk0, d.unk8);
                            up = ratan2(d.unk4, dist) * -0x1000 >> 12;
                            up = up < -0x200 ? -0x200 : up > 0x200 ? 0x200 : up;
                        } else {
                            up = 0;
                        }
                        goto turn;
                    }
                }
            rest:
                to = obj->unkEC;
                up = 0;
            }
        turn:
            if (obj->unkF2 != to && obj->unkDF & 0x40) {
                diff = (to - obj->unkEC) & 0xFFF;
                if (diff > 0x800) {
                    diff -= 0x1000;
                }
                if (diff < -0x300) {
                    to = (obj->unkEC - 0x300) & 0xFFF;
                } else if (diff > 0x300) {
                    to = (obj->unkEC + 0x300) & 0xFFF;
                }
            }
            if (obj->unkF2 != to || obj->unkF4 != up) {
                if (obj->unkF2 != to) {
                    diff = (to - obj->unkF2) & 0xFFF;
                    if (diff > 0x800) {
                        diff -= 0x1000;
                    }
                    step = dt * obj->unkE8;
                    most = ABS_SHIFT(diff);
                    if (step > most) {
                        step = most;
                    }
                    if (diff < 0) {
                        step = -step;
                    }
                    obj->unkF2 = (obj->unkF2 + step) & 0xFFF;
                }
                if (obj->unkF4 != up) {
                    diff = (up - obj->unkF4) & 0xFFF;
                    if (diff > 0x800) {
                        diff -= 0x1000;
                    }
                    step = dt * obj->unkE8;
                    most = ABS_SHIFT(diff);
                    if (step > most) {
                        step = most;
                    }
                    if (diff < 0) {
                        step = -step;
                    }
                    obj->unkF4 = (obj->unkF4 + step) & 0xFFF;
                }
                func_800188D0(obj->unkF2, obj->unkF4, 0, &obj->unk0.unk28.unk4.unk0);
                func_80010750(&obj->unk0.unk28.unk4);
                func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
                obj->unk0.unk78 = obj->unk0.unk28.unk4.unk0.unk0[2];
            }
        }
    }
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044B34(&obj->unk0, &obj->unkC8, dt, 0);
        func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
    }
    return 0;
}

/* A kind 0x24: the first of its two players (or a kind 5 or 0x25 of
   theirs) to come near enough takes it. */
void func_8002D1A0(UnkStruct_8002D664 *obj, UnkStruct_8002AD58 *other) {
    UnkStruct_8003CF6C *mine;
    UnkStruct_8003CF6C *its;
    s32 dz;
    s32 dx;
    s32 dy;
    s32 d;
    s32 dist;
    s32 near;
    s32 i;
    s32 who;
    s32 side;

    if (obj->unkFE != 0) {
        return;
    }
    if (other->unk18 != obj->unkF6 && other->unk18 != obj->unkF7) {
        return;
    }
    if (other->unk16 == 1 || other->unk16 == 0x12) {
        if (other->unk16 == 0x12) {
            other = &((UnkStruct_80052D7C *) other)->unkB4->unk0;
            if (other == NULL) {
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            if (D_8009FA58[i] != NULL && other->unk14 == D_8009FA58[i]->unk0.unk14 && D_8009FA58[i]->unkAC->unk3C.unk4 == 0) {
                goto near;
            }
        }
        return;
    } else if (other->unk16 != 5 && other->unk16 != 0x25) {
        return;
    }
near:
    mine = &obj->unk0.unk28;
    its = &other->unk28;
    dz = mine->unk34.unk8 - its->unk34.unk8;
    dx = mine->unk34.unk0 - its->unk34.unk0;
    d = LENGTH2(dz, dx);
    near = (obj->unkFC << 4) + its->unk40 + 0x4000;
    if (d - near >= 0) {
        return;
    }
    if (other->unk16 == 0x25) {
        dist = d;
    } else {
        dy = mine->unk34.unk4 - its->unk34.unk4;
        dist = LENGTH2(d, dy);
    }
    if (dist - near >= 0) {
        return;
    }
    side = other->unk18;
    who = 2;
    if (side == obj->unkF6) {
        who = 1;
    }
    obj->unkFE = who;
    obj->unk0.unk18 = side;
    obj->unk104->unk0.unk18 = side;
    obj->unkDE = obj->unkA0.unk6 = 4;
    obj->unkDC = obj->unkA0.unk8 = who == 1 ? obj->unkF7 : obj->unkF6;
    obj->unk0.unk23 = who == 1 ? obj->unkF8 : obj->unkF9;
    obj->unk104->unk0.unk92 = obj->unk0.unk92 += obj->unkFA * who;
    obj->unk104->unk0.unk93 = obj->unk0.unk93 += obj->unkFB * who;
    obj->unk0.unk24 &= ~1;
    if (D_8009FA0C == 1 && D_8009F9EC != NULL && D_8009F9EC->unk0.unk0.unk18 == side) {
        D_8009FA94->unk64[1]++;
        D_8009FA94->unk7C[1]++;
        D_8009F9EC->unk134->unk28[9]++;
        D_8009F9EC->unk134->unk18 = 0;
        if (other != NULL && (other->unk14 & 0x3FFF) == D_8009F9EC->unk0.unk0.unk14) {
            D_8009FA94->unkE0 = 6;
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (D_8009FA58[i] != NULL && side == D_8009FA58[i]->unk0.unk18) {
                D_8009FA94->unk64[D_8009FA58[i]->unkAC->unkC1]++;
                D_8009FA94->unk7C[D_8009FA58[i]->unkAC->unkC1]++;
                D_8009FA58[i]->unkAC->unk0[9]++;
            }
        }
    }
    if (obj->unk0.unk9C != NULL && *obj->unk0.unk9C != 0 && obj->unk0.unk24 & 0x100000) {
        func_80069D68(obj->unk0.unk9C, 0, other->unk14 & 0x7FFF, &obj->unk0);
    }
}

s32 func_8002D664(s32 msg, UnkStruct_8002D664 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8002AD58 *by;
    s32 i;
    s32 side;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002D664);
        case 2:
            func_8002C584(obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 6:
            return func_8002CC30(obj, arg2);
        case 0xA:
            if (obj->unk0.unk16 == 0x24) {
                func_8002D1A0(obj, (UnkStruct_8002AD58 *) arg2);
            }
            return &obj->unk104->unk0 != (UnkStruct_8002AD58 *) arg2 && &obj->unk100->unk0 != (UnkStruct_8002AD58 *) arg2;
        case 9:
        case 0xB:
        case 0xE:
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            if (obj->unk104 != NULL) {
                if (obj->unk0.unk24 & 0x2000000) {
                    obj->unk104->unk0.unk24 |= 0x2000000;
                } else {
                    obj->unk104->unk0.unk24 &= ~0x2000000;
                }
                obj->unk104->unk0.unk1C = obj->unk0.unk1C;
            }
            if (obj->unk100 != NULL) {
                if (obj->unk0.unk24 & 0x2000000) {
                    obj->unk100->unk0.unk24 |= 0x2000000;
                } else {
                    obj->unk100->unk0.unk24 &= ~0x2000000;
                }
                obj->unk100->unk0.unk1C = obj->unk0.unk1C;
            }
            return 0;
        case 4:
            if (obj->unk104 != NULL) {
                obj->unk104->unk0.unk24 |= 8;
            }
            if (obj->unk100 != NULL) {
                obj->unk100->unk0.unk24 |= 8;
            }
            break;
        case 5:
            if (obj->unkDF & 0x20) {
                func_80063194(&obj->unk0);
            }
            if (obj->unk0.unk16 == 0x24 && obj->unkFE != 0 && !(obj->unk0.unk24 & 0x4000000)) {
                side = obj->unkFE == 1 ? obj->unkF7 : obj->unkF6;
                if (D_8009FA0C == 1 && D_8009F9EC != NULL && D_8009F9EC->unk0.unk0.unk18 == side) {
                    D_8009FA94->unk64[1]++;
                    D_8009FA94->unk7C[1]++;
                    D_8009FA58[0]->unkAC->unk0[8]++;
                    D_8009F9EC->unk134->unk18 = 0;
                    by = func_8004D664(obj->unk0.unk8C & 0x3FFFFFFF);
                    if (by != NULL && (by->unk14 & 0x3FFF) == D_8009F9EC->unk0.unk0.unk14) {
                        D_8009FA94->unkE0 = 7;
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (D_8009FA58[i] != NULL && D_8009FA58[i]->unkAC != NULL && D_8009FA58[i]->unk0.unk18 == side) {
                            D_8009FA94->unk64[D_8009FA58[i]->unkAC->unkC1]++;
                            D_8009FA94->unk7C[D_8009FA58[i]->unkAC->unkC1]++;
                            if (D_8009F9EC != NULL) {
                                D_8009F9EC->unk134->unk28[8]++;
                                D_8009FA94->unkE0 = 8;
                            } else {
                                D_8009FA58[i ^ 1]->unkAC->unk0[8]++;
                            }
                        }
                    }
                }
            }
            break;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

s32 func_8002DAA4(UnkStruct_8002DB9C *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_8002DAA4 *rec;
    s32 k;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkA0, 1, 0);
    }
    rec = (UnkStruct_8002DAA4 *) def->unk8;
    func_800188D0(rec->unk28, 0, 0, &obj->unk0.unk28.unk4.unk0);
    k = GROUND_KIND(rec->unk2A);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + rec->unk24;
    obj->unk0.unk24 |= 0xA00000;
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    return 0;
}

s32 func_8002DB9C(s32 msg, UnkStruct_8002DB9C *obj, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002DB9C);
        case 2:
            return func_8002DAA4(obj, (UnkStruct_8004D444 *) arg2, arg3);
        case 9:
        case 0xE:
            return 0;
        case 0xA:
            return ((UnkStruct_8002AD58 *) arg2)->unk16 == 1;
        case 6:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                func_80044B34(&obj->unk0, &obj->unkA0, arg2, 0);
                func_800175F8(&obj->unk0.unk28, obj->unkA0.unkC);
            }
            break;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

s32 func_8002DC94(UnkStruct_8002DEA8 *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_80044610 z;
    UnkStruct_80044610 normal;
    s32 sin;
    s32 cos;
    UnkStruct_8002C584 *rec;
    UnkStruct_8002DC94 *own;
    s32 ground;
    s32 flags;
    s32 angle;
    s32 up;
    s32 k;

    rec = (UnkStruct_8002C584 *) def->unk8;
    if (rec->unk0.unk4 == 0x18) {
        rec->unk0.unk4 = 0xB;
    }
    if (rec->unk0.unk4 == 8 || rec->unk0.unk4 == 0x21 || rec->unk0.unk4 == 0x24) {
        func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
        obj->unk0.unk24 = (obj->unk0.unk24 | 0x11) & ~0x102108;
        ground = rec->unk34;
        flags = rec->unk44;
        angle = rec->unk46;
        up = rec->unk3A << 4;
    } else {
        func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
        own = (UnkStruct_8002DC94 *) rec;
        ground = own->unk24;
        up = own->unk28;
        flags = own->unk25;
        angle = own->unk26;
    }
    k = GROUND_KIND(ground);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + up;
    if (flags & 1) {
        obj->unk0.unk28.unk4.unk24.unk4 = func_80066F78(&obj->unk0.unk28.unk4.unk24, &normal, NULL, NULL) + up;
        func_8001846C(angle, &sin, &cos);
        z.unk0 = cos;
        z.unk4 = 0;
        z.unk8 = sin;
        func_800192AC(&normal, &z, &obj->unk0.unk28.unk4.unk0);
    } else {
        s32 sin2;
        s32 cos2;

        func_8001846C(angle, &sin2, &cos2);
        obj->unk0.unk28.unk4.unk0.unk0[0].unk4 = obj->unk0.unk28.unk4.unk0.unk0[1].unk0 =
            obj->unk0.unk28.unk4.unk0.unk0[1].unk8 = obj->unk0.unk28.unk4.unk0.unk0[2].unk4 = 0;
        obj->unk0.unk28.unk4.unk0.unk0[1].unk4 = 0x10000;
        obj->unk0.unk28.unk4.unk0.unk0[0].unk0 = obj->unk0.unk28.unk4.unk0.unk0[2].unk8 = cos2;
        obj->unk0.unk28.unk4.unk0.unk0[2].unk0 = sin2;
        obj->unk0.unk28.unk4.unk0.unk0[0].unk8 = -sin2;
    }
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkA0, 1, 0);
    }
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    obj->unkB4 = NULL;
    return 0;
}

s32 func_8002DEA8(s32 msg, UnkStruct_8002DEA8 *obj, uintptr_t arg2, s32 arg3) {
    u8 yes;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002DEA8);
        case 2:
            return func_8002DC94(obj, (UnkStruct_8004D444 *) arg2, arg3);
        case 0xA:
            yes = (uintptr_t) obj->unkB4 != arg2;
            if (obj->unkB4 != NULL && &obj->unkB4->unk100->unk0 == (UnkStruct_8002AD58 *) arg2) {
                yes = 0;
            }
            return yes;
        case 9:
            if (obj->unkB4 != NULL) {
                return 0;
            }
            break;
        case 0xB:
        case 0xE:
            if (obj->unkB4 != NULL) {
                func_8002D664(msg, obj->unkB4, arg2, arg3);
                return 0;
            }
            break;
        case 6:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                func_80044B34(&obj->unk0, &obj->unkA0, arg2, 0);
                func_800175F8(&obj->unk0.unk28, obj->unkA0.unkC);
            }
            return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

s32 func_8002DFC4(UnkStruct_8002ED7C *obj, UnkStruct_8004D444 *def) {
    UnkStruct_8002DFC4 *rec;
    s32 k;

    rec = (UnkStruct_8002DFC4 *) def->unk8;
    k = GROUND_KIND(rec->unk35);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + (rec->unk36 << 4);
    obj->unkE4 = rec->unk38;
    func_800188D0(rec->unk38, 0, 0, &obj->unk0.unk28.unk4.unk0);
    obj->unkE8 = (rec->unk40 << 4) / 300;
    if (rec->unk40 > 0 && obj->unkE8 == 0) {
        obj->unkE8 = 1;
    }
    obj->unk0.unk84 = 0;
    obj->unkDD = rec->unk34;
    obj->unkDE = obj->unkE2 = (rec->unk42 << 12) / 218 + 1;
    obj->unkE0 = (rec->unk44 << 12) / 218 + 1;
    obj->unkDD = rec->unk34;
    obj->unkE6 = 0;
    obj->unk10C = rec->unk46;
    obj->unk10D = rec->unk47;
    obj->unk10E = rec->unk48;
    obj->unk10F = rec->unk49;
    obj->unk110 = rec->unk4A;
    obj->unk111 = rec->unk4B | 1;
    obj->unk112 = rec->unk4C;
    obj->unk0.unk78.unk0 = rec->unk3C << 4;
    obj->unk0.unk78.unk4 = rec->unk3E << 4;
    obj->unk0.unk78.unk8 = rec->unk3A << 4;
    if (obj->unkDD & 8) {
        obj->unkF4.unk0 = obj->unk0.unk28.unk4.unk24.unk0 + obj->unk0.unk78.unk0;
        obj->unkF4.unk4 = obj->unk0.unk28.unk4.unk24.unk4 + obj->unk0.unk78.unk4;
        obj->unkF4.unk8 = obj->unk0.unk28.unk4.unk24.unk8 + obj->unk0.unk78.unk8;
        obj->unk0.unk28.unk4.unk24 = obj->unkF4;
        obj->unk0.unk78.unk0 = -obj->unk0.unk78.unk0;
        obj->unk0.unk78.unk4 = -obj->unk0.unk78.unk4;
        obj->unk0.unk78.unk8 = -obj->unk0.unk78.unk8;
    } else {
        obj->unkF4 = obj->unk0.unk28.unk4.unk24;
    }
    obj->unk100 = obj->unk0.unk78;
    obj->unkEC = 0;
    obj->unkF0 = func_8001A100(&obj->unk0.unk78);
    obj->unkDC = 0;
    if (obj->unkDD & 2) {
        obj->unk0.unk24 |= 0x80;
    }
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkC8, 1, 0);
    }
    func_80060668(&rec->unk24, &obj->unkA0);
    if (obj->unkDD & 0x40) {
        obj->unk113 = obj->unk0.unk21;
        obj->unk0.unk21 = 0;
    }
    return 0;
}

void func_8002E2BC(UnkStruct_8002ED7C *obj, s32 state) {
    s32 time;
    s32 wait;

    if (obj->unkDC == state) {
        return;
    }
    if (obj->unkDD & 2) {
        if (state == 0) {
            obj->unk0.unk24 |= 0x81;
        } else if (obj->unkDC == 0) {
            obj->unk0.unk24 &= ~0x80;
            obj->unk0.unk24 &= ~1;
        }
    }
    if (obj->unkDC == 2 && (obj->unkDD & 4 || obj->unkDD & 0x10)) {
        obj->unk0.unk78 = obj->unk100;
    }
    switch (state) {
        case 1:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                func_800448D8(&obj->unkC8, obj->unk10D, 1, 0);
            }
            obj->unkDC = state;
            obj->unkE2 = 18000;
            obj->unk0.unk84 = obj->unkE8 - ((obj->unkE8 >> 31) & obj->unkE8);
            break;
        case 2:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                func_800448D8(&obj->unkC8, obj->unk10F, 1, 1);
            }
            time = obj->unkE0;
            obj->unkDC = state;
            if (time > 0) {
                wait = time;
                if (!(obj->unkDD & 0x20)) {
                    wait += func_80019668() % (u32) (time >> 1);
                }
                obj->unkE2 = wait;
            } else {
                obj->unkE2 = 0;
            }
            obj->unk0.unk84 = 0;
            break;
        case 3:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                func_800448D8(&obj->unkC8, obj->unk10E, 1, 0);
            }
            obj->unkDC = state;
            obj->unkE2 = 18000;
            obj->unk0.unk84 = obj->unkE8 - ((obj->unkE8 >> 31) & obj->unkE8);
            break;
        case 0:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                func_800448D8(&obj->unkC8, obj->unk10C, 1, 0);
            }
            time = obj->unkDE;
            obj->unkDC = 0;
            if (time > 0) {
                wait = time;
                if (!(obj->unkDD & 0x20) && wait >= 2) {
                    wait += func_80019668() % (u32) (time >> 1);
                }
                obj->unkE2 = wait;
            } else {
                obj->unkE2 = 0;
            }
            obj->unk0.unk84 = 0;
            break;
    }
}

/* Its commands: 0x55, out or in; 0x56, how fast its animation runs. */
void func_8002E528(UnkStruct_8002ED7C *obj) {
    s32 i;
    s32 what;
    s32 arg;

    i = 0;
    while (i < 4) {
        what = obj->unk0.unkC[i].unk0;
        if (what == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (what) {
            case 0x56:
                obj->unkE6 = arg;
                break;
            case 0x55:
                if (arg == 0) {
                    switch (obj->unkDC) {
                        case 1:
                        case 2:
                            func_8002E2BC(obj, 3);
                            break;
                    }
                } else {
                    switch (obj->unkDC) {
                        case 0:
                        case 3:
                            func_8002E2BC(obj, 1);
                            break;
                        case 1:
                        case 2:
                            break;
                    }
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}

s32 func_8002E630(UnkStruct_8002ED7C *obj, s32 dt) {
    UnkStruct_80044610 d;
    UnkStruct_800448D8 *track;
    u32 event;
    s32 step;
    s32 turn;
    s32 n;
    s32 to;
    s32 diff;
    s32 most;
    u16 low;
    u8 ended;

    if (obj->unkDC == 4) {
        event = func_80044B34(&obj->unk0, &obj->unkC8, dt, 0);
        func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
        event >>= 1;
        if (event == 3) {
            obj->unk0.unk1C = -1;
            obj->unkDC = 5;
        }
        return 0;
    }
    if (obj->unk0.unkC[0].unk0 != 0) {
        func_8002E528(obj);
    }
    if (!(obj->unkDD & 1) || obj->unkE2 <= 0) {
        obj->unkE2 -= dt;
        if (obj->unkE2 <= 0) {
            switch (obj->unkDC) {
                case 0:
                    d = obj->unk0.unk28.unk4.unk24;
                    obj->unk0.unk28.unk4.unk24.unk0 += obj->unk100.unk0;
                    obj->unk0.unk28.unk4.unk24.unk4 += obj->unk100.unk4;
                    obj->unk0.unk28.unk4.unk24.unk8 += obj->unk100.unk8;
                    low = obj->unkA0.unk4 & 7;
                    obj->unkA0.unk4 &= ~7;
                    if (func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 0)) {
                        if (obj->unkDD & 0x80 && obj->unkC8.unkC != obj->unkC8.unk4->unk6) {
                            break;
                        }
                        func_8002E2BC(obj, 1);
                    } else {
                        obj->unkE2 = 0;
                    }
                    obj->unkA0.unk4 |= low;
                    obj->unk0.unk28.unk4.unk24 = d;
                    break;
                case 1:
                    func_8002E2BC(obj, 2);
                    break;
                case 2:
                    if (obj->unkC8.unk11 != obj->unk110) {
                        func_8002E2BC(obj, 3);
                    }
                    break;
                case 3:
                    func_8002E2BC(obj, 0);
                    break;
            }
        }
    }
    switch (obj->unkDC) {
        case 2:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                n = dt;
                if (obj->unkE6 != 0) {
                    n = obj->unkE6 * dt / 16;
                }
                track = &obj->unkC8;
                event = func_80044B34(&obj->unk0, track, n, 0);
                if (obj->unkA0.unk0 != NULL) {
                    event >>= 1;
                    if (event != 0) {
                        switch (event & 0x3F) {
                            case 2:
                                func_8005F6E8(&obj->unkA0, &obj->unk0, &obj->unk0, 1);
                                break;
                            case 1:
                                if (obj->unkE2 > 0 && obj->unkC8.unk11 != obj->unk110
                                    && func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 0)) {
                                    func_800448D8(track, obj->unk110, 1, 1);
                                }
                                break;
                        }
                    }
                }
            } else {
                func_80060238(&obj->unkA0, dt, &obj->unk0, NULL, 1);
            }
            if (obj->unkDD & 0x10 || (obj->unkDD & 4 && obj->unkA0.unk18 != NULL)) {
                if (obj->unkDD & 0x10) {
                    to = obj->unkE4 + 0x800;
                } else {
                    d.unk0 = obj->unkA0.unk18->unk28.unk34.unk0 - obj->unk0.unk28.unk34.unk0;
                    d.unk4 = obj->unkA0.unk18->unk28.unk34.unk4 - obj->unk0.unk28.unk34.unk4;
                    d.unk8 = obj->unkA0.unk18->unk28.unk34.unk8 - obj->unk0.unk28.unk34.unk8;
                    to = ratan2(d.unk0, d.unk8);
                }
                to &= 0xFFF;
                if (obj->unkE4 != to) {
                    diff = (to - obj->unkE4) & 0xFFF;
                    turn = dt * 8;
                    if (diff > 0x800) {
                        diff -= 0x1000;
                    }
                    most = ABS_SHIFT(diff);
                    if (turn > most) {
                        turn = most;
                    }
                    if (diff < 0) {
                        turn = -turn;
                    }
                    obj->unkE4 = (obj->unkE4 + turn) & 0xFFF;
                    func_800188D0(obj->unkE4, 0, 0, &obj->unk0.unk28.unk4.unk0);
                    func_80010750(&obj->unk0.unk28.unk4);
                    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
                    obj->unk0.unk78 = obj->unk0.unk28.unk4.unk0.unk0[2];
                }
            }
            break;
        case 0:
            if (obj->unk0.unk28.unk0->unk10 != NULL) {
                n = dt;
                if (obj->unkE6 != 0) {
                    n = obj->unkE6 * dt / 16;
                }
                func_80044B34(&obj->unk0, &obj->unkC8, n, 0);
            }
            break;
        case 1:
        case 3:
            if (obj->unkE8 > 0) {
                step = obj->unkE8 * dt;
                if (obj->unkDC == 3) {
                    step = -step;
                    if (obj->unkEC + step < 0) {
                        step = -obj->unkEC;
                        obj->unkE2 = 0;
                    }
                } else {
                    if (obj->unkEC + step > obj->unkF0) {
                        step = obj->unkF0 - obj->unkEC;
                        obj->unkE2 = 0;
                    }
                }
                obj->unkEC += step;
                diff = obj->unkF0 > 0 ? DIVU_FIXED16(obj->unkEC, obj->unkF0) : 0x10000;
                func_8001AC28(&obj->unkF4, &obj->unk100, diff, &obj->unk0.unk28.unk4.unk24);
                if (obj->unk0.unk28.unk0->unk10 != NULL) {
                    func_80044B34(&obj->unk0, &obj->unkC8, ABS_SHIFT(step), 0);
                }
            } else {
                ended = func_80044B34(&obj->unk0, &obj->unkC8, dt, 0) & 1;
                if ((obj->unkDC == 1 || obj->unkDC == 3) && ended) {
                    obj->unkE2 = 0;
                }
            }
            break;
    }
    if (obj->unk0.unk28.unk0->unk10 != NULL) {
        func_800175F8(&obj->unk0.unk28, obj->unkC8.unkC);
    }
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    if (obj->unkDD & 0x40) {
        if (obj->unkDC == 1 || obj->unkDC == 3) {
            obj->unk0.unk21 = obj->unk113;
        } else if (obj->unk113 != 0 && obj->unk0.unk24 & 0x400000) {
            func_800457B8(obj->unk0.unk8, obj->unk0.unk22);
            obj->unk0.unk21 = 0;
            obj->unk0.unk24 &= ~0x400000;
        }
    }
    return 0;
}

s32 func_8002ED7C(s32 msg, UnkStruct_8002ED7C *obj, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002ED7C);
        case 2:
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            return func_8002DFC4(obj, (UnkStruct_8004D444 *) arg2);
        case 6:
            return func_8002E630(obj, arg2);
        case 3:
            return func_8002ACB4(&obj->unk0, obj->unk111);
        case 0x10:
            return obj->unk111;
        case 4:
            if (obj->unkDC != 4) {
                if (obj->unkDC != 5 && obj->unk0.unk28.unk0->unk10 != NULL && obj->unk112 != 0xFF) {
                    func_800448D8(&obj->unkC8, obj->unk112, 1, 1);
                    obj->unk0.unk1C = 1;
                    obj->unkDC = 4;
                    obj->unk0.unk24 |= 1;
                    func_8003B898(obj->unk0.unk20, &obj->unk0, NULL, (obj->unk0.unk19 >> 3) & 0x1E, 0);
                } else {
                    break;
                }
            }
            return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

s32 func_8002EED8(UnkStruct_8002F7C8 *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_8002EED8 *rec;
    s32 k;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    rec = (UnkStruct_8002EED8 *) def->unk8;
    k = GROUND_KIND(rec->unk26);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + (rec->unk28 << 4);
    func_800188D0(rec->unk2A, 0, 0, &obj->unk0.unk28.unk4.unk0);
    obj->unkA8 = rec->unk30 / 300;
    obj->unkA0 = rec->unk24;
    obj->unkA4 = rec->unk27;
    obj->unkA3 = obj->unk0.unk21;
    obj->unkA2 = rec->unk25;
    if (obj->unkA0 == 0 || obj->unkA0 == 4 || obj->unkA0 == 5) {
        if (obj->unkA0 == 4 || obj->unkA0 == 5) {
            obj->unkAC.unk1.unk0 = 0;
            obj->unkAC.unk1.unk8 = rec->unk2A;
            obj->unkAC.unk1.unkC = rec->unk2C.unk1.unk2;
            obj->unkAC.unk1.unkC &= 0xFFF;
        } else {
            obj->unkAC.unk1.unk0 = rec->unk2A;
            obj->unkAC.unk1.unkC = (rec->unk2A + rec->unk2C.unk1.unk2) & 0xFFF;
        }
        if (rec->unk25 & 1) {
            obj->unkAC.unk1.unk4 = obj->unkAC.unk1.unkC;
            obj->unkA1 = 1;
            if (obj->unkA0 == 4) {
                func_800188D0(obj->unkAC.unk1.unk8, obj->unkAC.unk1.unk4, 0, &obj->unk0.unk28.unk4.unk0);
            } else if (obj->unkA0 == 5) {
                func_800188D0(obj->unkAC.unk1.unk8, 0, obj->unkAC.unk1.unk4, &obj->unk0.unk28.unk4.unk0);
            } else {
                func_800188D0(obj->unkAC.unk1.unk4, 0, 0, &obj->unk0.unk28.unk4.unk0);
            }
        } else {
            obj->unkA1 = 0;
            obj->unkAC.unk1.unk4 = obj->unkAC.unk1.unk0;
        }
        func_80010750(&obj->unk0.unk28.unk4);
        func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    } else {
        if (obj->unkA8 <= 0) {
            obj->unkA8 = 0;
        }
        if (rec->unk2C.unk0 < 0) {
            obj->unkA8 = -obj->unkA8;
        }
        obj->unkAC.unk0[0] = obj->unk0.unk28.unk4.unk24;
        func_80010750(&obj->unk0.unk28.unk4);
        func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
        switch (obj->unkA0) {
            case 2:
                func_8001AC28(&obj->unk0.unk28.unk4.unk24, &obj->unk0.unk28.unk4.unk0.unk0[2], rec->unk2C.unk0,
                             &obj->unkAC.unk0[1]);
                break;
            case 1:
                func_8001AC28(&obj->unk0.unk28.unk4.unk24, &obj->unk0.unk28.unk4.unk0.unk0[0], rec->unk2C.unk0,
                             &obj->unkAC.unk0[1]);
                break;
            case 3:
                obj->unkAC.unk0[1].unk0 = obj->unkAC.unk0[0].unk0;
                obj->unkAC.unk0[1].unk8 = obj->unkAC.unk0[0].unk8;
                obj->unkAC.unk0[1].unk4 = obj->unkAC.unk0[0].unk4 + rec->unk2C.unk0;
                break;
        }
        if (rec->unk25 & 1) {
            obj->unk0.unk28.unk4.unk24 = obj->unkAC.unk0[1];
            obj->unkA1 = 1;
        } else {
            obj->unkA1 = 0;
        }
    }
    if (obj->unkA2 & 4) {
        func_8006314C(&obj->unk0, 0);
    }
    if (obj->unkA2 & 8) {
        obj->unkA1 = 1 - obj->unkA1;
    } else {
        obj->unk0.unk21 = 0;
    }
    return 0;
}

/* Its command: 0x50, which way it goes. */
void func_8002F280(UnkStruct_8002F7C8 *obj) {
    s32 i;
    s32 what;
    s32 arg;

    i = 0;
    while (i < 4) {
        what = obj->unk0.unkC[i].unk0;
        if (what == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (what) {
            case 0x50:
                obj->unkA1 = arg;
                func_8002A5B4(&obj->unk0, i);
                break;
            default:
                i++;
                break;
        }
    }
}

/* How far `speed` goes along a row of a matrix. */
#define ALONG(row)                          \
    diff = MUL_FIXED16((row).unk0, speed);  \
    dz = MUL_FIXED16((row).unk8, speed)

s32 func_8002F30C(UnkStruct_8002F7C8 *obj, s32 dt, s32 arg2) {
    s32 speed;
    s32 to;
    s32 now;
    s32 next;
    s32 toZ;
    s32 diff;
    s32 most;
    s32 dz;
    s32 past;
    u8 moves;

    if (obj->unk0.unkC[0].unk0 != 0) {
        func_8002F280(obj);
    }
    speed = obj->unkA8;
    if (obj->unkA1 == 0) {
        speed = -speed;
    }
    switch (obj->unkA0) {
        case 0:
        case 4:
        case 5: {
            s32 rx;
            s32 ry;
            s32 rz;

            now = obj->unkAC.unk1.unk4;
            if (obj->unkA1 == 0) {
                to = obj->unkAC.unk1.unk0;
            } else {
                to = obj->unkAC.unk1.unkC;
            }
            moves = now != to;
            if (moves) {
                diff = (to - now) & 0xFFF;
                if (diff > 0x800) {
                    diff -= 0x1000;
                }
                speed = dt * speed >> 16;
                speed = ABS_SHIFT(speed);
                most = ABS_SHIFT(diff);
                if (speed > most) {
                    speed = most;
                }
                if (diff < 0) {
                    speed = -speed;
                }
                next = (now + speed) & 0xFFF;
                if (next != now) {
                    obj->unkAC.unk1.unk4 = next;
                    if (obj->unkA2 & 2 && next == to) {
                        obj->unkA1 = (obj->unkA1 + 1) & 1;
                    }
                    if (obj->unkA0 == 4) {
                        rx = obj->unkAC.unk1.unk8;
                        ry = next;
                        rz = 0;
                    } else if (obj->unkA0 == 5) {
                        rx = obj->unkAC.unk1.unk8;
                        ry = 0;
                        rz = next;
                    } else {
                        rx = next;
                        rz = 0;
                        ry = 0;
                    }
                    func_800188D0(rx, ry, rz, &obj->unk0.unk28.unk4.unk0);
                    func_80010750(&obj->unk0.unk28.unk4);
                    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
                }
            }
            break;
        }
        case 1:
        case 2: {
            if (obj->unkA1 == 0) {
                to = obj->unkAC.unk0[0].unk0;
                toZ = obj->unkAC.unk0[0].unk8;
            } else {
                to = obj->unkAC.unk0[1].unk0;
                toZ = obj->unkAC.unk0[1].unk8;
            }
            moves = to != obj->unk0.unk28.unk4.unk24.unk0 || toZ != obj->unk0.unk28.unk4.unk24.unk8;
            if (moves) {
                speed = speed * dt;
                /* (one line: the compiler shares the second product, whose asm
                   has its line number) */
                if (obj->unkA0 == 2) { ALONG(obj->unk0.unk28.unk4.unk0.unk0[2]); } else { ALONG(obj->unk0.unk28.unk4.unk0.unk0[0]); }
                obj->unk0.unk28.unk4.unk24.unk0 += diff;
                past = diff > 0 ? obj->unk0.unk28.unk4.unk24.unk0 > to : obj->unk0.unk28.unk4.unk24.unk0 < to;
                if (past) {
                    obj->unk0.unk28.unk4.unk24.unk0 = to;
                }
                obj->unk0.unk28.unk4.unk24.unk8 += dz;
                past = dz > 0 ? obj->unk0.unk28.unk4.unk24.unk8 > toZ : obj->unk0.unk28.unk4.unk24.unk8 < toZ;
                if (past) {
                    obj->unk0.unk28.unk4.unk24.unk8 = toZ;
                }
                if (obj->unkA2 & 2 && obj->unk0.unk28.unk4.unk24.unk0 == to && obj->unk0.unk28.unk4.unk24.unk8 == toZ) {
                    obj->unkA1 = (obj->unkA1 + 1) & 1;
                }
                func_80010750(&obj->unk0.unk28.unk4);
                func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
            }
            break;
        }
        case 3: {

            next = obj->unk0.unk28.unk4.unk24.unk4;
            now = next;
            if (obj->unkA1 == 0) {
                to = obj->unkAC.unk0[0].unk4;
            } else {
                to = obj->unkAC.unk0[1].unk4;
            }
            moves = now != to;
            if (moves) {
                next += dt * speed;
                if ((next - to > 0 && speed > 0) || (next - to < 0 && speed < 0)) {
                    next = to;
                }
                if (next != now) {
                    obj->unk0.unk28.unk4.unk24.unk4 = next;
                    if (obj->unkA2 & 2 && next == to) {
                        obj->unkA1 = (obj->unkA1 + 1) & 1;
                    }
                    func_80010750(&obj->unk0.unk28.unk4);
                    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
                }
            }
            break;
        }
    }
    if (moves) {
        if (!(obj->unk0.unk24 & 0x400000) && obj->unk0.unk21 == 0 && obj->unkA3 != 0) {
            obj->unk0.unk21 = obj->unkA3;
        }
        obj->unk0.unk78 = obj->unk0.unk28.unk4.unk0.unk0[2];
    } else {
        if (obj->unk0.unk21 != 0) {
            obj->unk0.unk21 = 0;
        }
        if (obj->unk0.unk24 & 0x400000) {
            func_800457B8(obj->unk0.unk8, obj->unk0.unk22);
            obj->unk0.unk24 &= ~0x400000;
            if (obj->unkA4 != 0) {
                func_80047284(obj->unkA4, obj->unk0.unk28.unk4.unk24.unk0, obj->unk0.unk28.unk4.unk24.unk8, -1);
            }
        }
    }
    return 0;
}

s32 func_8002F7C8(s32 msg, UnkStruct_8002F7C8 *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002F7C8);
        case 2:
            return func_8002EED8(obj, (UnkStruct_8004D444 *) arg2, arg3);
        case 6:
            func_8002F30C(obj, arg2, arg3);
            return 0;
        case 5:
            if (obj->unkA2 & 4) {
                func_80063194(&obj->unk0);
            }
            break;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

/* Whether `other` is one the actor takes, by one of its fields (`how`)
   being `what`; pressed: and a player pushes its button. */
u8 func_8002F8B8(u8 how, s16 what, UnkStruct_8002AD58 *other, u8 pressed) {
    s32 value;
    s32 i;
    UnkStruct_8002AD58 *by;

    switch (how) {
        case 8:
            value = other->unk16;
            if (value == 0x12) {
                value = 1;
            }
            break;
        case 1:
            value = other->unk16;
            break;
        case 2:
            value = other->unk14;
            if (other->unk16 == 0x15) {
                return 0;
            }
            break;
        case 3:
            value = other->unk17;
            break;
        case 4:
            value = other->unk18;
            break;
        case 5:
            value = other->unk18;
            what &= 1 << value;
            break;
        case 7:
if (other->unk16 == 2) {
                other = ((UnkStruct_80036624 *) other)->unkC8;
                if (other != NULL && other->unk16 == 0x12) {
                    return 1;
                }
            }
            return 0;
    }
    if (value == what) {
        if (pressed) {
            for (i = 0; i < 2; i++) {
                if ((other->unk16 != 1 || other == &D_8009FA58[i]->unk0) && D_8009FA58[i] != NULL
                    && D_8009FA58[i]->unkAC->unk3C.unk4 != 0) {
                    return 0;
                }
            }
        }
        return 1;
    }
    return 0;
}

void func_8002FA20(UnkStruct_8003015C *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_8002FA20 *rec;
    s32 size;
    s32 k;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    rec = (UnkStruct_8002FA20 *) def->unk8;
    size = rec->unk2A;
    if (size < rec->unk2C) {
        size = rec->unk2C;
    }
    if (size < rec->unk2E) {
        size = rec->unk2E;
    }
    if (obj->unk0.unk28.unk0 == NULL) {
        obj->unk0.unk28.unk46 = size;
        obj->unk0.unk28.unk40 = size << 4;
    }
    obj->unkC0 = rec->unk25;
    obj->unkC4 = rec->unk26;
    obj->unkC8 = rec->unk34;
    obj->unkB4.unk0 = rec->unk2A << 4;
    obj->unkB4.unk4 = rec->unk2C << 4;
    obj->unkB4.unk8 = rec->unk2E << 4;
    if (rec->unk30 > 0) {
        obj->unkCC = (s32) MULU_FIXED16_K(300 << 16, 0x80000000U / (rec->unk30 >> 1)) >> 16;
    } else {
        obj->unkCC = (s32) -MULU_FIXED16_K(300 << 16, 0x80000000U / (-rec->unk30 >> 1)) >> 16;
    }
    if (obj->unkCC <= 0) {
        obj->unkCC = 1;
    }
    obj->unkD0 = 0;
    k = GROUND_KIND(rec->unk24);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + (rec->unk28 << 4);
    obj->unk0.unk24 |= 0x800001;
    if (rec->unk38 >= 0) {
        func_800188D0(rec->unk38, 0, 0, &obj->unk0.unk28.unk4.unk0);
        obj->unkD4 = 0;
    } else {
        obj->unkD4 = ((rec->unk3A << 4) / 218) >> 4;
        obj->unkC6 = 0;
    }
    if (obj->unkC0 == 1 && obj->unkC4 == 1) {
        obj->unkC0 = 8;
    }
}

/* Gives a player (or its companion: kind 0x12) what a pickup has: flags
   0x20000 health, 0x40000 and 0x80000 its unk324 and unk326, bits 0 to 3 a
   weapon's shots, 4 to 7 a weapon.  0x1000000: `amount` of it (negative:
   all), once; else one each time *left counts up to *period. */
void func_8002FC90(UnkStruct_8002AD58 *actor, s32 flags, s32 amount, s32 *left, s32 *period) {
    UnkStruct_80047088 *who;
    UnkStruct_80047088 *player;
    s32 times;
    s32 i;
    s32 j;
    s32 bits;
    s32 old;
    s32 health;
    s32 most;

    if (!(flags & 0x1000000)) {
        *left += D_8009F9FC;
        if (*left < *period) {
            return;
        }
        times = *left / *period;
        *left -= times * *period;
    }
    who = (UnkStruct_80047088 *) actor;
    if (who->unk0.unk16 == 0x12) {
        who = ((UnkStruct_80052D7C *) who)->unkB4;
        if (who == NULL) {
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        player = D_8009FA58[i];
        if (player == NULL || (player != who && (D_8009FA0C < 2 || D_8009FA94->unk5C != 0))) {
            continue;
        }
        if (flags & 0x20000) {
            if (flags & 0x1000000) {
                health = player->unk0.unk1E;
                if (amount >= 0) {
                    most = player->unk0.unk1C + amount;
                    if (most < health) {
                        health = most;
                    }
                }
            } else {
                health = player->unk0.unk1C;
                health += times * 2;
                most = player->unk0.unk1E;
                if (most < health) {
                    health = most;
                }
            }
            old = player->unk0.unk1C;
            player->unk0.unk1C = health;
            func_8005A190(player->unkAC, 0, health);
            if (player->unk0.unk20 != 0 && !(player->unk0.unk24 & 0x40000)) {
                func_8003BA50(&player->unk0, old);
            }
        }
        if (player == who) {
            if (flags & 0x40000) {
                player->unkAC->unk324 = 13500;
            }
            if (flags & 0x80000) {
                player->unkAC->unk326 = 6000;
            }
            for (bits = flags & 0xF, j = 0; bits != 0; bits >>= 1, j++) {
                if (bits & 1) {
                    if (flags & 0x1000000) {
                        func_8006BE90(player, j, amount, 1);
                    } else {
                        func_8006BE90(player, j, times, 1);
                    }
                }
            }
            for (bits = (flags & 0xF0u) >> 4, j = 0; bits != 0; bits >>= 1, j++) {
                if (bits & 1) {
                    func_8006BDFC(player, j);
                }
            }
        }
    }
}

/* Message 0xB: a player (or its companion) in the box takes it. */
s32 func_8002FF6C(UnkStruct_8003015C *obj, UnkStruct_8002AD58 *other) {
    s32 dx;
    s32 dy;
    s32 dz;

    if (other->unk16 == 0x12) {
        other = &((UnkStruct_80052D7C *) other)->unkB4->unk0;
    }
    if (other->unk16 == 1) {
        dx = obj->unk0.unk28.unk4.unk24.unk0 - other->unk28.unk4.unk24.unk0;
        dy = obj->unk0.unk28.unk4.unk24.unk4 - other->unk28.unk4.unk24.unk4;
        dz = obj->unk0.unk28.unk4.unk24.unk8 - other->unk28.unk4.unk24.unk8;
        if (ABS_SHIFT(dx) < obj->unkB4.unk0 && ABS_SHIFT(dy) < obj->unkB4.unk4 && ABS_SHIFT(dz) < obj->unkB4.unk8) {
            func_8002FC90(other, obj->unkC8, -1, &obj->unkD0, &obj->unkCC);
            if (obj->unkC8 & 0x2000000) {
                func_8004D958(&obj->unk0);
            }
        }
    }
    return 0;
}

/* A kind 0x25 actor near it takes it (228E4's func_8003526C). */
void func_80030060(UnkStruct_8003015C *obj, UnkStruct_8002AD58 *other) {
    s32 dz;
    s32 dx;

    dz = obj->unk0.unk28.unk34.unk8 - other->unk28.unk34.unk8;
    dx = obj->unk0.unk28.unk34.unk0 - other->unk28.unk34.unk0;
    if (LENGTH2(dz, dx) < 0x3000) {
        if (obj->unkC8 & 0x20000) {
            func_8003526C((UnkStruct_800357C0 *) other);
        }
        if (obj->unkC8 & 0x2000000) {
            func_8004D958(&obj->unk0);
        }
    }
}

s32 func_8003015C(s32 msg, UnkStruct_8003015C *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8009AA38 *m;
    s32 angle;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8003015C);
        case 2:
            func_8002FA20(obj, (UnkStruct_8004D444 *) arg2, arg3);
            return 0;
        case 0xA:
            if (((UnkStruct_8002AD58 *) arg2)->unk16 == 0x25 && obj->unk0.unk1C >= 0) {
                func_80030060(obj, (UnkStruct_8002AD58 *) arg2);
                return 0;
            }
            return func_8002F8B8(obj->unkC0, obj->unkC4, (UnkStruct_8002AD58 *) arg2, 0);
        case 0xB:
            if (obj->unk0.unk8 != 0) {
                return func_8002FF6C(obj, (UnkStruct_8002AD58 *) arg2);
            }
            return 0;
        case 6:
            if (obj->unkD4 != 0) {
                m = &obj->unk0.unk28.unk4;
                angle = (obj->unkC6 + (s32) arg2 * obj->unkD4) & 0xFFF;
                obj->unkC6 = angle;
                func_800188D0(angle, 0, 0, &m->unk0);
                func_80010750(m);
                func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
                if ((obj->unkC8 & 0xF0) && (D_8009FAA4 & 0x80)) {
                    obj->unk0.unk24 |= 0x2000000;
                }
            }
            return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

void func_800302E8(UnkStruct_80030960 *obj, uintptr_t arg1, s32 arg2) {
    UnkStruct_8004D444 *def;
    UnkStruct_800302E8 *rec;
    UnkStruct_8009AA38 *m;
    s32 k;

    func_8002AD58(2, &obj->unk0, arg1, arg2);
    def = (UnkStruct_8004D444 *) arg1;
    rec = (UnkStruct_800302E8 *) def->unk8;
    obj->unkC6 = rec->unk2A;
    obj->unkBC = rec->unk25;
    obj->unkBA = rec->unk26;
    obj->unkB4 = rec->unk2C | 0x1000000;
    obj->unkC4 = rec->unk34;
    obj->unkBE = rec->unk32;
    obj->unkBD = 0;
    obj->unkCC = 0;
    k = GROUND_KIND(rec->unk24);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k) + (rec->unk28 << 4);
    obj->unk0.unk24 |= 0x800001;
    m = &obj->unk0.unk28.unk4;
    func_800188D0(rec->unk30, 0, 0, &m->unk0);
    func_80010750(m);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkA0, 1, 0);
    func_80013BD8(&obj->unkD4,
                  def->unk4->unk4[2].unk4.unk1 != NULL ? (UnkStruct_8003CDAC *) def->unk4->unk4[2].unk4.unk1->unk0 : NULL, 0);
    if (obj->unkD4.unk0->unk10 != NULL) {
        func_80044988(obj->unkD4.unk0->unk10, &obj->unk120, 1, 0);
    }
    func_80017668(&obj->unk0.unk28, 0, &obj->unkD4.unk4.unk24);
    obj->unkC8 = 0;
}

/* An actor near enough opens it, or gets what it gives. */
void func_80030498(UnkStruct_80030960 *obj, UnkStruct_8002AD58 *other) {
    UnkStruct_8003CF6C *mine;
    UnkStruct_8003CF6C *its;
    s32 dz;
    s32 dx;
    s32 dy;
    s32 d;
    s32 near;
    u8 state;

    state = obj->unkBD;
    if (state == 0 || state == 2) {
        mine = &obj->unk0.unk28;
        its = &other->unk28;
        dz = mine->unk34.unk8 - its->unk34.unk8;
        dx = mine->unk34.unk0 - its->unk34.unk0;
        d = LENGTH2(dz, dx);
        if (state == 0) {
            near = (obj->unkC6 << 4) + its->unk40 + 0x4000;
        } else {
            near = obj->unk0.unk28.unk40 + its->unk40;
        }
        if (d < near) {
            dy = mine->unk34.unk4 - its->unk34.unk4;
            if (LENGTH2(d, dy) < near) {
                switch (obj->unkBD) {
                    case 0:
                        func_800448D8(&obj->unkA0, 1, 1, 1);
                        obj->unkBD = 1;
                        break;
                    case 2:
                        obj->unkBD = 5;
                        obj->unkCC = 400;
                        if (other->unk16 == 0x12) {
                            other = &((UnkStruct_80052D7C *) other)->unkB4->unk0;
                        }
                        obj->unkD0 = other;
                        break;
                }
            }
        }
    }
}

s32 func_800306A0(UnkStruct_80030960 *obj, s32 dt) {
    UnkStruct_8003D680 desc;
    UnkStruct_80047088 *who;
    u32 event;

    if (obj->unkBD == 5) {
        if (obj->unkCC == 400) {
            who = (UnkStruct_80047088 *) obj->unkD0;
            func_8002FC90(&who->unk0, obj->unkB4, obj->unkC4, NULL, NULL);
            if (obj->unk0.unk9C != NULL && *obj->unk0.unk9C != 0 && !(obj->unk0.unk24 & 0x100000)) {
                func_80069D68(obj->unk0.unk9C, 0, who->unk0.unk14 & 0x7FFF, &obj->unk0);
            }
            if (who->unk0.unk16 == 1) {
                who->unkAC->unkA0 = 1;
                if (who->unkDC != NULL) {
                    desc.unk49 = 0x40;
                    desc.unk44 = &who->unkDC->unk0.unk28;
                    func_800402DC(&who->unk0, 0xC8, &desc, 1, NULL);
                }
            }
        }
        obj->unkCC -= dt;
        if (obj->unkCC <= 0) {
            if (obj->unkD0 != NULL && obj->unkD0->unk16 == 1) {
                ((UnkStruct_80047088 *) obj->unkD0)->unkAC->unkA0 = 0;
                func_800448D8(&obj->unkA0, 3, 1, 1);
                obj->unkBD = 3;
            }
        }
    }
    if (obj->unkBD == 2 || obj->unkBD == 5) {
        if (obj->unkD4.unk0->unk10 != NULL) {
            func_80044B34(NULL, &obj->unk120, dt, 0);
            func_800175F8(&obj->unkD4, obj->unk120.unkC);
        }
        if (obj->unkB4 & 0xF0) {
            obj->unkC8 = (obj->unkC8 - (dt << 4)) & 0xFFF;
        } else {
            obj->unkC8 = (obj->unkC8 + (dt << 2)) & 0xFFF;
        }
        func_800188D0(obj->unkC8, 0, 0, &obj->unkD4.unk4.unk0);
    }
    event = func_80044B34(&obj->unk0, &obj->unkA0, dt, 0);
    func_800175F8(&obj->unk0.unk28, obj->unkA0.unkC);
    event >>= 1; switch (event & 0x3F) {
        case 1:
            obj->unkBD = 2;
            break;
        case 2:
            obj->unkBD = 4;
            if (obj->unkBE >= 0) {
                obj->unkC0 = obj->unkBE * 300;
            }
            break;
    }
    if (obj->unkBD == 4 && obj->unkBE >= 0) {
        obj->unkC0 -= dt;
        if (obj->unkC0 <= 0) {
            func_800448D8(&obj->unkA0, 0, 1, 0);
            obj->unkBD = 0;
        }
    }
    return 0;
}

s32 func_80030960(s32 msg, UnkStruct_80030960 *obj, uintptr_t arg2, s32 arg3) {
    u32 flags;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_80030960);
        case 2:
            func_800302E8(obj, arg2, arg3);
            return 0;
        case 0xA:
            if (obj->unkBD == 2 || obj->unkBD == 0) {
                if (func_8002F8B8(obj->unkBC, obj->unkBA, (UnkStruct_8002AD58 *) arg2, obj->unkBD == 2)) {
                    func_80030498(obj, (UnkStruct_8002AD58 *) arg2);
                }
            }
            return 1;
        case 3:
            if (obj->unkBD == 2 || obj->unkBD == 5) {
                if (obj->unk0.unk24 & 0x20) {
                    return 0;
                }
                func_8002AD58(msg, &obj->unk0, arg2, arg3);
                if ((obj->unkB4 & 0xF0) && (D_8009FAA4 & 0x80)) {
                    flags = 0x2000000;
                } else {
                    flags = 0;
                }
                return func_80017508(&obj->unkD4, &flags, 1);
            }
            break;
        case 6:
            return func_800306A0(obj, arg2);
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

s32 func_80030AD4(UnkStruct_80030D3C *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_80030AD4 *rec;
    s32 k;
    s32 on;
    u8 g;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    rec = (UnkStruct_80030AD4 *) def->unk8;
    obj->unkA0.unk8 = rec->unk24 * 2;
    obj->unkA0.unk0 = rec->unk28 * 2;
    obj->unkA0.unk4 = 0;
    k = GROUND_KIND(rec->unk2E);
    obj->unkA0.unk4 = func_80067684(&obj->unkA0, k) + (rec->unk2C << 4);
    g = rec->unk2F;
    on = GROUND_KIND(g);
    obj->unk0.unk28.unk4.unk24.unk4 = obj->unk0.unk28.unk34.unk4 =
        func_80067684(&obj->unk0.unk28.unk4.unk24, on) + (rec->unk36 << 4);
    obj->unk0.unk28.unk46 = obj->unk0.unk28.unk44 = rec->unk34;
    obj->unk0.unk28.unk40 = rec->unk34 << 4;
    obj->unkAD = rec->unk31;
    obj->unkAE = rec->unk32;
    if (obj->unk0.unk24 & 0x80000) {
        obj->unk0.unk28.unk4A &= ~0x10;
    }
    obj->unkAC = rec->unk30;
    obj->unk0.unk24 |= 0xA00011;
    if (obj->unkAD == 1 && obj->unkAE == 1) {
        obj->unkAD = 8;
    }
    return 0;
}

s32 func_80030C60(UnkStruct_80030D3C *obj, UnkStruct_8002AD58 *other, s32 arg2) {
    if (other->unk16 == 0x12) {
        other = &((UnkStruct_80052D7C *) other)->unkB4->unk0;
    }
    other->unk28.unk4.unk24 = obj->unkA0;
    func_80010750(&other->unk28.unk4);
    func_80010234(&other->unk28.unk0->unk34->unk8[other->unk28.unk48].unk0, &other->unk28.unk34, 1);
    if (other->unk16 == 1) {
        D_8009FA44[((UnkStruct_80047088 *) other)->unkAC->unkC1] = 300;
    }
    if (obj->unk0.unk94 != NULL) {
        func_80069D68(obj->unk0.unk94, 0, other->unk14 & 0x7FFF, &obj->unk0);
    }
    return 0;
}

s32 func_80030D3C(s32 msg, UnkStruct_80030D3C *obj, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_80030D3C);
        case 2:
            return func_80030AD4(obj, (UnkStruct_8004D444 *) arg2, arg3);
        case 0xA:
            return func_8002F8B8(obj->unkAD, obj->unkAE, (UnkStruct_8002AD58 *) arg2, 0);
        case 0xB:
            return func_80030C60(obj, (UnkStruct_8002AD58 *) arg2, arg3);
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xC:
        case 0xD:
            return 0;
        default:
            return func_8002AD58(msg, &obj->unk0, arg2, arg3);
    }
}

s32 func_80030DE0(UnkStruct_8003151C *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_80030DE0 *rec;
    s32 flat;
    s32 all;
    s32 k;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    rec = (UnkStruct_80030DE0 *) def->unk8;
    obj->unk0.unk28.unk40 = rec->unk24 << 4;
    obj->unk0.unk28.unk46 = obj->unk0.unk28.unk44 = rec->unk24;
    obj->unkA1 = rec->unk29;
    obj->unkA2 = rec->unk2A;
    obj->unkA0 = rec->unk28;
    obj->unkA4 = 0;
    if (obj->unk0.unk16 == 0x26) {
        obj->unkA8 = NULL;
        obj->unkAC = rec->unk2C;
        obj->unkB0 = rec->unk2E - 1;
        obj->unkB1 = 1;
        obj->unkB2 = rec->unk32 / 2;
        obj->unkB4 = rec->unk34 / 2;
        obj->unkB6 = rec->unk30 / 2;
        flat = (obj->unkB2 * obj->unkB2 + obj->unkB6 * obj->unkB6) >> 8;
        all = flat + ((obj->unkB4 * obj->unkB4) >> 8);
        flat = SquareRoot12(flat) << 2;
        all = SquareRoot12(all) << 2;
        obj->unk0.unk28.unk40 = all;
        obj->unk0.unk28.unk46 = flat >> 4;
        obj->unk0.unk28.unk44 = rec->unk34 / 2;
    }
    if (obj->unk0.unk24 & 0x80000) {
        obj->unk0.unk28.unk4A &= ~0x10;
    }
    k = GROUND_KIND(rec->unk26);
    obj->unk0.unk28.unk4.unk24.unk4 = obj->unk0.unk28.unk34.unk4 = func_80067684(&obj->unk0.unk28.unk4.unk24, k);
    obj->unk0.unk24 |= 0xA00011;
    if (obj->unkA0 & 8) {
        obj->unkA1 = 7;
    }
    return 0;
}

/* Its commands: 0x78 and 0x79, what may enter; 0x7A, on or off. */
void func_80031004(UnkStruct_8003151C *obj) {
    s32 i;
    s32 what;
    s32 arg;

    i = 0;
    while (i < 4) {
        what = obj->unk0.unkC[i].unk0;
        if (what == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (what) {
            case 0x78:
                obj->unkA2 = arg;
                break;
            case 0x79:
                obj->unkA1 = arg;
                break;
            case 0x7A:
                if (arg != 0) {
                    obj->unkA0 &= ~0x10;
                    if ((obj->unkA0 & 0x20) && obj->unk0.unk9C != NULL && *obj->unk0.unk9C != 0) {
                        func_80069D68(obj->unk0.unk9C, 0, -1, &obj->unk0);
                    }
                } else {
                    obj->unkA0 |= 0x10;
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(&obj->unk0, i);
    }
}

s32 func_80031120(UnkStruct_8003151C *obj, UnkStruct_8002AD58 *other, s32 arg2) {
    UnkStruct_80036624 *shot;

    obj->unkA4 = D_8009FAA4;
    if (obj->unkA0 & 8) {
        shot = (UnkStruct_80036624 *) other;
        shot->unkC4 = shot->unkC8;
        shot->unkD8 = shot->unkC4->unk8;
        shot->unkC8 = &obj->unk0;
        shot->unkCC = obj->unk0.unk8;
        shot->unkE0 = 1;
        shot->unkD4 = 218;
        shot->unkD2 = 0x100;
        shot->unk0.unk78.unk0 >>= 1;
        shot->unk0.unk78.unk4 >>= 1;
        shot->unk0.unk78.unk8 >>= 1;
        shot->unk0.unk84 = 0;
    }
    if (obj->unkA0 & 1) {
        other->unk24 |= 0x4000000;
        func_8004D958(other);
    }
    if (obj->unkA0 & 2) {
        if (obj->unk0.unk94 != NULL) {
            func_80069D68(obj->unk0.unk94, 0, other->unk14 & 0x7FFF, &obj->unk0);
        }
    } else {
        func_8004D958(&obj->unk0);
    }
    return 0;
}

/* Whether the actor is in its box, which its matrix turns. */
s32 func_80031238(UnkStruct_8003151C *obj, UnkStruct_8002AD58 *other) {
    UnkStruct_800188D0 m;
    UnkStruct_80044610 d;
    UnkStruct_8003CF6C *a;
    UnkStruct_8003CF6C *b;
    s32 r;
    s32 e;
    s32 g;

    a = &obj->unk0.unk28;
    b = &other->unk28;
    e = a->unk34.unk0 - b->unk34.unk0;
    e = ABS_SHIFT(e);
    r = ((s16) a->unk46 + (s16) b->unk46) << 4;
    if (r < e) {
        return 0;
    }
    g = a->unk34.unk8 - b->unk34.unk8;
    g = ABS_SHIFT(g);
    if (r < g) {
        return 0;
    }
    e = a->unk34.unk4 - b->unk34.unk4;
    e = ABS_SHIFT(e);
    if (((s16) a->unk44 + (s16) b->unk44) << 4 < e) {
        return 0;
    }
    func_80019470(&other->unk28.unk4.unk0, &m);
    d.unk0 = b->unk34.unk0 - a->unk4.unk24.unk0;
    d.unk4 = b->unk34.unk4 - a->unk4.unk24.unk4;
    d.unk8 = b->unk34.unk8 - a->unk4.unk24.unk8;
    func_80010820(&m);
    func_8001006C(&d, &d, 1);
    r = (s16) b->unk46;
    e = d.unk0 >> 4;
    e = ABS_SHIFT(e);
    if (r + obj->unkB2 < e) {
        return 0;
    }
    g = d.unk8 >> 4;
    g = ABS_SHIFT(g);
    if (r + obj->unkB6 < g) {
        return 0;
    }
    e = d.unk4 >> 4;
    e = ABS_SHIFT(e);
    return obj->unkB4 + (s16) b->unk44 >= e;
}

void func_800313F0(UnkStruct_8003151C *obj) {
    UnkStruct_8002AD58 *on;

    if (obj->unkB1 != 0) {
        obj->unkB1 = 0;
        on = func_8004D69C(obj->unkAC);
        if (on != NULL) {
            obj->unkAC = on->unk8;
            obj->unkA8 = on;
        }
    }
    on = obj->unkA8;
    if (on != NULL && on->unk8 == obj->unkAC) {
        obj->unk0.unk28.unk4.unk0.unk0[0].unk0 = on->unk28.unk4.unk0.unk0[0].unk0;
        obj->unk0.unk28.unk4.unk0.unk0[0].unk4 = on->unk28.unk4.unk0.unk0[0].unk4;
        obj->unk0.unk28.unk4.unk0.unk0[0].unk8 = on->unk28.unk4.unk0.unk0[0].unk8;
        obj->unk0.unk28.unk4.unk0.unk0[1].unk0 = on->unk28.unk4.unk0.unk0[1].unk0;
        obj->unk0.unk28.unk4.unk0.unk0[1].unk4 = on->unk28.unk4.unk0.unk0[1].unk4;
        obj->unk0.unk28.unk4.unk0.unk0[1].unk8 = on->unk28.unk4.unk0.unk0[1].unk8;
        obj->unk0.unk28.unk4.unk0.unk0[2].unk0 = on->unk28.unk4.unk0.unk0[2].unk0;
        obj->unk0.unk28.unk4.unk0.unk0[2].unk4 = on->unk28.unk4.unk0.unk0[2].unk4;
        obj->unk0.unk28.unk4.unk0.unk0[2].unk8 = on->unk28.unk4.unk0.unk0[2].unk8;
        if (obj->unkB0 < 0) {
            obj->unk0.unk28.unk4.unk24 = on->unk28.unk4.unk24;
        } else {
            func_80017668(&on->unk28, obj->unkB0, &obj->unk0.unk28.unk4.unk24);
        }
        obj->unk0.unk28.unk34 = obj->unk0.unk28.unk4.unk24;
    }
}

s32 func_8003151C(s32 msg, UnkStruct_8003151C *obj, uintptr_t arg2, s32 arg3) {
    s32 yes;

    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8003151C);
        case 2:
            return func_80030DE0(obj, (UnkStruct_8004D444 *) arg2, arg3);
        case 0xA:
            if (obj->unkA0 & 0x10) {
                return 0;
            }
            yes = func_8002F8B8(obj->unkA1, obj->unkA2, (UnkStruct_8002AD58 *) arg2, (obj->unkA0 >> 2) & 1);
            if (yes) {
                if (obj->unk0.unk16 == 0x26) {
                    yes = func_80031238(obj, (UnkStruct_8002AD58 *) arg2);
                }
                if (yes && obj->unkA4 == D_8009FAA4 && (obj->unkA0 & 4)) {
                    yes = 0;
                }
            }
            return yes;
        case 0xB:
            return func_80031120(obj, (UnkStruct_8002AD58 *) arg2, arg3);
        case 6:
            if (obj->unk0.unkC[0].unk0 != 0) {
                func_80031004(obj);
            }
            if (obj->unk0.unk16 == 0x26) {
                func_800313F0(obj);
            }
            return 0;
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 0xC:
        case 0xD:
            return 0;
        default:
            return func_8002AD58(msg, &obj->unk0, arg2, arg3);
    }
}

/* What is left where an actor was: a still model (73BA8), or, without room
   for one or without the actor's flag 0x1000, a kind 0x17. */
s32 func_80031690(UnkStruct_8002AD58 *obj) {
    UnkStruct_8004D444 def;
    UnkStruct_800317BC rec;
    UnkStruct_80083A10 still;
    s32 time;

    if (obj->unk24 & 0x1000) {
        still.unk1D = 0;
        still.unk1E = 0;
        still.unk22 = 0;
        still.unk0.unk1 = obj->unk8 + 0x10000;
        if (obj->unk24 & 0x800) {
            time = -1;
        } else {
            time = 18000;
        }
        if ((u8) func_80083A10(&still, obj->unk74, time, &obj->unk28.unk4)) {
            return -1;
        }
    }
    def.unk0 = func_8003190C;
    def.unk4 = NULL;
    def.unk8 = &rec.unk0;
    def.unkC = NULL;
    rec.unk0.unk4 = 0x17;
    rec.unk0.unk21 = 0;
    rec.unk0.unk20 = 0;
    rec.unk0.unk0.unk1 = 0;
    rec.unk0.unk1D = 0;
    rec.unk0.unk1E = 0;
    rec.unk0.unk1F = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk0.unk18 = 0;
    rec.unk0.unk1A = 0;
    rec.unk24 = obj->unk74;
    rec.unk28 = &obj->unk28.unk4;
    rec.unk0.unk14 = 0xD1;
    if (obj->unk24 & 0x1000) {
        rec.unk0.unk14 = 0xD5;
    } else {
        rec.unk0.unk14 = 0xD1;
    }
    rec.unk0.unk8 = obj->unk28.unk4.unk24;
#ifdef TARGET_PC
    rec.unk0.unk1C = 0; /* (its side: never set, though func_8006C224 reads it) */
#endif
    return func_8004D4D4(&def);
}

void func_800317BC(UnkStruct_8002AD58 *obj, UnkStruct_8004D444 *def, s32 arg2) {
    UnkStruct_800317BC *rec;

    func_8002AD58(2, obj, (uintptr_t) def, arg2);
    rec = (UnkStruct_800317BC *) def->unk8;
    func_80013BD8(&obj->unk28, rec->unk24, 0);
    obj->unk28.unk4.unk0.unk0[0].unk0 = rec->unk28->unk0.unk0[0].unk0;
    obj->unk28.unk4.unk0.unk0[0].unk4 = rec->unk28->unk0.unk0[0].unk4;
    obj->unk28.unk4.unk0.unk0[0].unk8 = rec->unk28->unk0.unk0[0].unk8;
    obj->unk28.unk4.unk0.unk0[1].unk0 = rec->unk28->unk0.unk0[1].unk0;
    obj->unk28.unk4.unk0.unk0[1].unk4 = rec->unk28->unk0.unk0[1].unk4;
    obj->unk28.unk4.unk0.unk0[1].unk8 = rec->unk28->unk0.unk0[1].unk8;
    obj->unk28.unk4.unk0.unk0[2].unk0 = rec->unk28->unk0.unk0[2].unk0;
    obj->unk28.unk4.unk0.unk0[2].unk4 = rec->unk28->unk0.unk0[2].unk4;
    obj->unk28.unk4.unk0.unk0[2].unk8 = rec->unk28->unk0.unk0[2].unk8;
    obj->unk78 = obj->unk28.unk4.unk0.unk0[2];
    func_80010750(&obj->unk28.unk4);
    func_80010234(&obj->unk28.unk0->unk34->unk8[obj->unk28.unk48].unk0, &obj->unk28.unk34, 1);
}

s32 func_8003190C(s32 msg, UnkStruct_8002AD58 *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 1:
            return SIZES_OF(UnkStruct_8002AD58);
        case 2:
            func_800317BC(obj, (UnkStruct_8004D444 *) arg2, arg3);
        case 4:
            return 0;
        case 6:
            return 0;
    }
    return func_8002AD58(msg, obj, arg2, arg3);
}

void func_80031984(void) {
    D_8009F6F8 = NULL;
}

void func_80031990(void) {
    UnkStruct_800319D4 *box;
    UnkStruct_800319D4 *next;

    for (box = D_8009F6F8; box != NULL; box = next) {
        next = box->unk24;
        func_800181D4(box);
    }
    D_8009F6F8 = NULL;
}

void func_800319D4(UnkStruct_80019C38 *entry) {
    UnkStruct_800319D4_2 *rec;
    UnkStruct_800319D4 *box;
    s32 k;

    rec = (UnkStruct_800319D4_2 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4);
    box = ALLOC(UnkStruct_800319D4, 3);
    box->unk24 = D_8009F6F8;
    D_8009F6F8 = box;
    box->unk18 = entry->unk24;
    box->unk8 = rec->unk0;
    box->unk0 = rec->unk8.unk0 >> 8;
    box->unk4 = rec->unk8.unk8 >> 8;
    k = GROUND_KIND(rec->unk1A);
    box->unk2 = func_80067684(&rec->unk8, k) >> 8;
    box->unkC = rec->unk16 / 2;
    box->unkE = rec->unk18 / 2;
    box->unk10 = rec->unk14 / 2;
    box->unk12 = rec->unk1C;
    box->unk14 = rec->unk1B;
    box->unk1C = NULL;
    box->unk20 = -1;
    box->unk15 = 0;
    box->unk16 = func_80019668() & 0xFF;
    func_800181D4(entry);
}

/* Whether a circle touches a box of flag 0x40. */
s32 func_80031B40(UnkStruct_80044610 *pos, s32 radius) {
    UnkStruct_800319D4 *box;
    s32 found;
    s32 d;

    found = 0;
    for (box = D_8009F6F8; box != NULL; box = box->unk24) {
        if (box->unk14 & 0x40) {
            d = pos->unk0 - (box->unk0 << 8);
            if (ABS_SHIFT(d) - radius <= box->unkC << 4) {
                d = pos->unk8 - (box->unk4 << 8);
                if (ABS_SHIFT(d) - radius <= box->unk10 << 4) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}

/* Command 0x7C of the box `key`: on (1), off (0) or gone. */
void func_80031BEC(s32 key, s32 what, s32 arg) {
    UnkStruct_800319D4 *box;

    for (box = D_8009F6F8; box != NULL; box = box->unk24) {
        if (box->unk8 == key) {
            if (what == 0x7C) {
                if (arg == 1) {
                    box->unk16 = 0;
                    box->unk14 &= ~0x10;
                } else if (arg == 0) {
                    box->unk14 |= 0x10;
                } else {
                    box->unk15 = 1;
                }
            }
            return;
        }
    }
}

/* Runs the box's text if the actor is in it: whether the box goes. */
u8 func_80031C74(UnkStruct_800319D4 *box, UnkStruct_8002AD58 *actor) {
    s32 r;
    s32 d;

    r = actor->unk28.unk40;
    d = (box->unk0 << 8) - actor->unk28.unk4.unk24.unk0;
    if (ABS_SHIFT(d) - r - (box->unkC << 4) >= 0) {
        return 0;
    }
    d = (box->unk4 << 8) - actor->unk28.unk4.unk24.unk8;
    if (ABS_SHIFT(d) - r - (box->unk10 << 4) >= 0) {
        return 0;
    }
    d = (box->unk2 << 8) - actor->unk28.unk4.unk24.unk4;
    if (ABS_SHIFT(d) - r - (box->unkE << 4) >= 0) {
        return 0;
    }
    if (actor->unk16 == 1 && (box->unk14 & 4) && ((UnkStruct_80047088 *) actor)->unkAC->unk3C.unk4 != 0) {
        return 0;
    }
    if (box->unk18 != NULL) {
        func_80069D68(box->unk18, 0, actor->unk14 & 0x7FFF, NULL);
    }
    if (actor->unk16 != 1 && (box->unk14 & 1)) {
        actor->unk24 |= 0x4000000;
        func_8004D958(actor);
    }
if (box->unk14 & 2) {
        return 0;
    }
    return 1;
}

void func_80031DE8(s32 dt) {
    UnkStruct_800319D4 *box;
    UnkStruct_800319D4 *last;
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 *near;
    s32 i;
    s32 dz;
    s32 dx;
    u16 wait;
    s32 least;
    s32 d;

    last = NULL;
    for (box = D_8009F6F8; box != NULL;) {
        if (box->unk15 != 0) {
            goto gone;
        }
        if (!(box->unk14 & 0x10)) {
            if (box->unk12 != -1) {
                if (box->unk1C != NULL && box->unk20 != box->unk1C->unk8) {
                    box->unk1C = NULL;
                    box->unk16 = 600;
                    goto next;
                }
                if (box->unk16 < dt) {
                    near = NULL;
                    for (i = 0; i < D_800A8F90.unk0; i++) {
                        actor = NEAR_ACTORS[i];
                        if (actor->unk8 > 0 && actor->unk14 == box->unk12 && actor->unk16 != 0x15 && actor->unk16 != 0x12) {
                            dz = actor->unk28.unk4.unk24.unk0 - (box->unk0 << 8);
                            dz = ABS_SHIFT(dz);
                            d = actor->unk28.unk4.unk24.unk8 - (box->unk4 << 8);
                            dx = ABS_SHIFT(d);
                            dz += dx - (dz < dx ? dz : dx) / 2;
                            if (near == NULL || dz < least) {
                                near = actor;
                                least = dz;
                            }
                        }
                    }
                    if (box->unk1C != near) {
                        box->unk1C = near;
                        if (near != NULL) {
                            box->unk20 = near->unk8;
                        }
                    }
                    d = func_80019668();
                    wait = box->unk16 + 600;
                    box->unk16 = wait + (d & 0x3F);
                    if (near == NULL) {
                        goto next;
                    }
                    box->unk16 += 600;
                }
                near = box->unk1C;
                box->unk16 -= dt;
            } else {
                i = 0;
            again:
                near = &D_8009FA58[i]->unk0;
            }
            if (near != NULL && func_80031C74(box, near)) {
            gone:
                if (last != NULL) {
                    last->unk24 = box->unk24;
                } else {
                    D_8009F6F8 = box->unk24;
                }
                func_800181D4(box);
                box = last;
            } else if (box->unk12 == -1) {
                i++;
                while (i < 2) {
                    if (D_8009FA58[i] != NULL) {
                        goto again;
                    }
                    i++;
                }
            }
        }
    next:
        last = box;
        if (box == NULL) {
            break;
        }
        box = box->unk24;
    }
}
