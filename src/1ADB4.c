#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "1ADB4.h"
#include "119FC.h"
#include "14FA8.h"
#include "228E4.h"
#include "2B10C.h"
#include "2FD70.h"
#include "30BD0.h"
#include "34DB0.h"
#include "3D084.h"
#include "3F8F0.h"
#include "4214.h"
#include "48F14.h"
#include "5A31C.h"
#include "A874.h"
#include "text0.h"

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
    UnkStruct_80019C38 *entry;
    UnkStruct_80019C38 *chunk;
    UnkStruct_8002A5F4 *rec;

    for (i = 3; i >= 0; i--) {
        obj->unkC[i].unk0 = 0;
    }
    rec = def->unk8;
    entry = def->unkC;
    if (entry != NULL) {
        obj->unk94 = entry->unk24;
        obj->unk98 = entry->unk28;
        obj->unk9C = entry->unk2C;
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
            obj->unk74 = (s32) chunk->unk0;
        } else {
            obj->unk74 = 0;
        }
    } else {
        obj->unk74 = 0;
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
    func_8003FA34(obj);
}

/* The actor goes (message 4): 0 if it was going already.  arg2: what its
   unk20 makes; arg1: its text (3D084's func_8004D958). */
s32 func_8002A810(UnkStruct_8002AD58 *obj, u8 arg1, u8 arg2) {
    UnkStruct_8003D680 desc;
    UnkStruct_8003D680 *p;
    UnkStruct_8002AD58 *by;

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
        if (by != NULL && by->unk16 == 2) {
            desc.unk49 = 2;
            desc.unk4 = by->unk78;
            desc.unk40 = by->unk1A;
            p = &desc;
        }
        if (arg2) {
            func_8003B898(obj->unk20, obj, p, (obj->unk19 >> 3) & 0x1E, 2);
        }
    }
    if (obj->unk74 != 0) {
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
            return sizeof(UnkStruct_8002AD58);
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

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002AE54);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002AF94);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B0EC);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B1AC);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B1D0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B1DC);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B4B4);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B588);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B6C8);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002B784);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002BFB4);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002C174);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002C3B0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002C3F0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002C584);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002CB20);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002CC30);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002D1A0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002D664);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002DAA4);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002DB9C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002DC94);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002DEA8);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002DFC4);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002E2BC);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002E528);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002E630);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002ED7C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002EED8);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002F280);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002F30C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002F7C8);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002F8B8);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002FA20);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002FC90);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8002FF6C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030060);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8003015C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_800302E8);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030498);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_800306A0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030960);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030AD4);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030C60);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030D3C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80030DE0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031004);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031120);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031238);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_800313F0);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8003151C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031690);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_800317BC);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_8003190C);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031984);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031990);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_800319D4);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031B40);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031BEC);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031C74);

INCLUDE_ASM("asm/nonmatchings/1ADB4", func_80031DE8);
