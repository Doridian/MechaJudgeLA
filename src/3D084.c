#include "common.h"
#include "psyq/libgte.h"
#include "game/fixed.h"
#include "1ADB4.h"
#include "280BC.h"
#include "2B10C.h"
#include "2FD70.h"
#include "30BD0.h"
#include "34DB0.h"
#include "356F8.h"
#include "39C00.h"
#include "3B290.h"
#include "3D084.h"
#include "4214.h"
#include "41EA0.h"
#include "48F14.h"
#include "51FD8.h"
#include "550BC.h"
#include "5A31C.h"
#include "5F2F0.h"
#include "64904.h"
#include "73BA8.h"
#include "74FE0.h"
#include "A16C.h"
#ifdef TARGET_PC
#include "port_game.h"
#endif

static s32 D_8009F7A0; /* the last actor's unk8 */
static s32 D_8009F7A4;
static u32 D_8009F7A8; /* which of D_800A2090 wait */
#ifdef TARGET_PC
static UnkStruct_8004D9EC more_waiting[31];
#define WAITING LIMIT(D_800A2090, more_waiting)
#else
#define WAITING D_800A2090
#endif
static u8 D_8009F7AC;
static UnkStruct_8004F09C *D_8009F7B0;

/* .bss */
static UnkStruct_8004D9EC D_800A2090[32]; /* (the code uses 16: a bit each of D_8009F7A8, up to 0xFFFF) */

/* Commons */
UnkStruct_8002AD58 *D_8009FA40; /* the actors: the first */
UnkStruct_8002AD58 *D_8009FA88; /* and the last */
s32 D_800A6F60[32];
UnkStruct_8004CD6C D_800A8F90;

void func_8004C884(UnkStruct_8004C920 *record) {
    UnkStruct_8004C920 *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = ALLOC(UnkStruct_8004C920, 2);
    if (copy == NULL) {
        return;
    }
    *copy = *record;
    func_8003C404(&copy->unk0);
}

UnkStruct_8003C14C *func_8004C920(UnkStruct_8004C920 *record) {
    UnkStruct_800188D0 m;
    UnkStruct_8004C324 *obj;

    obj = ALLOC(UnkStruct_8004C324, 1);
    if (obj == NULL) {
        return NULL;
    }
    func_8003C14C(&obj->unk0, &record->unk0);
    obj->unk66 = record->unk38;
    obj->unk68 = record->unk3A;
    obj->unk6A = record->unk3C;
    obj->unk6C = record->unk3E;
    func_800188D0(record->unk40, -record->unk42, 0, &m);
    obj->unk70[0] = m.unk0[2].unk0 >> 4;
    obj->unk70[1] = m.unk0[2].unk4 >> 4;
    obj->unk70[2] = m.unk0[2].unk8 >> 4;
    obj->unk76 = record->unk44;
    obj->unk78 = record->unk46;
    obj->unk7C = record->unk48;
    obj->unk0.unk24 = (intptr_t (*)(s32, UnkStruct_8003C14C *, uintptr_t, s32)) func_8004C324;
    obj->unk64 = record->unk34;
    obj->unk65 = record->unk35;
    obj->unk7A = record->unk36;
    obj->unk7B = record->unk4A;
    if (record->unk49 > 0x32) {
        obj->unk7D = 0x32;
    } else {
        obj->unk7D = record->unk49;
    }
    if (obj->unk7D < 0 || (obj->unk7B & 8)) {
        obj->unk0.unkA = 0x14;
    } else {
        obj->unk0.unkA = obj->unk7D;
    }
    obj->unk0.unk8 = 0;
    return &obj->unk0;
}

void func_8004CA98(UnkStruct_80019C38 *entry) {
    /* the chunk's data starts 4 bytes into the record */
    func_8004C884((UnkStruct_8004C920 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4));
    func_800181D4(entry);
}

void func_8004CAE4(void) {
    UnkStruct_8004CD6C *table;
    s32 limit;

    table = &D_800A8F90;
    table->unk0 = 0;
    D_800A6F60[0] = 0;
    D_8009F7A4 = 0;
    D_8009FA40 = NULL;
    D_8009FA88 = NULL;
    D_8009F7A0 = 0;
    D_8009F9F4 = NULL;
    D_800A6F60[1] = 0xF8;
    D_800A6F60[2] = 0xF80000;
    D_800A6F60[3] = 0xF800;
    D_800A6F60[4] = 0xF8F800;
    D_800A6F60[5] = 0xF8F8;
    D_800A6F60[6] = 0xF800F8;
    D_800A6F60[7] = 0xF8F8F8;
    D_800A6F60[8] = 0x78F8;
    D_800A6F60[9] = 0x78;
    D_800A6F60[10] = 0x780000;
    D_800A6F60[11] = 0x7800;
    D_800A6F60[12] = 0x787800;
    D_800A6F60[13] = 0x7878;
    D_800A6F60[14] = 0x780078;
    D_800A6F60[15] = 0x787878;
    D_800A6F60[16] = 0x3878;
    D_800A6F60[17] = 0xF8;
    D_800A6F60[18] = 0xF80000;
    D_800A6F60[19] = 0xF800;
    D_800A6F60[20] = 0x8080F8;
    D_800A6F60[21] = 0xF88070;
    D_800A6F60[22] = 0x80F880;
    D_800A6F60[23] = 0xF8;
    D_800A6F60[24] = 0xF80000;
    D_800A6F60[25] = 0xF800;
    D_800A6F60[26] = 0xF8F800;
    D_800A6F60[27] = 0xF8F8;
    D_800A6F60[28] = 0xF800F8;
    D_800A6F60[29] = 0xF8F8F8;
    D_800A6F60[30] = 0x78F8;
    D_800A6F60[31] = 0x787878;
    D_8009F7AC = 1;
    D_8009F7A8 = 0;
    if (D_8009FA94->unk5C == 1) {
        table->unk4 = 0xFE;
    } else if (D_8009FA94->unkC == 2) {
        table->unk4 = 0x12C;
    } else {
        table->unk4 = 0xC8;
    }
#ifdef TARGET_PC
    table->unk4 = LIMIT(table->unk4, NEAR_MORE);
#endif
}

/* D_800A6F60's 17th to 19th colours pulse with D_8009FAA4. */
void func_8004CC68(void) {
    s32 level;

    level = D_8009FAA4 >> 3;
    level &= 0x3F;
    if (level >= 0x20) {
        level = 0x3F - level;
    }
    level += 8;
    if (level >= 0x20) {
        level = 0x1F;
    }
    D_800A6F60[17] = level << 3;
    D_800A6F60[18] = ((level / 2) << 3) | ((level / 2) << 11) | (level << 19);
    D_800A6F60[19] = level << 11;
}

#ifdef TARGET_PC
/* The mission's end: the last actors go.  func_80061020 counts in the
   players and the opponent, some freed by then, and in the spawners, which
   nobody reads any more: it isn't called. */
static s32 host_ending;
#endif

void func_8004CCDC(void) {
    UnkStruct_8002AD58 *actor;
    struct UnkStruct_80047088 **p;
    s32 i;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 != 0) {
            actor->unk24 |= 0x4000000;
            func_8004D958(actor);
        }
    }
#ifdef TARGET_PC
    host_ending = 1;
#endif
    func_8004D598();
#ifdef TARGET_PC
    host_ending = 0;
#endif
    D_8009F7A0 = 0;
    for (i = 1, p = &D_8009FA58[1]; i >= 0; i--) {
        *p-- = NULL;
    }
}

void func_8004CD6C(s32 msg, uintptr_t arg2, s32 arg3) {
    UnkStruct_8002AD58 **cursor;
    UnkStruct_8002AD58 *actor;
    s32 n;

    cursor = NEAR_ACTORS;
    for (n = D_800A8F90.unk0; n > 0; n--) {
        actor = *cursor++;
        if (actor->unk8 > 0) {
            actor->unk4(msg, actor, arg2, arg3);
        }
    }
}

void func_8004CE04(void) {
    UnkStruct_8002AD58 *actor;
    s32 i;

    for (i = 0; i < D_800A8F90.unk0; i++) {
        actor = NEAR_ACTORS[i];
        if (actor->unk8 <= 0) {
            continue;
        }
        if (actor->unk1C < 0) {
            actor->unk4(4, actor, 0, 0);
        } else if (actor->unk24 & 0x4000) {
            actor->unk24 &= ~0x4000;
            func_8003BAE4(actor, (actor->unk19 >> 3) & 0x1E);
        }
    }
}

/* The actors' commands (their unkC): the ones every kind takes; one done
   is taken out, one that isn't is its kind's. */
void func_8004CECC(void) {
    UnkStruct_8003C9FC hit;
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 *child;
    s32 n;
    s32 i;
    s32 k;
    u8 cmd;
    s32 arg;

    for (n = 0; n < D_800A8F90.unk0; n++) {
        actor = NEAR_ACTORS[n];
        if (actor->unk8 <= 0) {
            continue;
        }
        for (i = 0; (cmd = actor->unkC[i].unk0) != 0;) {
            arg = actor->unkC[i].unk1;
            switch (cmd) {
                case 0x39:
                    if (actor->unk24 & 0x400000) {
                        func_800457B8(actor->unk8, actor->unk22);
                        actor->unk24 &= ~0x400000;
                    }
                    actor->unk21 = arg;
                    break;
                case 0x3A:
                    actor->unk1A = arg;
                    break;
                case 0x3C:
                    actor->unk24 &= ~0x1000080;
                    hit.unk0 = 0;
                    hit.unk6 = 1;
                    hit.unk8 = NULL;
                    if (arg < 2) {
                        s32 mask = ~actor->unk1C >> 31; /* 0 if it is negative */

                        hit.unk4 = (actor->unk1C + 1) & mask;
                    } else {
                        hit.unk4 = arg;
                    }
                    if ((s16) hit.unk4 > 0) {
                        actor->unk4(0xE, actor, (uintptr_t) &hit, 0);
                    }
                    break;
                case 0x3D:
                    actor->unk24 |= 0x4000000;
                    if (arg == 1) {
                        actor->unk24 |= 0x8000000;
                    }
                    func_8004D958(actor);
                    break;
                case 0x3E:
                    actor->unk23 = arg;
                    break;
                case 0x3F:
                    if (arg != 0) {
                        actor->unk24 |= 0x1000080;
                    } else {
                        actor->unk24 &= ~0x1000080;
                    }
                    break;
                case 0x40:
                    if (arg != 0) {
                        actor->unk24 |= 0x20000;
                    } else {
                        actor->unk24 &= ~0x20000;
                    }
                    break;
                case 0x38:
                    actor->unk1C = arg * 100;
                    switch (actor->unk16) {
                        case 0x14:
                            child = &((UnkStruct_800382B4 *) actor)->unk158.unk1[0]->unk0;
                            if (child != NULL) {
                                child->unk1C = arg * 100;
                            }
                            break;
                        case 0x1C:
                            for (k = 0; k < 4; k++) {
                                child = &((UnkStruct_800382B4 *) actor)->unk158.unk1[k]->unk0;
                                if (child != NULL) {
                                    child->unk1C = arg * 100;
                                }
                            }
                            break;
                    }
                    break;
                case 0x41:
                    actor->unk1C = arg;
                    break;
                case 0x42:
                    actor->unk17 = arg;
                    break;
                case 0x43:
                    actor->unk18 = arg;
                    break;
                case 0x44:
                    actor->unk92 = arg >> 8;
                    actor->unk93 = arg;
                    if (actor->unk16 == 1 || actor->unk16 == 0x14 || actor->unk16 == 0x1C) {
                        for (k = 0; k < 4; k++) {
                            child = NULL;
                            switch (actor->unk16) {
                                case 1:
                                    child = &((UnkStruct_80047088 *) actor)->unkDC->unk0;
                                    break;
                                case 0x14:
                                    child = &((UnkStruct_800382B4 *) actor)->unk158.unk1[0]->unk0;
                                    break;
                                case 0x1C:
                                    child = &((UnkStruct_800382B4 *) actor)->unk158.unk1[k]->unk0;
                                    break;
                            }
                            if (child != NULL) {
                                child->unk92 = arg >> 8;
                                child->unk93 = arg;
                            }
                            if (actor->unk16 != 0x1C) {
                                break;
                            }
                        } 
                    }
                    break;
                case 0x64:
                case 0x65:
                    func_8003FD10(cmd, actor, arg);
                    break;
                case 0x3B:
                    if (arg != 0) {
                        actor->unk24 &= ~4;
                    } else {
                        actor->unk24 |= 4;
                    }
                    break;
                case 0x45:
                    if (arg != 0) {
                        actor->unk24 &= ~0x20;
                    } else {
                        actor->unk24 |= 0x20;
                    }
                    if (actor->unk16 == 1 || actor->unk16 == 0x14 || actor->unk16 == 0x1C) {
                        for (k = 0; k < 4; k++) {
                            child = NULL;
                            switch (actor->unk16) {
                                case 1:
                                    child = &((UnkStruct_80047088 *) actor)->unkDC->unk0;
                                    break;
                                case 0x14:
                                    child = &((UnkStruct_800382B4 *) actor)->unk158.unk1[0]->unk0;
                                    break;
                                case 0x1C:
                                    child = &((UnkStruct_800382B4 *) actor)->unk158.unk1[k]->unk0;
                                    break;
                            }
                            if (child != NULL) {
                                if (arg != 0) {
                                    child->unk24 &= ~0x20;
                                } else {
                                    child->unk24 |= 0x20;
                                }
                            }
                            if (actor->unk16 != 0x1C) {
                                break;
                            }
                        } 
                    }
                    break;
                default:
                    i++;
                    goto next;
            }
            func_8002A5B4(actor, i);
        next:
            if (i >= 4) {
                break;
            }
        }
    }
}


void func_8004D3D4(UnkStruct_8002AD58 *actor) {
    if (D_8009FA88 != NULL) {
        D_8009FA88->unk0 = actor;
    } else {
        D_8009FA40 = actor;
    }
    D_8009FA88 = actor;
    actor->unk0 = NULL;
}

UnkStruct_8002AD58 *func_8004D3FC(s32 size) {
    UnkStruct_8002AD58 *actor;

    actor = ALLOC_BOTH(size, 3);
    actor->unk8 = ++D_8009F7A0;
    func_8004D3D4(actor);
    return actor;
}

UnkStruct_8002AD58 *func_8004D444(UnkStruct_8004D444 *def) {
    UnkStruct_8002AD58 *actor;
    s32 (*handler)(s32, UnkStruct_8002AD58 *, uintptr_t, s32);

    actor = ALLOC_BOTH(def->unk0(1, NULL, 0, 0), 3);
    handler = def->unk0;
    actor->unk4 = handler;
    actor->unk8 = ++D_8009F7A0;
    handler(2, actor, (uintptr_t) def, 0);
    func_8004D3D4(actor);
    return actor;
}

s32 func_8004D4D4(UnkStruct_8004D444 *def) {
    return func_8004D444(def)->unk8;
}

s32 func_8004D4F8(UnkStruct_8004D444 *def) {
    UnkStruct_8002AD58 *actor;
    s32 (*handler)(s32, UnkStruct_8002AD58 *, uintptr_t, s32);

    actor = ALLOC_BOTH(def->unk0(1, NULL, 0, 0), 3);
    handler = def->unk0;
    actor->unk4 = handler;
    actor->unk8 = ++D_8009F7A0;
    handler(2, actor, (uintptr_t) def, 0);
    func_8004D3D4(actor);
    actor->unk24 |= 0x10000000;
    return actor->unk8;
}

/* Frees the actors that went (unk8 0), each told so first (message 5). */
void func_8004D598(void) {
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 *next;
    UnkStruct_8002AD58 *prev;
#ifdef TARGET_PC
    s32 keep;
#endif

    prev = NULL;
    next = D_8009FA40;
    while (next != NULL) {
        actor = next;
        next = next->unk0;
        if (actor->unk8 == 0) {
#ifdef TARGET_PC
            if ((actor->unk24 & 0x10000000) && !host_ending) {
#else
            if (actor->unk24 & 0x10000000) {
#endif
                func_80061020(actor);
            }
            actor->unk4(5, actor, 0, 0);
            if (prev != NULL) {
                if ((prev->unk0 = actor->unk0) != NULL) {
                    goto release;
                }
            } else {
                if ((D_8009FA40 = actor->unk0) != NULL) {
                    goto release;
                }
            }
            D_8009FA88 = prev;
        release:
#ifdef TARGET_PC
            keep = actor->unk16 == 1 ? sizeof(UnkStruct_80047088) : sizeof(*actor);
#endif
            func_800181D4(actor);
#ifdef TARGET_PC
            /* Who points to an actor finds out that it went by its unk8, still
               0 in the freed block or another's by then; and D_8009FA58 still
               has the players at a mission's end, their unkAC NULL by then
               (30BD0's func_80042470 reads it). */
            port_heap_keep(actor, keep);
#endif
        } else {
            prev = actor;
        }
    }
}

UnkStruct_8002AD58 *func_8004D664(s32 id) {
    UnkStruct_8002AD58 *actor;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 == id) {
            break;
        }
    }
    return actor;
}

UnkStruct_8002AD58 *func_8004D69C(s32 key) {
    UnkStruct_8002AD58 *actor;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk14 == key) {
            break;
        }
    }
    return actor;
}

/* The mission's actors and objects from their chunks (func_80019A74's
   list): a tACT record of kind 0x57 to 0x63 goes to its kind's loader,
   any other makes an actor. */
void func_8004D6D4(UnkStruct_80019C38 *entry) {
    UnkStruct_8004D444 made;
    UnkStruct_8004D444 *def;
    UnkStruct_80019CA0 *chunk;
    u32 i;
    UnkStruct_80060F34 *list;
    s32 (*handler)(s32, UnkStruct_8002AD58 *, uintptr_t, s32);

    if (D_8009F7AC != 0) {
        D_8009F7AC = 0;
        func_800695A8();
    }
    def = &made;
    /* the chunk's data starts 4 bytes into the record */
    def->unk8 = (UnkStruct_8002A5F4 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4);
    switch (def->unk8->unk4) {
        case 0x5F:
            func_800319D4(entry);
            break;
        case 0x60:
            func_80084110(entry);
            break;
        case 0x61:
            func_80049EA8(entry);
            break;
        case 0x62:
            func_80060838(entry);
            break;
        case 0x63:
            func_8006A918(entry);
            break;
        case 0x5E:
            func_8004488C(entry);
            break;
        case 0x5D:
            func_80041070(entry);
            break;
        case 0x5C:
            func_8006ED78(entry);
            break;
        case 0x5A:
            func_8004CA98(entry);
            break;
        case 0x5B:
            func_8003BDA0(entry);
            break;
        case 0x59:
            func_800706C4(entry);
            break;
        case 0x58:
            func_800740B8(entry);
            break;
        case 0x57:
            func_80076878(entry);
            break;
        default:
#ifdef TARGET_PC
            def->unk4 = port_entry_list(entry);
#else
            chunk = func_80019CA0(entry->unk0, entry->unk20, 0x6152534C, entry->unk1C);
            def->unk4 = (UnkStruct_80060F34 *) &chunk->unk8;
            chunk->unk8 = (u32) (chunk->unk4 - sizeof(UnkStruct_80019CA0)) / sizeof(UnkStruct_80060FAC);
#endif
            for (i = 0; i < def->unk4->unk0; i++) {
                if (def->unk4->unk4[i].unk4.unk0 != 0) {
                    def->unk4->unk4[i].unk4.unk1 =
                        func_80019BF0(def->unk4->unk4[i].unk0, def->unk4->unk4[i].unk4.unk0);
                }
            }
            handler = func_8002AE54(def->unk8->unk4);
            list = def->unk4;
            def->unk0 = handler;
            def->unkC = entry;
            entry->unk8 = NULL;
            entry->unk0 = (UnkStruct_80019CA0 *) list;
            entry->unk4.unk2 = func_8004D4D4(def);
            FREE_ENTRY(entry);
            break;
    }
}


void func_8004D924(UnkStruct_80019C38 *entry) {
    func_80019A74(entry);
    D_8009F9F4 = entry->unk0;
}

/* An actor goes: its text runs (unless 0x8000000), and 356F8's
   func_800457B8 is told (0x400000). */
void func_8004D958(UnkStruct_8002AD58 *actor) {
    if (actor->unk8 == 0) {
        return;
    }
    if (!(actor->unk24 & 0x8000000) && actor->unk98 != NULL) {
        func_80069D68(actor->unk98, !(actor->unk24 & 0x4000000), -1, actor);
    }
    if (actor->unk24 & 0x400000) {
        func_800457B8(actor->unk8, actor->unk22);
    }
    actor->unk8 = 0;
}

s32 func_8004D9EC(UnkStruct_8002AD58 *actor, s32 what, s32 arg) {
    UnkStruct_8004D9EC *msg;
    s32 bit;
    s32 result;

    if (D_8009F7A8 == LIMIT(0xFFFF, 0x7FFFFFFF)) {
        return 0;
    }
    msg = WAITING;
    bit = 1;
    while (D_8009F7A8 & bit) {
        bit <<= 1;
        msg++;
    }
    result = 1;
    msg->unk4 = actor;
    D_8009F7A8 |= bit;
    msg->unk0 = what;
    msg->unk1 = arg;
    msg->unk8 = actor->unk8;
    msg->unk2 = 600;
    return result;
}

u8 func_8004DA58(u32 what) {
    if (what - 0x3C < 10 || what - 0x64 < 2) {
        return 1;
    }
    return 0;
}

/* Gives an actor a command (func_8004CECC does the common ones): into a
   free place of its unkC; 0 when it has none, unless it may wait (queue).
   Some kinds take none, and two only the common ones: 1 for them. */
u8 func_8004DA84(UnkStruct_8002AD58 *actor, s32 what, s32 arg, s32 queue) {
    s32 i;

    switch (actor->unk16) {
        case 0x12:
        case 0x15:
            if (func_8004DA58(what) != 0) {
                break;
            }
        case 2:
        case 3:
        case 4:
        case 7:
        case 0xF:
        case 0x17:
            return 1;
    }
    for (i = 0; i < 4; i++) {
        if (actor->unkC[i].unk0 == 0) {
            actor->unkC[i].unk0 = what;
            actor->unkC[i].unk1 = arg;
            return 1;
        }
    }
    if (queue != 0) {
        return func_8004D9EC(actor, what, arg);
    }
    return 0;
}


/* Tries the waiting messages again, every 600 of `elapsed`: one goes once
   its actor takes it, or has gone. */
void func_8004DB74(s32 elapsed) {
    s32 i;
    u32 pending;
    UnkStruct_8004D9EC *msg;
    s32 bit;

#ifdef TARGET_PC
    port_game_frame();
#endif

    /* fake: i set here keeps the registers (s1 i, s4 the 1 of bit << i) */
    i = D_8009F7A8 == 0;
    if (i) {
        return;
    }
    pending = D_8009F7A8;
    msg = WAITING;
    i = 0;
    bit = 1;
    do {
        if (pending & 1) {
            msg->unk2 -= elapsed;
            if (msg->unk2 <= 0) {
                msg->unk2 += 600;
                if (msg->unk4->unk8 != msg->unk8 || func_8004DA84(msg->unk4, msg->unk0, msg->unk1, 0) != 0) {
                    D_8009F7A8 ^= bit << i;
                }
            }
        }
        i++;
        msg++;
        pending >>= 1;
    } while (pending != 0);
}

void func_8004DC64(s32 key, s32 what, s32 arg) {
    UnkStruct_8002AD58 *actor;

    switch (what) {
        case 0x7C:
            func_80031BEC(key, 0x7C, arg);
            break;
        case 0x7E:
            func_8004953C(key, 0x7E, arg);
            break;
        case 0x69:
            func_8003FD6C(key, 0x69, arg);
            break;
        default:
            for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
                if (actor->unk14 == key && actor->unk8 != 0) {
                    func_8004DA84(actor, what, arg, 1);
                }
            }
            break;
    }
}

void func_8004DD68(s32 key, s32 what, s32 arg) {
    UnkStruct_8002AD58 *actor;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk17 == key && actor->unk8 != 0) {
            func_8004DA84(actor, what, arg, 1);
        }
    }
}

void func_8004DDF4(s32 key, s32 what, s32 arg) {
    UnkStruct_8002AD58 *actor;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk18 == key && actor->unk8 != 0) {
            func_8004DA84(actor, what, arg, 1);
        }
    }
}

s32 func_8004DE80(s32 key, uintptr_t arg) {
    UnkStruct_8002AD58 *actor;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk14 == key) {
            return actor->unk4(0xC, actor, arg, 0);
        }
    }
    return 0;
}

void func_8004DEE0(UnkStruct_8002AD58 *actor) {
    if (actor->unk9C != NULL && actor->unk9C[0] != 0) {
        func_80069D68(actor->unk9C, actor->unk1C < 0, -1, actor);
    }
}

#ifdef TARGET_PC
UnkStruct_8002AD58 *port_near_actors[NEAR_MORE];
#endif

/* Lists in D_800A8F90 the actors near the first player (or D_8009F9A0),
   closest first by radius: the list full, it starts again 0x4000 closer
   (down to 0x20000).  Near ones get 0x20000000; within 0x22000, their
   sound (356F8's func_80045678, kind unk21) follows them, and every 300
   frames the nearest with 0x100000 (not of kind 0x24) runs its unk9C. */
void func_8004DF28(void) {
    UnkStruct_8002AD58 *nearest;
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 **cursor;
    s32 x;
    s32 z;
    s32 best;
    s32 check;
    s32 radius;
    s32 n;
    s32 dx;
    s32 dz;
    s32 min;
    s32 at;
    s32 sign;

    nearest = NULL;
    x = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0;
    z = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8;
    best = 0x40000000;
    if (D_8009F9A0 != NULL) {
        x = D_8009F9A0->unk28.unk4.unk24.unk0;
        z = D_8009F9A0->unk28.unk4.unk24.unk8;
    }
    check = 0;
    radius = 0x38000;
again:
    if (D_8009F7A4 <= D_8009FAA4) {
        check = 1;
        D_8009F7A4 = D_8009FAA4 + 300;
    }
    cursor = NEAR_ACTORS;
    n = 0;
    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 == 0) {
            continue;
        }
        at = actor->unk28.unk4.unk24.unk0;
        dx = at - x;
        sign = dx >> 31;
        dx = (sign + dx) ^ sign;
        at = actor->unk28.unk4.unk24.unk8;
        dz = at - z;
        sign = dz >> 31;
        dz = (sign + dz) ^ sign;
        min = dx;
        if (dz < dx) {
            min = dz;
        }
        dx += dz;
        dx -= min / 2;
        if ((actor->unk24 & 8) || dx < radius) {
            actor->unk24 = (actor->unk24 | 0x20000000) & ~0x02000000;
            if (dx < 0x22000) {
                if (check && (actor->unk24 & 0x100000) && actor->unk16 != 0x24 && dx < best) {
                    best = dx;
                    nearest = actor;
                }
                if (actor->unk21 != 0) {
                    if (!(actor->unk24 & 0x400000)) {
                        actor->unk22 = func_80045678(actor->unk21, actor->unk8, actor->unk28.unk4.unk24.unk0, actor->unk28.unk4.unk24.unk8, -1);
                        if (actor->unk22 >= 0) {
                            actor->unk24 |= 0x400000;
                        }
                    } else {
                        func_8004572C(actor->unk8, actor->unk28.unk4.unk24.unk0, actor->unk28.unk4.unk24.unk8, -1, actor->unk22);
                    }
                }
            } else if (actor->unk24 & 0x400000) {
                func_800457B8(actor->unk8, actor->unk22);
                actor->unk24 &= ~0x400000;
            }
            if (n >= D_800A8F90.unk4) {
                radius -= 0x4000;
                if (radius > 0x20000) {
                    goto again;
                }
                break;
            }
            n++;
            *cursor++ = actor;
        } else {
            actor->unk24 &= ~0x20000000;
            if (actor->unk24 & 0x400000) {
                func_800457B8(actor->unk8, actor->unk22);
                actor->unk24 &= ~0x400000;
            }
        }
    }
    D_800A8F90.unk0 = n;
    if (nearest != NULL) {
        func_8004DEE0(nearest);
    }
}


/* The same with two players: near either of them. */
void func_8004E248(void) {
    UnkStruct_8002AD58 *nearest;
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 **cursor;
    s32 check;
    s32 x;
    s32 z;
    s32 x2;
    s32 z2;
    s32 best;
    s32 radius;
    s32 n;
    s32 dx;
    s32 dz;
    s32 min;
    s32 dx2;
    s32 ax;
    s32 az;
    s32 sign;

    nearest = NULL;
    x = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0;
    z = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8;
    x2 = D_8009FA58[1]->unk0.unk28.unk4.unk24.unk0;
    z2 = D_8009FA58[1]->unk0.unk28.unk4.unk24.unk8;
    best = 0x40000000;
    if (D_8009F9A0 != NULL) {
        x2 = D_8009F9A0->unk28.unk4.unk24.unk0;
        z2 = D_8009F9A0->unk28.unk4.unk24.unk8;
        x = x2;
        z = z2;
    }
    check = 0;
    radius = 0x38000;
again:
    if (D_8009F7A4 <= D_8009FAA4) {
        check = 1;
        D_8009F7A4 = D_8009FAA4 + 300;
    }
    cursor = NEAR_ACTORS;
    n = 0;
    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 == 0) {
            continue;
        }
        ax = actor->unk28.unk4.unk24.unk0;
        az = actor->unk28.unk4.unk24.unk8;
        dx = ax - x;
        sign = dx >> 31;
        dx = (sign + dx) ^ sign;
        dz = az - z;
        sign = dz >> 31;
        dz = (sign + dz) ^ sign;
        min = dx;
        if (dz < dx) {
            min = dz;
        }
        dx += dz;
        dx -= min / 2;
        if (dx >= 0x22000) {
            dx2 = ax - x2;
            sign = dx2 >> 31;
            dx2 = (sign + dx2) ^ sign;
            min = dx2;
            dz = az - z2;
            sign = dz >> 31;
            dz = (sign + dz) ^ sign;
            if (dz < dx2) {
                min = dz;
            }
            dx2 += dz;
            dx2 -= min / 2;
            if (dx2 < dx) {
                dx = dx2;
            }
        }
        if ((actor->unk24 & 8) || dx < radius) {
            actor->unk24 = (actor->unk24 | 0x20000000) & ~0x02000000;
            if (dx < 0x22000) {
                if (check && (actor->unk24 & 0x100000) && actor->unk16 != 0x24 && dx < best) {
                    best = dx;
                    nearest = actor;
                }
                if (actor->unk21 != 0) {
                    if (!(actor->unk24 & 0x400000)) {
                        actor->unk22 = func_80045678(actor->unk21, actor->unk8, actor->unk28.unk4.unk24.unk0, actor->unk28.unk4.unk24.unk8, -1);
                        if (actor->unk22 >= 0) {
                            actor->unk24 |= 0x400000;
                        }
                    } else {
                        func_8004572C(actor->unk8, actor->unk28.unk4.unk24.unk0, actor->unk28.unk4.unk24.unk8, -1, actor->unk22);
                    }
                }
            } else if (actor->unk24 & 0x400000) {
                func_800457B8(actor->unk8, actor->unk22);
                actor->unk24 &= ~0x400000;
            }
            if (n >= D_800A8F90.unk4) {
                radius -= 0x4000;
                if (radius > 0x20000) {
                    goto again;
                }
                break;
            }
            n++;
            *cursor++ = actor;
        } else {
            actor->unk24 &= ~0x20000000;
            if (actor->unk24 & 0x400000) {
                func_800457B8(actor->unk8, actor->unk22);
                actor->unk24 &= ~0x400000;
            }
        }
    }
    D_800A8F90.unk0 = n;
    if (nearest != NULL) {
        func_8004DEE0(nearest);
    }
}


/* How far other is from actor (x and z), if below range, and, with
   cosmin above -0x10000, in front of it: the cosine of the angle to it at
   least cosmin; else -1. */
s32 func_8004E5F0(UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *other, s32 range, s32 cosmin) {
    s32 dx;
    s32 dz;
    s32 dist;
    s32 fx;
    s32 fz;
    s32 dot;
    s32 c;

    dx = other->unk28.unk4.unk24.unk0 - actor->unk28.unk4.unk24.unk0;
    if (range >= dx) {
        if (dx < -range) {
            return -1;
        }
        dz = other->unk28.unk4.unk24.unk8 - actor->unk28.unk4.unk24.unk8;
        if (dz > range) {
            return -1;
        }
        if (dz < -range) {
            return -1;
        }
        dist = SquareRoot12(MUL_FIXED16(dx, dx) + MUL_FIXED16(dz, dz)) * 4;
        if (dist < range) {
            if (cosmin <= -0x10000 || dist < 9) {
                return dist;
            }
            if (actor->unk16 == 1) {
                /* a player's object */
                fx = ((UnkStruct_80047088 *) actor)->unkA0.unk0;
                fz = ((UnkStruct_80047088 *) actor)->unkA0.unk8;
            } else {
                fx = actor->unk78.unk0;
                fz = actor->unk78.unk8;
            }
            dot = MUL_FIXED16(fx, dx);
            dot += MUL_FIXED16(fz, dz);
            c = DIV_FIXED16(dot, dist);
            if (c >= cosmin) {
                return dist;
            }
        }
    }
    return -1;
}


/* An actor, other than actor, by what `which` says key is (1, its unk16;
   2, its unk14; 3, its unk17; 4, its unk18; 5, a bit per unk18; 6, any: only
   counted; 7, its unk14 has 0x4000), and how: 0, the first; 1, the nearest
   within range that func_8004E5F0 finds in front of actor (its cosmin), with
   byLevel the one of the highest unk19 first; 2, any, at random; 3, as 1, if
   nothing is between them (550BC's func_800684AC); 6, actor itself. */
UnkStruct_8002AD58 *func_8004E80C(UnkStruct_8002AD58 *actor, s32 which, s32 key, s32 how, s32 range, s32 cosmin, u8 byLevel) {
    UnkStruct_8002AD58 *found;
    UnkStruct_8002AD58 *other;
    s32 id;
    s32 best;
    s32 level;
    s32 count;
    s32 dist;
    s32 i;

    if (how == 6) {
        return actor;
    }
    count = 0;
    found = NULL;
    best = range;
    id = actor->unk8;
    if (byLevel) {
        level = -1;
    }
    for (i = 0; i < D_800A8F90.unk0; i++) {
        other = NEAR_ACTORS[i];
        if (other->unk8 <= 0 || other->unk8 == id || other == actor || (other->unk24 & 1)) {
            continue;
        }
        if (actor->unk16 == 1 && (other->unk24 & 0x20000)) {
            continue;
        }
        switch (which) {
            case 2:
                if (other->unk14 != key) {
                    continue;
                }
                break;
            case 1:
                if (other->unk16 != key) {
                    continue;
                }
                break;
            case 3:
                if (other->unk17 != key) {
                    continue;
                }
                break;
            case 4:
                if (other->unk18 != key) {
                    continue;
                }
                break;
            case 5:
                if (!((1 << other->unk18) & key)) {
                    continue;
                }
                break;
            case 7:
                if (!(other->unk14 & 0x4000)) {
                    continue;
                }
                break;
            default:
                return NULL;
        }
        switch (how) {
            case 0:
                return other;
            case 1:
            case 3:
                if (byLevel && (other->unk19 & 0xF) < level) {
                    continue;
                }
                dist = func_8004E5F0(actor, other, range, cosmin);
                if (dist < 0) {
                    continue;
                }
                if (dist >= best && (!byLevel || (other->unk19 & 0xF) <= level)) {
                    continue;
                }
                if (how != 1 && func_800684AC(&actor->unk28.unk34, &other->unk28.unk34, NULL, 0, 0) != 0) {
                    continue;
                }
                best = dist;
                found = other;
                if (byLevel) {
                    level = other->unk19 & 0xF;
                }
                break;
            case 2:
                count++;
                break;
            default:
                return NULL;
        }
    }
    if (how != 2) {
        return found;
    }
    if (count > 0) {
        count = (u32) func_80019668() % count;
        for (i = 0; i < D_800A8F90.unk0; i++) {
            other = NEAR_ACTORS[i];
            if (other->unk8 <= 0 || other->unk8 == id) {
                continue;
            }
            switch (which) {
                case 2:
                    if (other->unk14 != key) {
                        continue;
                    }
                    break;
                case 1:
                    if (other->unk16 != key) {
                        continue;
                    }
                    break;
                case 3:
                    if (other->unk17 != key) {
                        continue;
                    }
                    break;
                case 4:
                    if (other->unk18 != key) {
                        continue;
                    }
                    break;
                case 5:
                    if (!((1 << other->unk18) & key)) {
                        continue;
                    }
                    break;
                case 7:
                    if (!(other->unk14 & 0x4000)) {
                        continue;
                    }
                    break;
            }
            if (--count < 0) {
                return other;
            }
        }
    }
    return NULL;
}


void func_8004EC74(void) {
    UnkStruct_8002AD58 **cursor;
    UnkStruct_8002AD58 *actor;
    s32 n;

    cursor = NEAR_ACTORS;
    for (n = D_800A8F90.unk0; n > 0; n--) {
        actor = *cursor++;
        if (actor->unk8 > 0 && actor->unk88 != 0) {
            actor->unk4(0xD, actor, 0, 0);
            actor->unk88 = 0;
            actor->unk90 = 0x7F00;
        }
    }
}

void func_8004ED18(UnkStruct_800A3190 *from, UnkStruct_800A3190 *to, s32 player) {
    UnkStruct_8002AD58 *actor;

    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        if (actor->unk8 > 0 && actor->unk23 != 0 && !(actor->unk24 & 0x30) && actor->unk28.unk0 != NULL) {
            func_80065834(actor, from, to, player);
        }
    }
}

void func_8004EDC8(UnkStruct_80047088 *obj) {
    UnkStruct_80044610 pos;
    UnkStruct_8002AD58 **cursor;
    UnkStruct_8002AD58 *actor;
    UnkStruct_800426A8 *marks;
    DR_TPAGE *p;
    s32 size;
    s32 blink;
    s32 n;
    u32 bits;
    u32 c;
    s32 k;

    func_8005A9C4(obj);
#if VERSION_US
    size = 0x5C;
    if (HUD_SIDE(obj->unkAC->unkC1) == 0) {
        size = 0xC;
    }
#else
    size = 0xC;
    if (HUD_SIDE(obj->unkAC->unkC1) == 1) {
        size = 0x5C;
    }
#endif
    cursor = NEAR_ACTORS;
    p = &(D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90)->tpage;
    p->code[0] = 0xE100069E;
    setaddr(p, 0);
    setlen(p, 1);
    blink = D_8009FAA4 & 0x80;
    for (n = D_800A8F90.unk0; n > 0; n--) {
        actor = *cursor++;
        if (actor->unk8 > 0) {
            c = actor->unk23;
            if (c != 0) {
                k = c & 0x1F;
                if (!(actor->unk24 & 0x30) && (k < 0x17 || blink)) {
                    func_8005B088(&actor->unk28.unk4.unk24, D_800A6F60[k], size, c >> 5);
                }
            }
        }
    }
    marks = obj->unkAC->unk300;
    if (marks != NULL) {
        bits = marks->unkA4;
        if (bits & 0x924924) {
            for (n = 0; n < 8; n++) {
                pos.unk4 = 0;
                if (bits & 4) {
                    c = marks->unkA8[n];
                    pos.unk0 = marks->unkB0[n].unk0.unk2 << 9;
                    k = c & 0x1F;
                    pos.unk8 = marks->unkB0[n].unk0.unk0 << 9;
                    if (k < 0x17 || blink) {
                        func_8005B088(&pos, D_800A6F60[k], size, c >> 5);
                    }
                }
                bits >>= 3;
            }
        }
    }
}

void func_8004EFD4(void) {
    D_8009F7B0 = NULL;
}

void func_8004EFE0(void) {
    if (D_8009F7B0 != NULL) {
        func_800181D4(D_8009F7B0);
    }
    D_8009F7B0 = NULL;
}

/* Four levels from four corners' (no caller): the first, the means of it
   and the second and of it and the third, the mean of all four; then each
   is meant to become (x + 7) / 16, at most 15, but the unsigned shift makes
   it 15 or 16. */
void func_8004F00C(u32 a, u32 b, u32 c, u32 d, u32 *out) {
    u32 i;

    out[0] = a;
    out[1] = (a + b + 1) >> 1;
    out[2] = (a + c + 1) >> 1;
    out[3] = (c + d + a + b + 2) >> 2;
    for (i = 0; i < 4; i++) {
        u32 v = ((out[i] + 7) >> 4) - 15;

        out[i] = ((v >> 31) & v) + 15;
    }
}

void func_8004F08C(void) {
    s32 unused[4];
}

u8 *func_8004F09C(UnkStruct_80044610 *pos) {
    UnkStruct_8004F09C *map;
    u8 *cells;
    s32 x;
    s32 z;

    map = D_8009F7B0;
    cells = map->unk8;
    if (map == NULL) {
        /* fake: something that left no code here: without it NULL is set before the test */
        __asm__("");
        return NULL;
    }
    x = pos->unk8 >> 14;
    z = pos->unk0 >> 14;
    x += map->unk4;
    z += map->unk0;
    if (x < 0) {
        x = 0;
    }
    if (z < 0) {
        z = 0;
    }
    /* fake: x and z aren't used in the original's code, but their clamps are there: a use that the
       compiler removes late (both added terms are 0) keeps them */
    return cells + ((u8) z >> 8) + ((u8) x >> 8);
}

