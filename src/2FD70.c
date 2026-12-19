#include "common.h"
#include "game/object.h"
#include "2FD70.h"
#include "2B10C.h"
#include "2FD30.h"
#include "3B290.h"
#include "34DB0.h"
#include "4214.h"
#include "48F14.h"
#include "5CCC4.h"
#include "5F2F0.h"
#include "64904.h"
#include "550BC.h"
#include "A874.h"
#include "psyq/libgpu.h"

/* 2B10C's .sdata, still in the asm (14FA8's piece): commons, reached
   through $gp as the original does. */
UnkStruct_8003FD74 *D_8009F30C;
s32 D_8009F310;
UnkStruct_8003C14C *D_8009F314; /* a list of objects */
u8 D_8009F31C;
/* (4214's .sbss piece) */
UnkStruct_8003FA34 *D_8009F708;
UnkStruct_800194DC *D_8009F70C; /* a pool of 0x100 UnkStruct_8003FA34 */
s32 D_8009F9B8;
s32 D_8009FAA0;

#ifdef NON_MATCHING
/* 1 differing word (us 1, eu 1, de 1): 2B10C's func_8003B44C (a fake
   with a second parameter) is called with only the object: no C passes
   nothing in $a1 */
/* Each frame: steps every object (2B10C's func_8003F2AC), stops those that
   are done, then the rest of the frame. */
void func_8003F570(s32 dt) {
    s32 i;
    UnkStruct_8003C14C *obj;
    UnkStruct_8003C14C *prev;
    UnkStruct_8003C14C *next;

    func_8005E0AC(dt);
    func_8003D240();
    for (i = 0; i < 7; i++) {
        prev = NULL;
        for (obj = D_800A1070[i]; obj != NULL; obj = next) {
            next = obj->unk0;
            if (func_8003F2AC(obj, dt)) {
                if (prev != NULL) {
                    prev->unk0 = obj->unk0;
                } else {
                    D_800A1070[i] = obj->unk0;
                }
                obj->unk0 = NULL;
                obj->unk24(0xA, obj, 0, 0);
            } else {
                prev = obj;
            }
        }
    }
    func_8003F530(dt);
    func_8004C2B8((UnkStruct_8004C324 *) D_800A1070[4]);
    func_8003F428(D_800A1070[5], dt);
    if (D_8009F30C != NULL) {
        func_8003FF7C();
    }
    while (D_8009F314 != NULL) {
        obj = D_8009F314->unk0;
        func_8003B44C(D_8009F314, 0);
        D_8009F314 = obj;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003F570);
#endif

/* Passes where player `player` is (or D_8009F9A0) to each kind's lists. */
void func_8003F6E4(s32 player) {
    UnkStruct_80044610 pos;

    if (D_8009F9A0 != NULL) {
        pos = D_8009F9A0->unk28.unk4.unk24;
    } else {
        func_80069580(player, &pos);
    }
    func_80073700(&pos);
    func_8006F844(&pos);
    func_8005E160(&pos);
    func_8003CF6C(&pos);
    func_8004C5C8((UnkStruct_8004C324 *) D_800A1070[4], &pos);
    func_8006E988(D_800A1070[2], &pos);
    func_800445B0(D_800A1070[3], &pos);
    func_80070158(D_800A1070[1], &pos);
    func_80074104(D_800A1070[5], &pos);
}

void func_8003F79C(void) {
    s32 i;
    s32 j;

    for (i = 0xFF; i >= 0; i--) {
        D_800A0C70[i] = NULL;
    }
    for (j = 0; j < 2; j++) {
        for (i = 0xFF; i >= 0; i--) {
            D_800A7040[j][i] = NULL;
        }
    }
    D_8009F310 = 0;
    func_8006EDC4();
    func_8005E1BC();
    D_8009F70C = func_800194DC(0x100, 8, 1);
    D_8009F314 = NULL;
    for (i = 6; i >= 0; i--) {
        D_800A1070[i] = NULL;
    }
}

/* Stops every object and frees the records of `table` (2: both), and the
   rest. */
void func_8003F854(s32 table) {
    s32 i;
    s32 j;
    UnkStruct_8003C14C *obj;
    UnkStruct_8003C14C *next;
    UnkStruct_8003FD74 *p;
    UnkStruct_8003FD74 *pnext;

    for (i = 0; i < 7; i++) {
        for (obj = D_800A1070[i]; obj != NULL; obj = next) {
            next = obj->unk0;
            obj->unk24(0xA, obj, 0, 0);
        }
    }
    for (i = 6; i >= 0; i--) {
        D_800A1070[i] = NULL;
    }
    for (obj = D_8009F314; obj != NULL; obj = next) {
        next = obj->unk0;
        obj->unk24(0xA, obj, 0, 0);
    }
    D_8009F314 = NULL;
    for (j = 0; j < 2; j++) {
        if (table == 2 || table == j) {
            for (i = 0; i < 0x100; i++) {
                if (D_800A7040[j][i] != NULL) {
                    func_800181D4(D_800A7040[j][i]);
                }
                D_800A7040[j][i] = NULL;
            }
        }
    }
    for (i = 0; i < 0x100; i++) {
        if (D_800A0C70[i] != NULL) {
            func_800181D4(D_800A0C70[i]);
        }
        D_800A0C70[i] = NULL;
    }
    for (p = D_8009F30C; p != NULL; p = pnext) {
        pnext = p->unk0;
        if (p->unk18 != NULL) {
            func_800181D4(p->unk18);
        }
        func_800181D4(p);
    }
    D_8009F30C = NULL;
    func_8003D0AC();
    func_8006EDF0();
    func_8005E22C();
}

void func_8003FA34(UnkStruct_8003BA50 *arg0) {
    UnkStruct_8003FA34 *e;

    if (D_8009F70C == NULL || D_8009FA00 == 4 || D_8009FA00 == 0xD) {
        func_8003BC0C(arg0);
        return;
    }
    if (func_8003B838(arg0) != 0) {
        e = func_800195A4(D_8009F70C);
        if (e != NULL) {
            e->unk4 = arg0;
            if (D_8009F708 == NULL) {
                e->unk0 = NULL;
            } else {
                e->unk0 = D_8009F708;
            }
            D_8009F708 = e;
        }
    }
}

void func_8003FAD4(void) {
    u32 pixels[2];
    RECT rect;
    UnkStruct_8003FA34 *e;

    e = D_8009F708;
    func_8003C590(0);
    func_8003C590(1);
    for (; e != NULL; e = e->unk0) {
        func_8003BC0C(e->unk4);
    }
    func_80019584(D_8009F70C);
    pixels[0] = 0xC210C210;
    pixels[1] = 0xC210C210;
    D_8009F9B8 = 0x13E;
    D_8009FAA0 = 0x15E;
    rect.x = 0x380;
    rect.y = 0x100;
    D_8009F70C = NULL;
    D_8009F708 = NULL;
    rect.w = 2;
    rect.h = 2;
    LoadImage(&rect, pixels);
    DrawSync(0);
}

/* Stops the objects of record `index` attached to arg0 (or to nothing),
   and forgets what was to be made for them (D_8009F30C). */
void func_8003FB90(UnkStruct_8003BA50 *arg0, s32 index) {
    s32 i;
    UnkStruct_8003C14C *obj;
    UnkStruct_8003FD74 *p;
    UnkStruct_8003FD74 *prev;
    UnkStruct_8003FD74 *next;

    prev = NULL;
    for (i = 0; i < 7; i++) {
        for (obj = D_800A1070[i]; obj != NULL; obj = obj->unk0) {
            /* fake: a do-while(0) that the continues leave (only it
               keeps arg0 in $s3, as the original) */
            do {
                if (obj->unk20->unk14 == index) {
                    if (obj->unk1C != NULL && obj->unk1C->unk38 == 0) {
                        if (obj->unk1C->unk4.unk1.unk0 != arg0) {
                            continue;
                        }
                    } else if (arg0 != NULL) {
                        continue;
                    }
                    if (obj->unk10 & 4) {
                        func_8003CA80(obj);
                    } else {
                        obj->unkF |= 1;
                    }
                }
            } while (0);
        }
    }
    for (p = D_8009F30C; p != NULL; p = next) {
        next = p->unk0;
        if (p->unk10 == arg0 && p->unk4 == index) {
            if (prev != NULL) {
                prev->unk0 = next;
            } else {
                D_8009F30C = next;
            }
            p->unk0 = NULL;
            func_800181D4(p);
        } else {
            prev = p;
        }
    }
}

void func_8003FD10(s32 msg, UnkStruct_8003BA50 *arg1, s32 index) {
    switch (msg) {
        case 0x64:
            func_800402DC(arg1, index, NULL, 0, NULL);
            break;
        case 0x65:
            func_8003FB90(arg1, (u8) index);
            break;
    }
}

void func_8003FD6C(s32 key, s32 what, s32 arg) {
}

UnkStruct_8003FD74 *func_8003FD74(u8 index, s32 table, UnkStruct_8003BA50 *arg2, UnkStruct_8003D680 *arg3) {
    UnkStruct_8003FD74 *p;

    p = func_80017EBC(sizeof(UnkStruct_8003FD74), 1);
    if (p == NULL) {
        return NULL;
    }
    p->unk0 = NULL;
    p->unk1C = 0;
    p->unk4 = index;
    p->unk8 = table;
    p->unk10 = arg2;
    if (arg2 != NULL) {
        p->unk14 = arg2->unk8;
    }
    p->unk18 = arg3;
    p->unk0 = D_8009F30C;
    D_8009F30C = p;
    return p;
}

void func_8003FE0C(UnkStruct_8003FD74 *p) {
    UnkStruct_8003C980 *g;

    g = func_8003D680(p->unk10, p->unk4, p->unk8, p->unk18, NULL, 1);
    if (g != NULL) {
        g->unk44 = p;
        if (func_8003E984(g, NULL, p->unk4, p->unk18, p->unk8) != NULL) {
            p->unk1C |= 1;
        }
    }
}

/* Stops the objects made from p (2B10C's UnkStruct_8003C980.unk44). */
void func_8003FE90(UnkStruct_8003FD74 *p) {
    s32 i;
    UnkStruct_8003C14C *obj;
    UnkStruct_8003C14C *prev;
    UnkStruct_8003C14C *next;

    for (i = 0; i < 7; i++) {
        obj = D_800A1070[i];
        prev = NULL;
        while (obj != NULL) {
            next = obj->unk0;
            if (obj->unk1C->unk44 == p) {
                if (prev != NULL) {
                    prev->unk0 = next;
                } else {
                    D_800A1070[i] = next;
                }
                obj->unk0 = NULL;
                obj->unk24(0xA, obj, 0, 0);
            } else {
                prev = obj;
            }
            obj = next;
        }
    }
    p->unk1C &= ~1;
}

/* Makes what D_8009F30C has for the records near a player (within
   0x1FFFF of 2B10C's func_8001A100), stops it when none is near; forgets
   it when what it is attached to has gone. */
void func_8003FF7C(void) {
    UnkStruct_80044610 me0;
    UnkStruct_80044610 me1;
    UnkStruct_80044610 d;
    UnkStruct_8003FD74 *p;
    UnkStruct_8003FD74 *prev;
    UnkStruct_8003FD74 *next;
    UnkStruct_8003C2A4 *record;
    u8 near;

    func_80069580(0, &me0);
    prev = NULL;
    if (D_8009FA0C >= 2) {
        func_80069580(1, &me1);
    }
    for (p = D_8009F30C; p != NULL; p = next) {
        record = D_800A7040[p->unk8][p->unk4];
        next = p->unk0;
        if (record == NULL) {
            continue;
        }
        if (p->unk10 != NULL) {
            if (p->unk10->unk8 != p->unk14) {
                if (prev != NULL) {
                    prev->unk0 = next;
                } else {
                    D_8009F30C = next;
                }
                p->unk0 = NULL;
                func_800181D4(p);
                continue;
            }
            d.unk0 = p->unk10->unk28.unk4.unk24.unk0 - me0.unk0;
            d.unk4 = p->unk10->unk28.unk4.unk24.unk4 - me0.unk4;
            d.unk8 = p->unk10->unk28.unk4.unk24.unk8 - me0.unk8;
        } else if (p->unk18 != NULL && (p->unk18->unk49 & 4)) {
            d.unk0 = p->unk18->unk10.unk0 - me0.unk0;
            d.unk4 = p->unk18->unk10.unk4 - me0.unk4;
            d.unk8 = p->unk18->unk10.unk8 - me0.unk8;
        } else {
            d.unk0 = record->unk8.unk0 - me0.unk0;
            d.unk4 = record->unk8.unk4 - me0.unk4;
            d.unk8 = record->unk8.unk8 - me0.unk8;
        }
        near = func_8001A100(&d) <= 0x1FFFF;
        if (D_8009FA0C >= 2) {
            if (p->unk10 != NULL) {
                d.unk0 = p->unk10->unk28.unk4.unk24.unk0 - me1.unk0;
                d.unk4 = p->unk10->unk28.unk4.unk24.unk4 - me1.unk4;
                d.unk8 = p->unk10->unk28.unk4.unk24.unk8 - me1.unk8;
            } else if (p->unk18 != NULL && (p->unk18->unk49 & 4)) {
                d.unk0 = p->unk18->unk10.unk0 - me1.unk0;
                d.unk4 = p->unk18->unk10.unk4 - me1.unk4;
                d.unk8 = p->unk18->unk10.unk8 - me1.unk8;
            } else {
                d.unk0 = record->unk8.unk0 - me1.unk0;
                d.unk4 = record->unk8.unk4 - me1.unk4;
                d.unk8 = record->unk8.unk8 - me1.unk8;
            }
            if (func_8001A100(&d) <= 0x1FFFF) {
                near = 1;
            }
        }
        if (p->unk1C & 1) {
            if (!near) {
                func_8003FE90(p);
            }
        } else if (near) {
            func_8003FE0C(p);
        }
        prev = p;
    }
}

UnkStruct_8003C14C *func_800402DC(UnkStruct_8003BA50 *arg0, u8 index, UnkStruct_8003D680 *arg2, s32 table, UnkStruct_8003F428 *arg4) {
    if (D_800A7040[table][index] == NULL) {
        return NULL;
    }
    if ((func_8003B3D8(index, table)->unk0.unk1 & 5) == 4) {
        if (arg0 == NULL) {
            return NULL;
        }
        if (arg0->unk8 != 0) {
            func_8003FD74(index, table, arg0, NULL);
        }
        return NULL;
    }
    return func_8003E984(func_8003D680(arg0, index, table, arg2, arg4, D_8009F31C), NULL, index, arg2, table);
}
