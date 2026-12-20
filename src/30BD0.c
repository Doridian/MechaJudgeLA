#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "30BD0.h"
#include "1ADB4.h"
#include "2B10C.h"
#include "34DB0.h"
#include "356F8.h"
#include "39C00.h"
#include "3803C.h"
#include "4214.h"
#include "51FD8.h"
#include "550BC.h"
#include "48F14.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"
#include "3D084.h"
#include "game/fixed.h"

/* 30BD0's .sdata, still in the asm (14FA8's piece): declared as commons
   so that they are reached through $gp, as the original does. */
s32 D_8009F318; /* how many UnkStruct_80040E60 there are */
/* (4214's .sbss piece) */
s32 D_8009FAB0; /* how many particles there are (UnkStruct_80042764) */

/* func_800410BC's settings, set by func_800413EC and func_80041428 for
   one call (commons too: D_8009F324 to D_8009F329 in 14FA8's .sdata
   piece, the rest in 4214's .sbss piece). */
s32 D_8009F324; /* the inner radius: nearer is not hit */
u8 D_8009F328;  /* 1: only ahead (func_80041428) */
u8 D_8009F329;  /* 1: only near in height; 2: not below either (func_800413EC) */
s32 D_8009F700; /* power per distance, 16.16 */
s32 D_8009F704; /* the radius */
s16 D_8009F710; /* how far ahead, a 16th */
s16 D_8009F718; /* the direction's x, a 16th */
s16 D_8009F71C; /* and its z */

void func_800403D0(UnkStruct_80040E60 *obj) {
    if (obj->unk66 & 0x100) {
        if (obj->unk94 < 0x10) {
            goto none;
        }
        obj->unk92 = obj->unk90 = obj->unk8E = ((obj->unk87 + obj->unk88 + obj->unk89) << 12) / obj->unk94;
    } else {
        if (obj->unk94 < 0x10) {
        none:
            obj->unk8E = 0;
            obj->unk90 = 0;
            obj->unk92 = 0;
            return;
        }
        obj->unk8E = ((obj->unk8B - obj->unk87) << 12) / obj->unk94;
        obj->unk90 = ((obj->unk8C - obj->unk88) << 12) / obj->unk94;
        obj->unk92 = ((obj->unk8D - obj->unk89) << 12) / obj->unk94;
    }
}

/* fake: s32, though it returns nothing (func_80040A00's call only matches
   so: $v0 is the call's) */
s32 func_80040550(UnkStruct_80040E60 *obj, s32 n) {
    if (obj->unk6C->unk9 == 0) {
        return;
    }
    if (obj->unk6C->unkB != 0) {
        if (obj->unk6C->unkB >= n) {
            obj->unk6C->unkB -= n;
            return;
        }
        n -= obj->unk6C->unkB;
        obj->unk6C->unkB = 0;
    }
    if (obj->unk6C->unkA != 0) {
        if (obj->unk6C->unkA >= n) {
            obj->unk6C->unkA -= n;
            return;
        }
        n -= obj->unk6C->unkA;
        obj->unk6C->unkA = 0;
    }
    if (obj->unk6C->unk9 != 0) {
        if (obj->unk6C->unk9 < n) {
            obj->unk6C->unk9 = 0;
        } else {
            obj->unk6C->unk9 -= n;
        }
    }
}

void func_80040600(UnkStruct_80040E60 *obj, s32 d0, s32 d1, s32 d2) {
    if (d0 > 0) {
        d0 += obj->unk6C->unk9;
        if (d0 >= obj->unk8B) {
            obj->unk6C->unk9 = obj->unk8B;
        } else {
            obj->unk6C->unk9 = d0;
        }
    } else if (d0 < 0) {
        d0 += obj->unk6C->unk9;
        if (obj->unk8B >= d0) {
            obj->unk6C->unk9 = obj->unk8B;
        } else {
            obj->unk6C->unk9 = d0;
        }
    }
    if (d1 > 0) {
        d1 += obj->unk6C->unkA;
        if (d1 >= obj->unk8C) {
            obj->unk6C->unkA = obj->unk8C;
        } else {
            obj->unk6C->unkA = d1;
        }
    } else if (d1 < 0) {
        d1 += obj->unk6C->unkA;
        if (obj->unk8C >= d1) {
            obj->unk6C->unkA = obj->unk8C;
        } else {
            obj->unk6C->unkA = d1;
        }
    }
    if (d2 > 0) {
        d2 += obj->unk6C->unkB;
        if (d2 >= obj->unk8D) {
            obj->unk6C->unkB = obj->unk8D;
        } else {
            obj->unk6C->unkB = d2;
        }
    } else if (d2 < 0) {
        d2 += obj->unk6C->unkB;
        if (obj->unk8D >= d2) {
            obj->unk6C->unkB = obj->unk8D;
        } else {
            obj->unk6C->unkB = d2;
        }
    }
}

u8 func_80040734(UnkStruct_80040E60 *obj, UnkStruct_80044610 *pos) {
    UnkStruct_80049C38 record;
    UnkStruct_800498F0 *block;
    s16 size;
    u16 t;
    s32 n;

    t = obj->unk0.unk12;
    if ((s16) t < 0x28) {
        size = 0x50;
    } else {
        size = t * 2;
    }
    record.unk18 = record.unk1A = size;
    record.unk8 = *pos;
    record.unk14 = obj->unk66 | 0x40;
    record.unk16 = record.unk8.unk4 >> 4;
    record.unk1C = obj->unk7A;
    record.unk1E = obj->unk7C;
    record.unk22 = -1;
    record.unk28 = obj->unk78;
    record.unk20 = 0;
    record.unk23 = obj->unk87;
    record.unk24 = obj->unk88;
    record.unk25 = obj->unk89;
    n = func_8005A6A4(obj->unk64, &record, &block);
    obj->unk6C = block;
    if (block == NULL) {
        obj->unk0.unkF |= 1;
        return 0;
    }
    if (obj->unk0.unk16 == 0) {
        obj->unk0.unk16 = obj->unk0.unkC = n;
    }
    obj->unk6C->unk9 = obj->unk87;
    obj->unk6C->unkA = obj->unk88;
    obj->unk6C->unkB = obj->unk89;
    return 1;
}

/* This kind's handler (func_80040E60). */
s32 func_80040874(s32 msg, UnkStruct_8003C14C *arg1, s32 arg2, s32 arg3) {
    UnkStruct_8009AA38 *m;

    if (func_8003C7B8(msg, arg1, arg2, arg3) != 0 || msg == 1) {
        return 0;
    }
    switch ((u32) msg) {
        case 0:
            m = func_8003D9F8(arg1->unk1C != NULL ? arg1->unk1C->unk34 : NULL, arg1->unk1A, arg1->unkE, 1,
                              arg1->unk1C, &arg1->unk34);
            if (arg1->unk1A & 4) {
                func_8001B148(m, &((UnkStruct_80040E60 *) arg1)->unk70, &((UnkStruct_80040E60 *) arg1)->unk70, 1);
            }
            if (((UnkStruct_80040E60 *) arg1)->unk7A < 0) {
                ((UnkStruct_80040E60 *) arg1)->unk7A =
                    ((func_800196C4() & 0xFFF) * -((UnkStruct_80040E60 *) arg1)->unk7A) >> 12;
            }
            if (((UnkStruct_80040E60 *) arg1)->unk7C < 0) {
                ((UnkStruct_80040E60 *) arg1)->unk7C =
                    ((func_800196C4() & 0xFFF) * -((UnkStruct_80040E60 *) arg1)->unk7C) >> 12;
            }
            return func_80040734((UnkStruct_80040E60 *) arg1, &m->unk24);
        case 10:
            D_8009F318--;
            if (((UnkStruct_80040E60 *) arg1)->unk6C != NULL) {
                func_800498F0(((UnkStruct_80040E60 *) arg1)->unk6C);
                ((UnkStruct_80040E60 *) arg1)->unk6C = NULL;
            }
            func_800181D4(arg1);
            return 0;
        default:
            return func_8003C980(msg, arg1, arg2, arg3);
    }
}

/* Moves this kind's objects (the list of its kind, 2B10C's D_800A1070). */
void func_80040A00(UnkStruct_8003C14C *list, s32 dt) {
    UnkStruct_80044610 pos;
    UnkStruct_80040E60 *obj;
    UnkStruct_8003CF6C *model;
    s32 step;
    s32 size;
    s32 n;

    step = dt * 16;
    for (; list != NULL; list = list->unk0) {
        if (list->unkF & 8) {
            continue;
        }
        obj = (UnkStruct_80040E60 *) list;
        if (obj->unk6C == NULL) {
            continue;
        }
        if (obj->unk82 != 0) {
            obj->unk70.vy += (obj->unk82 * step) >> 12;
        }
        if (obj->unk68 & 1) {
            obj->unk0.unk34.unk24.unk0 += (obj->unk70.vx * step) >> 8;
            obj->unk0.unk34.unk24.unk4 += (obj->unk70.vy * step) >> 8;
            obj->unk0.unk34.unk24.unk8 += (obj->unk70.vz * step) >> 8;
        }
        if (obj->unk70.pad != 0) {
            obj->unk0.unk12 += (obj->unk70.pad * step) >> 12;
        }
        if (!(obj->unk66 & 4)) {
            obj->unk7A += (dt * obj->unk7E) >> 8;
            obj->unk7C += (dt * obj->unk80) >> 8;
        } else if (obj->unk7E != 0) {
            obj->unk7A += (dt * obj->unk7E) >> 8;
        }
        if (obj->unk94 > 0 && (obj->unk66 & 0x30)) {
            n = (obj->unk8E * dt) >> 8;
            if (obj->unk66 & 0x100) {
                func_80040550(obj, n);
            } else {
                func_80040600(obj, n, (obj->unk90 * dt) >> 8, (obj->unk92 * dt) >> 8);
            }
        }
        if (obj->unk0.unk12 < 0x28) {
            size = 0x500;
        } else {
            size = obj->unk0.unk12 << 5;
        }
        model = obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL;
        if (model != NULL) {
            if (!(obj->unk0.unk1A & 0x100)) {
                goto plain;
            }
            func_80010820(&model->unk4.unk0);
            /* one row: its place */
            func_8001006C(&obj->unk0.unk34.unk24, &pos, 1);
            pos.unk0 = obj->unk0.unk34.unk24.unk0 + model->unk4.unk24.unk0;
            pos.unk4 = obj->unk0.unk34.unk24.unk4 + model->unk4.unk24.unk4;
            pos.unk8 = obj->unk0.unk34.unk24.unk8 + model->unk4.unk24.unk8;
        } else {
            if (!(obj->unk0.unk1A & 0x100) || obj->unk0.unk1C == NULL) {
                goto plain;
            }
            func_80010820(&obj->unk0.unk1C->unk4.unk0.unk0);
            func_8001006C(&obj->unk0.unk34.unk24, &pos, 1);
            pos.unk0 = obj->unk0.unk34.unk24.unk0 + obj->unk0.unk1C->unk4.unk0.unk24.unk0;
            pos.unk4 = obj->unk0.unk34.unk24.unk4 + obj->unk0.unk1C->unk4.unk0.unk24.unk4;
            pos.unk8 = obj->unk0.unk34.unk24.unk8 + obj->unk0.unk1C->unk4.unk0.unk24.unk8;
        }
        func_80049980(obj->unk6C, pos.unk0, pos.unk8, pos.unk4, size, size, obj->unk7A, obj->unk7C, 0);
        continue;
    plain:
        func_80049980(obj->unk6C, obj->unk0.unk34.unk24.unk0, obj->unk0.unk34.unk24.unk8, obj->unk0.unk34.unk24.unk4,
                      size, size, obj->unk7A, obj->unk7C, 0);
    }
}

void func_80040DCC(UnkStruct_80040DCC *record) {
    UnkStruct_80040DCC *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = func_80017EBC(sizeof(UnkStruct_80040DCC), 2);
    if (copy == NULL) {
        return;
    }
    *copy = *record;
    func_8003C404(&copy->unk0);
}

UnkStruct_80040E60 *func_80040E60(UnkStruct_80040DCC *record) {
    UnkStruct_800188D0 m;
    UnkStruct_80040E60 *obj;
    s16 v;

    if (D_8009F318 >= 0x15F) {
        return NULL;
    }
    obj = func_80017EBC(sizeof(UnkStruct_80040E60), 1);
    if (obj == NULL) {
        return NULL;
    }
    func_8003C14C(&obj->unk0, &record->unk0);
    obj->unk64 = record->unk34;
    obj->unk0.unk12 = record->unk36;
    func_800188D0(record->unk38, -record->unk3A, 0, &m);
    obj->unk70.vx = ((m.unk0[2].unk0 >> 4) * record->unk3C.unk1.unk0) >> 12;
    obj->unk70.vy = ((m.unk0[2].unk4 >> 4) * record->unk3C.unk1.unk0) >> 12;
    obj->unk70.vz = ((m.unk0[2].unk8 >> 4) * record->unk3C.unk1.unk0) >> 12;
    obj->unk82 = record->unk3C.unk1.unk2;
    obj->unk70.pad = record->unk4A;
    obj->unk66 = record->unk56;
    obj->unk0.unk24 = func_80040874;
    obj->unk7A = record->unk4E;
    obj->unk7C = record->unk50;
    obj->unk7E = record->unk52;
    obj->unk80 = record->unk54;
    if (record->unk4C == 0) {
        v = -1;
    } else {
        v = 0x12C / record->unk4C;
    }
    obj->unk78 = v;
    obj->unk6C = NULL;
    obj->unk87 = record->unk41;
    obj->unk88 = record->unk42;
    obj->unk89 = record->unk43;
    obj->unk8B = record->unk45;
    obj->unk8C = record->unk46;
    obj->unk8D = record->unk47;
    obj->unk94 = record->unk48;
    obj->unk68 = record->unk3C.unk0 != 0;
    obj->unk0.unk8 = 0;
    obj->unk0.unkA = 1;
    D_8009F318++;
    func_800403D0(obj);
    return obj;
}

void func_80041070(UnkStruct_80019C38 *arg0) {
    /* the chunk's data starts 4 bytes into the record */
    func_80040DCC((UnkStruct_80040DCC *) (func_80019C38(arg0->unk0, arg0->unk20, 0x74414354, arg0->unk1C) - 4));
    func_800181D4(arg0);
}

#ifdef NON_MATCHING
/* 45 differing words (us 45, eu 45, de 45): D_8009F700 loaded before the distance's difference, and the first quotient's dividend in a1, not a0 */
/* Hits the actors within radius of pos (message 9), each by power less
   as much as it is farther (D_8009F700 a step of the distance). */
void func_800410BC(UnkStruct_80044610 *pos, s32 power, s32 radius, UnkStruct_8002AD58 *src) {
    UnkStruct_800410BC msg;
    UnkStruct_8002AD58 **cursor;
    UnkStruct_8002AD58 *actor;
    s32 n;
    s32 dist;
    s32 hit;
    s32 p;
    s32 dx;
    s32 dz;
    s32 d;

    p = power << 16;
    if (p > 0) {
        if (radius > 0) {
            d = radius >> 1;
            goto pos;
        }
        d = -radius;
        d >>= 1;
        goto neg;
    }
    if (radius > 0) {
        d = radius >> 1;
        p = -p;
    neg:
        D_8009F700 = -MULU_FIXED16(p, 0x80000000U / d);
    } else {
        p = -p;
        d = -radius;
        d >>= 1;
    pos:
        D_8009F700 = MULU_FIXED16(p, 0x80000000U / d);
    }
    D_8009F704 = radius;
    if (D_8009F324 > 0) {
        msg.unkC = 1;
    } else {
        msg.unkC = 0;
    }
    msg.unk4 = pos;
    if (src != NULL) {
        msg.unk0 = src->unk14;
        msg.unk8 = src;
    } else {
        msg.unk0 = 0;
        msg.unk8 = NULL;
    }
    cursor = D_800A8F90.unk8;
    for (n = D_800A8F90.unk0; n > 0; n--) {
        actor = *cursor++;
        if (actor->unk8 <= 0 || (actor->unk24 & 0x200080)) {
            continue;
        }
        hit = 0;
        dist = func_8001A750(pos, &actor->unk28.unk4.unk24);
        if (dist < D_8009F704 && dist >= D_8009F324) {
            if (D_8009F329 & 1) {
                if (actor->unk28.unk34.unk4 + actor->unk28.unk40 + 0x1000 < pos->unk4) {
                    continue;
                }
                if (!(D_8009F329 & 2)
                    && pos->unk4 < actor->unk28.unk34.unk4 - actor->unk28.unk40 - 0x1000) {
                    continue;
                }
            }
            if (D_8009F328) {
                dx = ((actor->unk28.unk4.unk24.unk0 - pos->unk0) << 4) / (dist >> 8);
                dz = ((actor->unk28.unk4.unk24.unk8 - pos->unk8) << 4) / (dist >> 8);
                if ((D_8009F718 * dx >> 12) + (D_8009F71C * dz >> 12) < D_8009F710) {
                    continue;
                }
            }
            hit = D_8009F704 - dist;
            hit = MUL_FIXED16(hit, D_8009F700) >> 16;
        }
        if (hit != 0) {
            msg.unkE = hit;
            actor->unk4(9, actor, (uintptr_t) &msg, 0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_800410BC);
#endif

/* func_800410BC with an inner radius, and only near in height (mode 2:
   not below either). */
void func_800413EC(UnkStruct_80044610 *pos, s32 power, s32 radius, s32 inner, UnkStruct_8002AD58 *src, s32 mode) {
    D_8009F324 = inner;
    D_8009F329 = mode | 1;
    func_800410BC(pos, power, radius, src);
    D_8009F329 = 0;
    D_8009F324 = 0;
}

#ifdef NON_MATCHING
/* 12 differing words (us 12, eu 12, de 12): the settings stored ahead of the direction's loads */
/* func_800410BC with an inner radius, and only ahead of dir. */
void func_80041428(UnkStruct_80044610 *pos, s32 power, s32 radius, s32 inner, UnkStruct_80044610 *dir, s32 ahead,
                   UnkStruct_8002AD58 *src) {
    D_8009F710 = ahead >> 4;
    D_8009F718 = dir->unk0 >> 4;
    D_8009F328 = 1;
    D_8009F324 = inner;
    D_8009F71C = dir->unk8 >> 4;
    func_800410BC(pos, power, radius, src);
    D_8009F328 = 0;
    D_8009F324 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041428);
#endif

/* Message 2: sets the actor up from what it is made from, at its height. */
void func_80041488(UnkStruct_80041B6C *obj, UnkStruct_8003AA94 *arg, s32 arg3) {
    UnkStruct_80041488 *rec;
    s32 ground;
    s32 i;

    func_8002AD58(2, &obj->unk0, (uintptr_t) arg, arg3);
    rec = (UnkStruct_80041488 *) arg->unk8.unk0;
    obj->unkC8 = rec->unk24;
    obj->unkA0[0] = rec->unk26[0] * 16;
    obj->unkA0[1] = rec->unk26[1] * 16;
    obj->unkA0[2] = rec->unk26[2] * 16;
    obj->unkAC[0] = (rec->unk2C[0] << 8) / 218;
    obj->unkAC[1] = (rec->unk2C[1] << 8) / 218;
    obj->unkAC[2] = (rec->unk2C[2] << 8) / 218;
    obj->unkB8 = (rec->unk32 * 16) / 300;
    obj->unkBC = (rec->unk34 * 16) / 300;
    obj->unkCB = 1;
    obj->unkC6 = rec->unk38;
    obj->unkC7 = rec->unk39;
    obj->unkCD = rec->unk3A;
    obj->unkCA = rec->unk25;
    obj->unkC9 = obj->unkCA - 1;
    obj->unkCC = obj->unk0.unk21;
    obj->unk0.unk21 = 0;
    if (obj->unkCA >= obj->unkC8) {
        obj->unkCB = 2;
        obj->unkCA = obj->unkC9 - 1;
    }
    if (obj->unkC6 & 5) {
        obj->unkC0 = 1;
    } else {
        obj->unkC0 = obj->unkAC[obj->unkC9];
    }
    obj->unkC4 = 0;
    func_8006314C(&obj->unk0, rec->unk39);
    func_800188D0(rec->unk36, 0, 0, &obj->unk0.unk28.unk4.unk0);
    ground = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0);
    for (i = 0; i < obj->unkC8; i++) {
        obj->unkA0[i] += ground;
    }
    obj->unk0.unk28.unk4.unk24.unk4 = obj->unkA0[obj->unkC9];
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
}

void func_80041728(UnkStruct_80041B6C *obj) {
    s32 i;
    s32 op;
    s32 arg;

    for (i = 0; i < 4;) {
        op = obj->unk0.unkC[i].unk0;
        if (op == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (op) {
            case 0x53:
                if (arg == 0) {
                    obj->unkC6 |= 2;
                } else {
                    obj->unkC6 &= ~2;
                }
                goto remove;
            case 0x52:
                if (arg == 0) {
                    obj->unkC0 = -1;
                } else if (arg >= 0xB) {
                    arg -= 0xB;
                    obj->unkCA = arg;
                    obj->unkC0 = -1;
                    obj->unk0.unk28.unk4.unk24.unk4 = obj->unkA0[arg];
                    func_80010750(&obj->unk0.unk28.unk4);
                    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34,
                                  1);
                } else {
                    arg -= 1;
                    if (obj->unkC0 > 0 && obj->unkC9 != arg) {
                        obj->unkCA = arg;
                        obj->unkCB = arg < obj->unkC9 ? 2 : 1;
                        obj->unkC0 = -1;
                    }
                }
            remove:
                func_8002A5B4(&obj->unk0, i);
                break;
            default:
                i++;
                break;
        }
    }
}

#ifdef NON_MATCHING
/* 2 differing words (us 2, eu 2, de 2): D_8009FA58's address built through v0 (fake: a do-while(0) around the countdown) */
/* Message 6: runs its commands, waits, or moves it towards unkCA. */
s32 func_80041880(UnkStruct_80041B6C *obj, s32 dt) {
    s32 i;
    u8 found;
    s32 cur;

    if (obj->unk0.unkC[0].unk0 != 0) {
        func_80041728(obj);
    }
    if (obj->unkC6 & 2) {
        return 0;
    }
    if (obj->unkC4 > 0) {
        obj->unkC4--;
        return 0;
    }
    found = 0;
    for (i = 0; i < 2; i++) {
        if (D_8009FA58[i] != NULL && &obj->unk0 == D_8009FA58[i]->unkC4 && D_8009FA58[i]->unkAC->unk3C.unk4 == 0) {
            found = 1;
            break;
        }
    }
    if (obj->unkC6 & 5) {
        if (obj->unkC0 >= 0) {
            if (!found || (obj->unkC6 & 4)) {
                return 0;
            }
            obj->unkC0 = -1;
        }
    } else {
        do {
            if (obj->unkC0 > 0) {
                obj->unkC0 -= dt;
                if (obj->unkC0 > 0) {
                    return 0;
                }
                obj->unkC0 = -1;
            } else if (obj->unkC0 == 0) {
                if (!found) {
                    return 0;
                }
                obj->unkC0 = -1;
            }
        } while (0);
    }
    obj->unk0.unk21 = obj->unkCC;
    cur = obj->unkCA;
    if (obj->unkCB == 1) {
        obj->unk0.unk28.unk4.unk24.unk4 += dt * obj->unkB8;
        if (obj->unk0.unk28.unk4.unk24.unk4 >= obj->unkA0[cur]) {
            obj->unkCA = cur + 1;
            if (obj->unkCA >= obj->unkC8) {
                obj->unkCA = cur - 1;
                obj->unkCB = 2;
            }
        }
    } else {
        obj->unk0.unk28.unk4.unk24.unk4 -= dt * obj->unkBC;
        if (obj->unk0.unk28.unk4.unk24.unk4 <= obj->unkA0[cur]) {
            obj->unkCA = cur - 1;
            if (obj->unkCA < 0) {
                obj->unkCA = cur + 1;
                obj->unkCB = 1;
            }
        }
    }
    if (cur != obj->unkCA) {
        obj->unk0.unk28.unk4.unk24.unk4 = obj->unkA0[cur];
        if (obj->unkC6 & 5) {
            obj->unkC0 = 1;
        } else {
            obj->unkC0 = obj->unkAC[cur];
        }
        obj->unkC9 = cur;
        if (obj->unk0.unk21 != 0) {
            obj->unk0.unk21 = 0;
            if (obj->unk0.unk24 & 0x400000) {
                func_800457B8(obj->unk0.unk8, obj->unk0.unk22);
                obj->unk0.unk24 &= ~0x400000;
            }
        }
        if (obj->unkCD != 0) {
            func_80047284(obj->unkCD, obj->unk0.unk28.unk4.unk24.unk0, obj->unk0.unk28.unk4.unk24.unk8, -1);
        }
    }
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041880);
#endif

/* The handler of UnkStruct_80041B6C's kind. */
s32 func_80041B6C(s32 msg, UnkStruct_80041B6C *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 1:
            return sizeof(UnkStruct_80041B6C);
        case 2:
            func_80041488(obj, (UnkStruct_8003AA94 *) arg2, arg3);
            return 0;
        case 5:
            func_80063194(&obj->unk0);
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            return 0;
        case 11:
            if (obj->unkC4 < 0x14) {
                obj->unkC4++;
            }
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            return 0;
        case 6:
            return func_80041880(obj, arg2);
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

/* The handler of UnkStruct_80041C6C's kind. */
s32 func_80041C6C(s32 msg, UnkStruct_80041C6C *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_80041CC8 *rec;

    switch ((u32) msg) {
        case 1:
            return sizeof(UnkStruct_80041C6C);
        case 2:
            func_8002AD58(2, &obj->unk0, arg2, arg3);
            rec = (UnkStruct_80041CC8 *) ((UnkStruct_8003AA94 *) arg2)->unk8.unk0;
            func_800188D0(rec->unk24, rec->unk26, 0, &obj->unk0.unk28.unk4.unk0);
            obj->unk0.unk28.unk4.unk24.unk4 = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0) + rec->unk28 * 16;
            obj->unkA0 = rec->unk2A;
            func_8006314C(&obj->unk0, obj->unkA0);
            func_80010750(&obj->unk0.unk28.unk4);
            func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
            return 0;
        case 6:
            return 0;
        case 5:
            func_80063194(&obj->unk0);
            /* fall through */
        case 11:
            func_8002AD58(msg, &obj->unk0, arg2, arg3);
            return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

/* Shows an actor of UnkStruct_80042330's kind (0x22) with id. */
void func_80041DC4(UnkStruct_8002AD58 *obj, s16 id) {
    if (obj->unk16 == 0x22) {
        ((UnkStruct_80042330 *) obj)->unkA4 = id;
        D_8009F9B0++;
        obj->unk24 |= 8;
        ((UnkStruct_80042330 *) obj)->unkA0 |= 1;
    }
}

/* Message 2: sets the actor up from what it is made from, its points a
   rectangle around its middle. */
s32 func_80041E0C(s32 msg, UnkStruct_80042330 *obj, UnkStruct_8003AA94 *arg2, s32 arg3) {
    UnkStruct_80041E0C *rec;
    s32 w;
    s32 h;
    s32 i;

    func_8002AD58(2, &obj->unk0, (uintptr_t) arg2, arg3);
    rec = (UnkStruct_80041E0C *) arg2->unk8.unk0;
    func_800188D0(rec->unk28, rec->unk2A, rec->unk2C, &obj->unk0.unk28.unk4.unk0);
    obj->unk0.unk28.unk4.unk24.unk4 = func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, 0, 0) + rec->unk2E * 16;
    obj->unk0.unk28.unk34 = obj->unk0.unk28.unk4.unk24;
    obj->unkA0 = 0;
    obj->unkA4 = -10;
    obj->unk0.unk24 = (obj->unk0.unk24 | 0x320005) & ~0x2308;
    obj->unkA1 = rec->unk30;
    w = (s16) rec->unk24 / 2;
    h = (s16) rec->unk26 / 2;
    for (i = 0; i < 15; i++) {
        obj->unkA8[i].pad = 0;
        obj->unkA8[i].vz = 0;
    }
    for (i = 0; i < 15; i += 3) {
        obj->unkA8[i].vx = w;
        obj->unkA8[i + 1].vx = 0;
        obj->unkA8[i + 2].vx = -w;
    }
    for (i = 0; i < 3; i++) {
        obj->unkA8[i].vy = h;
        obj->unkA8[i + 3].vy = h / 2;
        obj->unkA8[i + 6].vy = 0;
        obj->unkA8[i + 9].vy = -h / 2;
        obj->unkA8[i + 12].vy = -h;
    }
    obj->unkA2 = (u32) SquareRoot12((w * w + h * h) >> 8) >> 2;
    return 0;
}

/* Draws the quadrilateral of pts[0], pts[1], pts[3] and pts[4] with the
   texture's corner at uv, when all four are on the screen. */
void func_80042004(s32 uv, UnkStruct_8001047C *pts, u8 *flags) {
    UnkStruct_80016E6C *p;
    s32 f;

    f = flags[0] | flags[1] | flags[4] | flags[3];
    if (!(f & 1) && f == 0xC0) {
        p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->ft;
        p->addr = ((pts[0].unk4 + pts[1].unk4 + pts[4].unk4 + pts[3].unk4) >> 2) - 0x180;
        p->unk4 = 0x2C808080;
        p->unk16 = 0x11F;
        p->unkE = 0;
        p->len = 9;
        p->unk8 = pts[0].unk0;
        p->unk10 = pts[1].unk0;
        p->unk20 = pts[4].unk0;
        p->unk18 = pts[3].unk0;
        p->unk14.unk1 = uv + 0x1F;
        p->unk1C.unk1 = uv + 0xB00;
        p->unkC.unk1 = uv;
        p->unk24.unk1 = uv + 0xB1F;
    }
}

#ifdef NON_MATCHING
/* 12 differing words (us 12, eu 12, de 12): the pointer and the flags' base swap registers */
/* Message 3: draws the actor, if it is on the screen and faces it (or
   unkA1 has 1). */
void func_80042128(UnkStruct_80042330 *obj) {
    SVECTOR v;
    UnkStruct_8009AA38 m;
    UnkStruct_8001047C pts[15];
    u8 flags[15];
    UnkStruct_8001047C *p;
    s32 i;
    s32 uv;

    if (D_8009FAC8 != 0) {
        func_800178DC(&obj->unk0.unk28.unk4, &m);
        v.vx = m.unk24.unk0 >> 4;
        v.vy = m.unk24.unk4 >> 4;
        v.vz = m.unk24.unk8 >> 4;
        if ((u8) func_80019E70(&v, obj->unkA2 * 16) == 2
            && ((obj->unkA1 & 1)
                || v.vx * m.unk0.unk0[2].unk0 + v.vy * m.unk0.unk0[2].unk4 + v.vz * m.unk0.unk0[2].unk8 <= 0)) {
            func_80010750(&m);
            func_8001047C(obj->unkA8, pts, flags, 15);
            for (i = 0, p = pts, uv = 0xCC00; i < 10; uv += 0xC00) {
                func_80042004(uv, p, &flags[i]);
                p++;
                i++;
                func_80042004(uv + 0x20, p, &flags[i]);
                i += 2;
                p += 2;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042128);
#endif

/* Message 6: stops showing the actor when D_8009FAC8 is 0 again or
   D_8009F9B4 isn't its id any more. */
void func_8004228C(UnkStruct_80042330 *obj, s32 dt) {
    u8 flags;
    s32 shown;

    flags = obj->unkA0;
    if (flags & 1) {
        shown = D_8009FAC8;
        if ((flags & 2) && (shown == 0 || D_8009F9B4 != obj->unkA4)) {
            obj->unkA4 = -10;
            obj->unkA0 &= ~3;
            obj->unk0.unk24 &= ~8;
            D_8009F9B0--;
        } else if (shown != 0) {
            obj->unkA0 |= 2;
        }
    }
}

/* The handler of UnkStruct_80042330's kind. */
s32 func_80042330(s32 msg, UnkStruct_80042330 *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 1:
            return sizeof(UnkStruct_80042330);
        case 2:
            return func_80041E0C(msg, obj, (UnkStruct_8003AA94 *) arg2, arg3);
        case 3:
            if ((obj->unkA0 & 1) && !(obj->unk0.unk24 & 0x20)) {
                func_80042128(obj);
                return 1;
            }
            return 0;
        case 6:
            if (obj->unkA0 & 1) {
                func_8004228C(obj, arg2);
            }
            /* fall through */
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
            return 0;
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

#ifdef NON_MATCHING
/* 12 differing words (us 12, eu 12, de 12): the registers of first and the table's address */
/* Puts the actor in its player's unk300, or both players'. */
void func_800423F0(UnkStruct_800426A8 *obj) {
    s32 first;
    s32 last;
    s32 i;

    first = 0;
    last = 1;
    if (obj->unkA0 == 0) {
        last = first;
    } else if (obj->unkA0 == 1) {
        first = 1;
    }
    for (i = first; i <= last; i++) {
        if (D_8009FA58[i] != NULL && D_8009FA58[i]->unkAC != NULL) {
            D_8009FA58[i]->unkAC->unk300 = obj;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_800423F0);
#endif

#ifdef NON_MATCHING
/* 21 differing words (us 21, eu 21, de 21): the registers of first and the table's address */
/* Takes the actor out of its players' unk300. */
s32 func_80042470(s32 msg, UnkStruct_800426A8 *obj) {
    s32 first;
    s32 last;
    s32 i;

    first = 0;
    last = 1;
    if (obj->unkA0 == 0) {
        last = first;
    } else if (obj->unkA0 == 1) {
        first = 1;
    }
    for (i = first; i <= last; i++) {
        if (D_8009FA58[i] != NULL && D_8009FA58[i]->unkAC != NULL && D_8009FA58[i]->unkAC->unk300 == obj) {
            D_8009FA58[i]->unkAC->unk300 = NULL;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042470);
#endif

/* Message 2: sets the actor up from what it is made from. */
s32 func_80042504(s32 msg, UnkStruct_800426A8 *obj, UnkStruct_8003AA94 *arg2, s32 arg3) {
    UnkStruct_80042504 *rec;
    s32 i;

    func_8002AD58(2, &obj->unk0, (uintptr_t) arg2, arg3);
    obj->unk0.unk24 |= 0x20000D;
    rec = (UnkStruct_80042504 *) arg2->unk8.unk0;
    obj->unkA0 = rec->unk24;
    obj->unkA1 = 1;
    obj->unkA2 = rec->unk26;
    obj->unkA3 = rec->unk27;
    obj->unkA4 = rec->unk28;
    for (i = 0; i < 8; i++) {
        obj->unkA8[i] = rec->unk2C[i];
        obj->unkB0[i] = rec->unk34[i];
    }
    return 0;
}

/* Runs the actor's commands: 0x4B sets a field of unkA4, 0x4C the low bits
   of a byte of unkA8. */
void func_800425BC(UnkStruct_800426A8 *obj) {
    s32 i;
    s32 op;
    s32 arg;
    u32 n;

    for (i = 0; i < 4;) {
        op = obj->unk0.unkC[i].unk0;
        if (op == 0) {
            break;
        }
        arg = obj->unk0.unkC[i].unk1;
        switch (op) {
            case 0x4B:
                n = arg >> 3;
                arg &= 7;
                if (n < 8) {
                    n *= 3;
                    obj->unkA4 = (obj->unkA4 & ~(7 << n)) | (arg << n);
                }
                func_8002A5B4(&obj->unk0, i);
                break;
            case 0x4C:
                n = arg >> 5;
                arg &= 0x1F;
                if (n < 8) {
                    obj->unkA8[n] = (obj->unkA8[n] & 0xE0) | arg;
                }
                func_8002A5B4(&obj->unk0, i);
                break;
            default:
                i++;
                break;
        }
    }
}

/* The handler of UnkStruct_800426A8's kind. */
s32 func_800426A8(s32 msg, UnkStruct_800426A8 *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 1:
            return sizeof(UnkStruct_800426A8);
        case 2:
            return func_80042504(msg, obj, (UnkStruct_8003AA94 *) arg2, arg3);
        case 6:
            if (obj->unkA1) {
                func_800423F0(obj);
                obj->unkA1 = 0;
            }
            if (obj->unk0.unkC[0].unk0 != 0) {
                func_800425BC(obj);
            }
            /* fall through */
        case 3:
        case 4:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
            return 0;
        case 5:
            return func_80042470(msg, obj);
    }
    return func_8002AD58(msg, &obj->unk0, arg2, arg3);
}

UnkStruct_80042764 *func_80042764(UnkStruct_80043430 *obj) {
    UnkStruct_80042764 *p;

    p = obj->unk64;
    if (p != NULL) {
        obj->unk64 = p->unk0;
    }
    return p;
}

void func_80042788(UnkStruct_80043430 *obj, UnkStruct_80042764 *p) {
    p->unk0 = obj->unk68;
    obj->unk68 = p;
    obj->unkA4++;
}

void func_800427A8(UnkStruct_80043430 *obj, UnkStruct_80042764 *prev, UnkStruct_80042764 *p) {
    if (prev != NULL) {
        prev->unk0 = p->unk0;
    } else {
        obj->unk68 = p->unk0;
    }
    p->unk0 = obj->unk64;
    obj->unk64 = p;
    obj->unkA4--;
}

void func_800427E8(UnkStruct_80043430 *obj) {
    D_8009FAB0 -= obj->unkA4;
    if (obj->unkA8 != NULL) {
        func_800181D4(obj->unkA8);
    }
    func_800181D4(obj->unk6C);
    func_800181D4(obj);
}

void func_80042844(UnkStruct_80043430 *obj) {
    func_800181D4(obj);
}

void func_80042864(UnkStruct_80042764 *p, s32 n) {
    if (p->unk15 == 0) {
        return;
    }
    if (p->unk17 != 0) {
        if (p->unk17 >= n) {
            p->unk17 -= n;
            return;
        }
        n -= p->unk17;
        p->unk17 = 0;
    }
    if (p->unk16 != 0) {
        if (p->unk16 >= n) {
            p->unk16 -= n;
            return;
        }
        n -= p->unk16;
        p->unk16 = 0;
    }
    if (p->unk15 != 0) {
        if (p->unk15 < n) {
            p->unk15 = 0;
        } else {
            p->unk15 -= n;
        }
    }
}

/* Moves a particle's unk15 to unk17 by d0 to d2, towards the object's
   unk8F to unk94 (back and forth with unk8C & 2). */
void func_800428FC(UnkStruct_80043430 *obj, UnkStruct_80042764 *p, s32 d0, s32 d1, s32 d2) {
    if (d0 > 0) {
        d0 += p->unk15;
        if (d0 >= obj->unk92) {
            p->unk15 = obj->unk92;
            if (obj->unk8C & 2) {
                p->unk14 ^= 0x8;
            } else {
                p->unk14 |= 1;
            }
        } else {
            p->unk15 = d0;
        }
    } else if (d0 < 0) {
        d0 += p->unk15;
        if (obj->unk8F >= d0) {
            p->unk15 = obj->unk8F;
            if (obj->unk8C & 2) {
                p->unk14 ^= 0x8;
            } else {
                p->unk14 |= 1;
            }
        } else {
            p->unk15 = d0;
        }
    }
    if (d1 > 0) {
        d1 += p->unk16;
        if (d1 >= obj->unk93) {
            p->unk16 = obj->unk93;
            if (obj->unk8C & 2) {
                p->unk14 ^= 0x10;
            } else {
                p->unk14 |= 2;
            }
        } else {
            p->unk16 = d1;
        }
    } else if (d1 < 0) {
        d1 += p->unk16;
        if (obj->unk90 >= d1) {
            p->unk16 = obj->unk90;
            if (obj->unk8C & 2) {
                p->unk14 ^= 0x10;
            } else {
                p->unk14 |= 2;
            }
        } else {
            p->unk16 = d1;
        }
    }
    if (d2 > 0) {
        d2 += p->unk17;
        if (d2 >= obj->unk94) {
            p->unk17 = obj->unk94;
            if (obj->unk8C & 2) {
                p->unk14 ^= 0x20;
            } else {
                p->unk14 |= 4;
            }
        } else {
            p->unk17 = d2;
        }
    } else if (d2 < 0) {
        d2 += p->unk17;
        if (obj->unk91 >= d2) {
            p->unk17 = obj->unk91;
            if (obj->unk8C & 2) {
                p->unk14 ^= 0x20;
            } else {
                p->unk14 |= 4;
            }
        } else {
            p->unk17 = d2;
        }
    }
}

/* us calls func_80019668 here, eu and de func_800196C4 (all twelve calls;
   the rest of the function is the same in the three). */
#if VERSION_US
#define FUNC_80042AF4_CALLEE func_80019668
#else
#define FUNC_80042AF4_CALLEE func_800196C4
#endif

/* Makes unk88 particles: copies of src's (with arg2, as well as new ones
   kept in src), or new ones. */
void func_80042AF4(UnkStruct_80043430 *obj, UnkStruct_80042764 *src, s32 arg2) {
    UnkStruct_800188D0 m;
    UnkStruct_80044610 dir;
    u8 keep;
    s32 lo;
    s32 hi;
    s16 span;
    s32 life;
    UnkStruct_8009AA38 *mat;
    UnkStruct_80042764 *p;
    UnkStruct_80042764 *q;
    s32 i;
    s32 angle;
    s32 r;
    u16 dist;
    s16 speed;
    s32 sh0;
    s32 sh1;
    s32 amin;
    s32 amax;

    keep = arg2;
    if (src == NULL) {
        keep = 0;
    }
    mat = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 1,
                        obj->unk0.unk1C, &obj->unk0.unk34);
    hi = obj->unk86;
    lo = obj->unk84;
    life = (obj->unk0.unk20->unk20 * 0x12C) >> 16;
    if (obj->unk80 == -1) {
        obj->unk80 = obj->unk82;
    }
    i = 0;
    amin = 0;
    amax = 0x1000;
    span = obj->unk82 - obj->unk80;
    for (; i < obj->unk88; i++) {
        if (src != NULL) {
            p = &src[i];
            if (!keep) {
                p = func_80042764(obj);
                if (p == NULL) {
                    return;
                }
                *p = src[i];
                goto made;
            }
        } else {
            p = func_80042764(obj);
            if (p == NULL) {
                return;
            }
        }
        angle = amin + ((u32) ((FUNC_80042AF4_CALLEE() & 0xFFFF) * (amax - amin)) >> 16);
        r = lo + ((u32) ((FUNC_80042AF4_CALLEE() & 0xFFFF) * (hi - lo)) >> 16);
        if (span != 0) {
            dist = obj->unk80 + ((u32) ((FUNC_80042AF4_CALLEE() & 0xFFF) * span) >> 12);
        } else {
            dist = obj->unk82;
        }
        func_800188D0(angle, r, 0, &m);
        dir = m.unk0[1];
        if (obj->unkA0 == 0) {
            p->unk4.vx = 0;
            p->unk4.vy = 0;
            p->unk4.vz = 0;
        } else if (obj->unkA0 < 0) {
            speed = (-obj->unkA0 * (FUNC_80042AF4_CALLEE() & 0xFFF)) >> 12;
            p->unk4.vx = ((dir.unk0 >> 4) * speed) >> 12;
            p->unk4.vy = ((dir.unk4 >> 4) * speed) >> 12;
            p->unk4.vz = ((dir.unk8 >> 4) * speed) >> 12;
        } else {
            p->unk4.vx = ((dir.unk0 >> 4) * obj->unkA0) >> 12;
            p->unk4.vy = ((dir.unk4 >> 4) * obj->unkA0) >> 12;
            p->unk4.vz = ((dir.unk8 >> 4) * obj->unkA0) >> 12;
        }
        p->unkC.vx = ((dir.unk0 >> 4) * (s16) dist) >> 12;
        p->unkC.vy = ((dir.unk4 >> 4) * (s16) dist) >> 12;
        p->unkC.vz = ((dir.unk8 >> 4) * (s16) dist) >> 12;
        if (obj->unk7E < 0) {
            p->unk4.pad = (u32) (-obj->unk7E * (FUNC_80042AF4_CALLEE() & 0xFFF)) >> 12;
        } else {
            p->unk4.pad = obj->unk7E;
        }
        p->unkC.pad = 0x1000000U / p->unk4.pad;
        p->unkC.pad = (p->unkC.pad * obj->unk7C) >> 12;
    made:
        if (src != NULL && keep) {
            q = func_80042764(obj);
            if (q == NULL) {
                return;
            }
            *q = *p;
            p = q;
        }
        sh0 = 0x20 - obj->unkA2;
        sh1 = 0x20 - obj->unkA3;
        if (D_8009FAB0 >= 0x2BC) {
            return;
        }
        D_8009FAB0++;
        if (obj->unk96 < 0) {
            p->unk15 = obj->unk92;
        } else {
            p->unk15 = obj->unk8F;
        }
        if (obj->unk98 < 0) {
            p->unk16 = obj->unk93;
        } else {
            p->unk16 = obj->unk90;
        }
        if (obj->unk9A < 0) {
            p->unk17 = obj->unk94;
        } else {
            p->unk17 = obj->unk91;
        }
        if (sh0 < 0x20) {
            p->unkC.vx += FUNC_80042AF4_CALLEE() >> sh0;
            p->unkC.vy += FUNC_80042AF4_CALLEE() >> sh0;
            p->unkC.vz += FUNC_80042AF4_CALLEE() >> sh0;
        }
        if (sh1 < 0x20) {
            p->unk4.vx += FUNC_80042AF4_CALLEE() >> sh1;
            p->unk4.vy += FUNC_80042AF4_CALLEE() >> sh1;
            p->unk4.vz += FUNC_80042AF4_CALLEE() >> sh1;
        }
        if (obj->unk0.unk1A & 0x100) {
            func_8001B148(&obj->unk0.unk34, &p->unkC, &p->unkC, 1);
            func_8001B148(&obj->unk0.unk34, &p->unk4, &p->unk4, 1);
            p->unk4.vx += obj->unk0.unk34.unk24.unk0 >> 4;
            p->unk4.vy += obj->unk0.unk34.unk24.unk4 >> 4;
            p->unk4.vz += obj->unk0.unk34.unk24.unk8 >> 4;
        } else {
            func_8001B148(mat, &p->unkC, &p->unkC, 1);
            func_8001B148(mat, &p->unk4, &p->unk4, 1);
            p->unk4.vx += (mat->unk24.unk0 - obj->unk0.unk28.unk0) >> 4;
            p->unk4.vy += (mat->unk24.unk4 - obj->unk0.unk28.unk4) >> 4;
            p->unk4.vz += (mat->unk24.unk8 - obj->unk0.unk28.unk8) >> 4;
        }
        p->unk14 = 0;
        p->unk18 = life & 0x1FFF;
        if (obj->unk8E < 0) {
            p->unk18 |= ((FUNC_80042AF4_CALLEE() % (u32) -obj->unk8E) + 1) << 13;
        } else {
            p->unk18 = (life & 0x1FFF) | (obj->unk8E << 13);
        }
        func_80042788(obj, p);
    }
}

#undef FUNC_80042AF4_CALLEE

void func_80043250(UnkStruct_80043430 *obj) {
    u8 t;

    if (obj->unk8C & 1) {
        if (obj->unkA6 < 0x10) {
            goto none;
        }
        obj->unk9A = obj->unk98 = obj->unk96 = ((obj->unk8F + obj->unk90 + obj->unk91) << 12) / obj->unkA6;
    } else {
        if (obj->unkA6 < 0x10) {
        none:
            obj->unk96 = 0;
            obj->unk98 = 0;
            obj->unk9A = 0;
        } else {
            obj->unk96 = ((obj->unk92 - obj->unk8F) << 12) / obj->unkA6;
            obj->unk98 = ((obj->unk93 - obj->unk90) << 12) / obj->unkA6;
            obj->unk9A = ((obj->unk94 - obj->unk91) << 12) / obj->unkA6;
        }
    }
    if (obj->unk96 < 0) {
        t = obj->unk92;
        obj->unk92 = obj->unk8F;
        obj->unk8F = t;
    }
    if (obj->unk98 < 0) {
        t = obj->unk93;
        obj->unk93 = obj->unk90;
        obj->unk90 = t;
    }
    if (obj->unk9A < 0) {
        t = obj->unk94;
        obj->unk94 = obj->unk91;
        obj->unk91 = t;
    }
}

u8 func_80043430(UnkStruct_80043430 *obj, UnkStruct_8003C2A4 *arg1) {
    UnkStruct_800188D0 m;
    UnkStruct_80044770 *record;
    s32 i;
    s8 n;
    s32 max;

    record = (UnkStruct_80044770 *) arg1;
    func_8003C14C(&obj->unk0, &record->unk0);
    max = 0x2BC; /* the most particles there can be (D_8009FAB0) */
    if (record->unk36 == -1) {
        record->unk36 = record->unk34;
    }
    if (record->unk36 > max) {
        record->unk36 = max;
    }
    if (record->unk36 <= 0) {
        return 0;
    }
    if (record->unk36 < record->unk34) {
        record->unk34 = record->unk36;
    }
    if (func_80017B88() == 1 && record->unk34 >= 0xB) {
        record->unk34 >>= 1;
        record->unk36 >>= 1;
    }
    obj->unk8A = record->unk36;
    obj->unk88 = record->unk34;
    obj->unk6C = NULL;
    obj->unk68 = NULL;
    obj->unk7C = record->unk44;
    obj->unk72 = record->unk3C;
    obj->unk8F = record->unk51;
    obj->unk90 = record->unk52;
    obj->unk91 = record->unk53;
    obj->unk92 = record->unk54;
    obj->unk93 = record->unk55;
    obj->unk94 = record->unk56;
    obj->unk80 = record->unk38;
    obj->unk82 = record->unk3A;
    obj->unk7E = record->unk46;
    obj->unk9C = record->unk48;
    obj->unk9E = record->unk4A;
    obj->unk84 = record->unk4C;
    obj->unk86 = record->unk4E;
    obj->unkA2 = record->unk5E & 0xF;
    obj->unkA3 = record->unk5F & 0xF;
    obj->unkA6 = record->unk58;
    if (obj->unkA6 < 0) {
        obj->unkA6 = -obj->unkA6;
    }
    n = (s8) record->unk50 >> 1;
    obj->unk8E = n;
    if (n >= 8) {
        obj->unk8E = 7;
    } else if (n < -7) {
        obj->unk8E = -7;
    } else if (n == 0) {
        obj->unk8E = 1;
    }
    obj->unk8C = record->unk5A;
    obj->unk8D = record->unk5B;
    obj->unkA0 = record->unk5C;
    func_800188D0(record->unk3E, -record->unk40, 0, &m);
    obj->unk76 = ((m.unk0[2].unk0 >> 4) * record->unk42) >> 12;
    obj->unk78 = ((m.unk0[2].unk4 >> 4) * record->unk42) >> 12;
    obj->unk7A = ((m.unk0[2].unk8 >> 4) * record->unk42) >> 12;
    obj->unk6C = func_80017EBC(obj->unk8A * sizeof(UnkStruct_80042764), 1);
    if (obj->unk6C == NULL) {
        return 0;
    }
    for (i = 0; i < obj->unk8A - 1; i++) {
        obj->unk6C[i].unk0 = &obj->unk6C[i + 1];
    }
    obj->unk6C[i].unk0 = NULL;
    obj->unk68 = NULL;
    obj->unkA4 = 0;
    obj->unk74 = 0;
    obj->unk70 = 0;
    obj->unk64 = obj->unk6C;
    obj->unk72 = (-obj->unk72 << 12) / 100;
    func_80043250(obj);
    if (obj->unk88 < obj->unk8A) {
        obj->unkA8 = func_80017EBC(obj->unk88 * sizeof(UnkStruct_80042764), 1);
    } else {
        obj->unkA8 = NULL;
    }
    return 1;
}

#ifdef NON_MATCHING
/* 201 differing words (us 201, eu 201, de 201): registers, the frame count and dc1 to dc2 not spilled as the original */
/* Moves this kind's particles (without unk8D & 1): they slow towards
   unk76 to unk7A, fall by unk72, change colour, and go when their time is
   up or they are below the ground. */
s32 func_800437E8(UnkStruct_80043430 *obj, s32 dt) {
    UnkStruct_80044610 pos;
    UnkStruct_8009AA38 *mat;
    UnkStruct_80042764 *p;
    UnkStruct_80042764 *prev;
    UnkStruct_80042764 *next;
    s32 step;
    s32 dc0;
    s32 dc1;
    s32 dc2;
    s32 frame;
    s32 grav;
    s32 i;
    s16 drag;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 life;
    s32 d0;
    s32 d1;
    s32 d2;

    mat = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 0,
                        obj->unk0.unk1C, &obj->unk0.unk34);
    p = obj->unk68;
    if (p == NULL && obj->unk0.unk7 == -1) {
        obj->unk0.unkF |= 1;
        return 0;
    }
    prev = NULL;
    step = (dt << 12) / 300;
    dc0 = ((obj->unk96 * dt) << 2) / 300;
    if (!(obj->unk8C & 1)) {
        dc1 = ((obj->unk98 * dt) << 2) / 300;
        dc2 = ((obj->unk9A * dt) << 2) / 300;
    }
    frame = D_8009FA50;
    i = 0;
    grav = obj->unk72;
    while (p != NULL) {
        drag = p->unkC.pad;
        vx = p->unkC.vx + (((((obj->unk76 - p->unkC.vx) * drag * 16) >> 16) * step) >> 12);
        vy = p->unkC.vy + ((((((obj->unk78 - p->unkC.vy) * drag * 16) >> 16) + grav) * step) >> 12);
        vz = p->unkC.vz + (((((obj->unk7A - p->unkC.vz) * drag * 16) >> 16) * step) >> 12);
        p->unkC.vx = vx;
        p->unkC.vy = vy;
        p->unkC.vz = vz;
        p->unk4.vx += (vx * step) >> 12;
        p->unk4.vy += (vy * step) >> 12;
        p->unk4.vz += (vz * step) >> 12;
        next = p->unk0;
        if (!((frame ^ i) & 3)) {
            if (obj->unk8C & 1) {
                func_80042864(p, (p->unk14 & 1) ? 0 : dc0);
            } else {
                if (obj->unk8C & 2) {
                    d0 = (p->unk14 & 8) ? -dc0 : dc0;
                    d1 = (p->unk14 & 0x10) ? -dc1 : dc1;
                    d2 = (p->unk14 & 0x20) ? -dc2 : dc2;
                } else {
                    d0 = (p->unk14 & 1) ? 0 : dc0;
                    d1 = (p->unk14 & 2) ? 0 : dc1;
                    d2 = (p->unk14 & 4) ? 0 : dc2;
                }
                func_800428FC(obj, p, d0, d1, d2);
            }
        }
        if (!((frame ^ i) & 7) && !(obj->unk0.unk1A & 2) && p->unkC.vy < 0) {
            pos.unk0 = (p->unk4.vx << 4) + mat->unk24.unk0;
            pos.unk4 = (p->unk4.vy << 4) + mat->unk24.unk4;
            pos.unk8 = (p->unk4.vz << 4) + mat->unk24.unk8;
            if (pos.unk4 < func_80066F78(&pos, 0, 0, 0)) {
                goto remove;
            }
        }
        life = p->unk18 & 0x1FFF;
        if (life != 0) {
            life -= dt;
            if (life <= 0) {
            remove:
                func_800427A8(obj, prev, p);
                D_8009FAB0--;
                p = next;
                i++;
                continue;
            }
        }
        prev = p;
        prev->unk18 = life | (p->unk18 & 0xE000);
        p = next;
        i++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_800437E8);
#endif

#ifdef NON_MATCHING
/* 271 differing words (us 271, eu 271, de 271): registers, as func_800437E8 */
/* Moves this kind's particles (with unk8D & 1): as func_800437E8, but
   unk72 pulls them towards the object, not down. */
s32 func_80043CA8(UnkStruct_80043430 *obj, s32 dt) {
    UnkStruct_80044610 pos;
    UnkStruct_8009AA38 *mat;
    UnkStruct_80042764 *p;
    UnkStruct_80042764 *prev;
    UnkStruct_80042764 *next;
    s32 step;
    s32 dc0;
    s32 dc1;
    s32 dc2;
    s32 frame;
    s32 grav;
    s32 i;
    s16 drag;
    s32 dz;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 life;
    s32 d0;
    s32 d1;
    s32 d2;

    mat = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 0,
                        obj->unk0.unk1C, &obj->unk0.unk34);
    p = obj->unk68;
    if (p == NULL && obj->unk0.unk7 == -1) {
        obj->unk0.unkF |= 1;
        return 0;
    }
    prev = NULL;
    step = (dt << 12) / 300;
    dc0 = ((obj->unk96 * dt) << 2) / 300;
    if (!(obj->unk8C & 1)) {
        dc1 = ((obj->unk98 * dt) << 2) / 300;
        dc2 = ((obj->unk9A * dt) << 2) / 300;
    }
    frame = D_8009FA50;
    i = 0;
    grav = obj->unk72;
    while (p != NULL) {
        drag = p->unkC.pad;
        next = p->unk0;
        dz = ((((obj->unk7A - p->unkC.vz) * drag * 16) >> 16) + (s16) ((p->unk4.vz * grav) >> 12)) * step;
        vx = p->unkC.vx +
             (((((obj->unk76 - p->unkC.vx) * drag * 16) >> 16) + (s16) ((p->unk4.vx * grav) >> 12)) * step >> 12);
        vy = p->unkC.vy +
             (((((obj->unk78 - p->unkC.vy) * drag * 16) >> 16) + (s16) ((p->unk4.vy * grav) >> 12)) * step >> 12);
        vz = p->unkC.vz + (dz >> 12);
        p->unkC.vx = vx;
        p->unkC.vy = vy;
        p->unkC.vz = vz;
        p->unk4.vx += (vx * step) >> 12;
        p->unk4.vy += (vy * step) >> 12;
        p->unk4.vz += (vz * step) >> 12;
        if (!((frame ^ i) & 3)) {
            if (obj->unk8C & 1) {
                func_80042864(p, (p->unk14 & 1) ? 0 : dc0);
            } else {
                if (obj->unk8C & 2) {
                    d0 = (p->unk14 & 8) ? -dc0 : dc0;
                    d1 = (p->unk14 & 0x10) ? -dc1 : dc1;
                    d2 = (p->unk14 & 0x20) ? -dc2 : dc2;
                } else {
                    d0 = (p->unk14 & 1) ? 0 : dc0;
                    d1 = (p->unk14 & 2) ? 0 : dc1;
                    d2 = (p->unk14 & 4) ? 0 : dc2;
                }
                func_800428FC(obj, p, d0, d1, d2);
            }
        }
        if (!((frame ^ i) & 7) && !(obj->unk0.unk1A & 2) && p->unkC.vy < 0) {
            pos.unk0 = (p->unk4.vx << 4) + mat->unk24.unk0;
            pos.unk4 = (p->unk4.vy << 4) + mat->unk24.unk4;
            pos.unk8 = (p->unk4.vz << 4) + mat->unk24.unk8;
            if (pos.unk4 < func_80066F78(&pos, 0, 0, 0)) {
                goto remove;
            }
        }
        life = p->unk18 & 0x1FFF;
        if (life != 0) {
            life -= dt;
            if (life <= 0) {
            remove:
                func_800427A8(obj, prev, p);
                D_8009FAB0--;
                p = next;
                i++;
                continue;
            }
        }
        prev = p;
        prev->unk18 = life | (p->unk18 & 0xE000);
        p = next;
        i++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/30BD0", func_80043CA8);
#endif

/* Moves this kind's objects (the list of its kind, 2B10C's D_800A1070). */
void func_800441DC(UnkStruct_8003C14C *list, s32 dt) {
    for (; list != NULL; list = list->unk0) {
        if (!(list->unkF & 8)) {
            if (((UnkStruct_80043430 *) list)->unk8D & 1) {
                func_80043CA8((UnkStruct_80043430 *) list, dt);
            } else {
                func_800437E8((UnkStruct_80043430 *) list, dt);
            }
        }
    }
}
