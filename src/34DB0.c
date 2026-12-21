#include "common.h"
#include "game/object.h"
#include "34DB0.h"
#include "1ADB4.h"
#include "2B10C.h"
#include "30BD0.h"
#include "34A60.h"
#include "4214.h"
#include "A16C.h"

void func_800445B0(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos) {
    for (; list != NULL; list = list->unk0) {
        if (!(list->unkF & 8)) {
            func_80044260(list, pos);
        }
    }
}

/* This kind's handler (func_800447F0). */
intptr_t func_80044610(s32 msg, UnkStruct_8003C14C *arg1, uintptr_t arg2, s32 arg3) {
    if (func_8003C7B8(msg, arg1, arg2, arg3) != 0) {
        return 0;
    }
    switch ((u32) msg) {
        case 0:
            if (arg1->unk1C != NULL && arg1->unk1C->unk34 != NULL) {
                arg1->unk28 = arg1->unk1C->unk34->unk4.unk24;
            } else {
                arg1->unk28 = arg1->unk1C->unk4.unk0.unk24;
            }
            func_80042AF4((UnkStruct_80043430 *) arg1, ((UnkStruct_80043430 *) arg1)->unkA8, 1);
            arg1->unkC = 0;
            arg1->unk16 = 0;
            return 1;
        case 1:
            func_8003DB70(arg1->unk20, 0, arg1->unk1C, 0, &arg1->unk34, &arg1->unk12, &arg1->unkE);
            func_80042AF4((UnkStruct_80043430 *) arg1, ((UnkStruct_80043430 *) arg1)->unkA8, 0);
            return 1;
        case 10:
            func_800427E8((UnkStruct_80043430 *) arg1);
            return 0;
        default:
            return func_8003C980(msg, arg1, arg2, arg3);
        case 7:
            return 0;
    }
}

void func_80044770(UnkStruct_80044770 *record) {
    UnkStruct_80044770 *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = func_80017EBC(sizeof(UnkStruct_80044770), 2);
    *copy = *record;
    func_8003C404(&copy->unk0);
}

UnkStruct_80043430 *func_800447F0(UnkStruct_8003C2A4 *record) {
    UnkStruct_80043430 *obj;

    obj = func_80017EBC(sizeof(UnkStruct_80043430), 1);
    if (obj == NULL) {
        return NULL;
    }
    if (func_80043430(obj, record) == 0) {
        func_800181D4(obj);
        return NULL;
    }
    obj->unk0.unk24 = func_80044610;
    obj->unk0.unk8 = obj->unk8A;
    if (obj->unk8D & 0x30) {
        obj->unk0.unk8 <<= 1;
    }
    obj->unk0.unkA = 0;
    return obj;
}

void func_8004488C(UnkStruct_80019C38 *arg0) {
    /* the chunk's data starts 4 bytes into the record */
    func_80044770((UnkStruct_80044770 *) (func_80019C38(arg0->unk0, arg0->unk20, 0x74414354, arg0->unk1C) - 4));
    func_800181D4(arg0);
}

UnkStruct_80044B34 *func_800448D8(UnkStruct_800448D8 *track, s32 index, s32 dir, u8 flags) {
    UnkStruct_80044B34 *entry;

    if (track->unk0 == NULL) {
        return NULL;
    }
    track->unk11 = index;
    track->unk4 = &track->unk0[index];
    entry = track->unk4;
    if (dir != 2) {
        track->unk8 = 0;
    }
    if (dir > 0) {
        track->unk10 = 1;
        track->unkE = entry->unk6;
    } else {
        track->unk10 = -1;
        track->unkE = entry->unk4;
    }
    if (entry->unk4 > entry->unk6) {
        track->unk10 = -track->unk10;
    }
    track->unkC = entry->unk4;
    track->unk13 |= flags;
    return entry;
}

void func_80044988(UnkStruct_80044988 *table, UnkStruct_800448D8 *track, u8 forward, s32 index) {
    if (table == NULL) {
        track->unk0 = NULL;
        return;
    }
    track->unk0 = table->unk4;
    track->unk12 = table->unk0;
    func_800448D8(track, index, forward ? 1 : -1, 0);
    track->unk8 = 0;
    track->unk13 = 0;
}

void func_800449F8(UnkStruct_8002AD58 *arg0, UnkStruct_800448D8 *track) {
    s32 i;
    s32 op;
    s32 arg;

    for (i = 0; i < 4;) {
        op = arg0->unkC[i].unk0;
        if (op == 0) {
            break;
        }
        arg = arg0->unkC[i].unk1;
        switch (op) {
            case 0x32:
                func_800448D8(track, arg, 1, 0);
                break;
            case 0x33:
                track->unk13 &= ~2;
                if (arg >= 0) {
                    track->unkC = arg;
                }
                break;
            case 0x34:
                track->unk13 |= 2;
                if (arg >= 0) {
                    track->unkC = arg;
                }
                break;
            default:
                i++;
                continue;
        }
        func_8002A5B4(arg0, i);
    }
}

void func_80044AE8(u32 arg0, u32 arg1, s32 *arg2, u32 *arg3) {
    if (arg1 == (arg0 & 0x3FF) && *arg2 < 0x1A) {
        arg0 &= 0xFC00;
        arg0 >>= 10;
        arg0 <<= *arg2;
        *arg3 |= arg0;
        *arg2 += 6;
    }
}

s32 func_80044B34(UnkStruct_8002AD58 *arg0, UnkStruct_800448D8 *track, s32 arg2, s32 arg3) {
    UnkStruct_80044B34 *entry;
    s32 sp10;
    u32 sp14;
    s32 next;
    s16 end;
    s32 t;
    s32 u;

    if (track->unk0 == NULL) {
        return 0;
    }
    if (arg0 != NULL) {
        func_800449F8(arg0, track);
    }
    if (track->unk13 & 2) {
        return 0;
    }
    entry = track->unk4;
    sp14 = 0;
    sp10 = 1;
again:
    if (track->unk13 & 1) {
        track->unk13 &= ~1;
        if (entry->unkA != 0) {
            func_80044AE8(entry->unkA, track->unkC, &sp10, &sp14);
        }
    }
    if (entry->unk1 == 0) {
        if (entry->unkA != 0) {
            func_80044AE8(entry->unkA, track->unkC, &sp10, &sp14);
        }
        return sp14;
    }
    if (entry->unk1 == 3) {
        t = entry->unk6 - entry->unk4;
        t *= arg2;
        t >>= 16;
        track->unkC = entry->unk4 + t;
        return sp14;
    }
    if (entry->unk3 & 0x40) {
        arg3 = func_80019668() & 0x3F;
        if (arg3 >= 0x2B) {
            arg3 = 2;
        } else {
            arg3 = arg3 >= 0x16;
        }
    }
    if (track->unk10 == 0) {
        return sp14;
    }
    if (entry->unk3 & 0x20) {
        u = 0x80 - (func_80019668() & 0xFF);
        u *= arg2;
        u >>= 9;
        arg2 += u;
    }
    track->unk8 += arg2;
    /* fake: a dead store, but the original clears arg2's register here
       (in the delay slot of the loop's first test) */
    arg2 = 0;
    for (;;) {
        if (track->unk8 <= entry->unkC) {
            break;
        }
        track->unk8 -= entry->unkC;
        track->unkC += track->unk10;
        if (entry->unkA != 0) {
            func_80044AE8(entry->unkA, track->unkC, &sp10, &sp14);
        }
        switch (entry->unk2) {
            case 0:
                if (track->unkC == track->unkE + track->unk10) {
                    sp14 |= 1;
                    if (arg3 != 0) {
                        if (arg3 == 1) {
                            next = entry->unk8;
                        } else {
                            next = entry->unk9;
                        }
                    } else {
                        next = entry->unk0;
                    }
                    if (track->unk11 != next) {
                        entry = func_800448D8(track, next, 2, 1);
                        goto again;
                    }
                    track->unkC = entry->unk4 + entry->unk6 - track->unkE;
                    if (entry->unkA != 0) {
                        func_80044AE8(entry->unkA, track->unkC, &sp10, &sp14);
                    }
                }
                break;
            case 1:
                if (track->unkC == track->unkE) {
                    track->unk10 = -track->unk10;
                    track->unkE = entry->unk4 + entry->unk6 - track->unkE;
                }
                break;
            case 2:
                end = track->unkE;
                if (track->unkC == end + track->unk10) {
                    track->unkC = end;
                    if (entry->unkA != 0) {
                        func_80044AE8(entry->unkA, end, &sp10, &sp14);
                    }
                    sp14 |= 1;
                }
                break;
        }
    }
    return sp14;
}
