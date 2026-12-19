#include "common.h"
#include "game/object.h"
#include "30BD0.h"
#include "2B10C.h"
#include "34DB0.h"
#include "39C00.h"
#include "4214.h"
#include "550BC.h"
#include "48F14.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"

/* 30BD0's .sdata, still in the asm (14FA8's piece): declared as commons
   so that they are reached through $gp, as the original does. */
s32 D_8009F318; /* how many UnkStruct_80040E60 there are */
/* (4214's .sbss piece) */
s32 D_8009FAB0; /* how many particles there are (UnkStruct_80042764) */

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
            func_8001006C((UnkStruct_8009AA38 *) &obj->unk0.unk34.unk24, (UnkStruct_8009AA38 *) &pos, 1);
            pos.unk0 = obj->unk0.unk34.unk24.unk0 + model->unk4.unk24.unk0;
            pos.unk4 = obj->unk0.unk34.unk24.unk4 + model->unk4.unk24.unk4;
            pos.unk8 = obj->unk0.unk34.unk24.unk8 + model->unk4.unk24.unk8;
        } else {
            if (!(obj->unk0.unk1A & 0x100) || obj->unk0.unk1C == NULL) {
                goto plain;
            }
            func_80010820(&obj->unk0.unk1C->unk4.unk0.unk0);
            func_8001006C((UnkStruct_8009AA38 *) &obj->unk0.unk34.unk24, (UnkStruct_8009AA38 *) &pos, 1);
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
    obj->unk70.vx = ((m.unk0[2][0] >> 4) * record->unk3C.unk1.unk0) >> 12;
    obj->unk70.vy = ((m.unk0[2][1] >> 4) * record->unk3C.unk1.unk0) >> 12;
    obj->unk70.vz = ((m.unk0[2][2] >> 4) * record->unk3C.unk1.unk0) >> 12;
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

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800410BC);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800413EC);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041428);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041488);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041728);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041880);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041B6C);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041C6C);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041DC4);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80041E0C);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042004);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042128);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_8004228C);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042330);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800423F0);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042470);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042504);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800425BC);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800426A8);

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
        dir = *(UnkStruct_80044610 *) m.unk0[1];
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
    obj->unk76 = ((m.unk0[2][0] >> 4) * record->unk42) >> 12;
    obj->unk78 = ((m.unk0[2][1] >> 4) * record->unk42) >> 12;
    obj->unk7A = ((m.unk0[2][2] >> 4) * record->unk42) >> 12;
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
