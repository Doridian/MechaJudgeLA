#include "common.h"
#include "game/object.h"
#include "30BD0.h"
#include "2B10C.h"
#include "39C00.h"
#include "4214.h"
#include "48F14.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"

/* 30BD0's .sdata, still in the asm (14FA8's piece): declared as commons
   so that they are reached through $gp, as the original does. */
s32 D_8009F318; /* how many UnkStruct_80040E60 there are */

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

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042764);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042788);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800427A8);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800427E8);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042844);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042864);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800428FC);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80042AF4);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80043250);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80043430);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800437E8);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_80043CA8);

INCLUDE_ASM("asm/nonmatchings/30BD0", func_800441DC);
