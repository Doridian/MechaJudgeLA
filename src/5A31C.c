/* 5A31C (0x80069B1C): the numbers of a mission's texts and what runs them
   (func_80069D68), then the player's three weapons (func_8006A880 on). */
#include "5A31C.h"
#include "190BC.h"
#include "228E4.h"
#include "2FD70.h"
#include "30BD0.h"
#include "356F8.h"
#include "3803C.h"
#include "3D084.h"
#include "3F8F0.h"
#include "41EA0.h"
#include "5F2F0.h"
#include "51FD8.h"
#include "550BC.h"
#include "73BA8.h"
#include "A874.h"
#include "game/fixed.h"

u32 D_8009F380 = 0x0808FF00;
u32 D_8009F384 = 0x0CFF0C00;

u8 D_8009F840;
s32 D_8009F848;

s32 D_800A3320[8];
UnkStruct_800A3340 D_800A3340[6];

/* The size of x, as its sign's bits make it. */
#define SIZE_OF(x) ((((x) >> 31) + (x)) ^ ((x) >> 31))

#define VARS ((UnkStruct_80069D68 *) D_8009FA94)
/* A script that counts one of unkE4's (0x16, 0x1A, 0x31, 0x35): the original
   steps the pointer, not what it points to, which would stop it the next
   time it is read; the port counts what was meant. */
#ifdef TARGET_PC
#define COUNT(a) (*VARS->unk0.unkE4[a])
#else
#define COUNT(a) (VARS->unk2.unkE4[a])
#endif

void func_80069B1C(void) {
    UnkStruct_8009FA94 *vars;

    vars = D_8009FA94;
    vars->unkE4[0] = &D_8009FAA4;
    vars->unkE4[1] = &D_8009FAB4;
    vars->unkE4[2] = &D_8009FA70;
    vars->unkE4[3] = &D_8009FACC;
}

void func_80069B58(void) {
    s32 i;
    s32 none;

    D_8009FA94->unk18[0] = (u32) func_80019668() % 1000;
    D_8009FA94->unk18[1] = (u32) func_80019668() % 1000;
    D_8009FA94->unk18[2] = (u32) func_80019668() % 1000;
    D_8009FA94->unk18[3] = (u32) func_80019668() % 1000;
    for (i = 0; i < 32; i++) {
        D_8009F9F8[i] = (u32) func_80019668() % 1000;
    }
    for (i = 99; i >= 0; i--) {
        D_8009FAD4[i] = 0;
    }
    none = -10;
    for (i = 31; i >= 0; i--) {
        D_8009F9A4[i] = none;
    }
    func_80069B1C();
    D_8009F840 = 0;
}

void func_80069D04(void) {
}

void func_80069D0C(s32 dt) {
    s32 i;
    s32 left;

    for (i = 0; i < 32; i++) {
        left = D_8009F9A4[i];
        if (left > 0) {
            left -= dt;
            if (left < 5) {
                left = 0;
            }
            D_8009F9A4[i] = left;
        }
    }
}

void func_80069D58(void) {
    D_8009F840 = 1;
}

/* A text's bytes: 0x80 on, a number from 0; the others take what they need
   from the stack (9 on, one; 0x1D on, two; 0x38 on, three) and most put a
   result back. */
s32 func_80069D68(u8 *text, s32 arg1, s32 arg2, UnkStruct_8002AD58 *actor) {
    s32 *sp;
    s32 n;
    s32 a;
    s32 b;
    s32 c;
    s32 op;

    if (*text == 0) {
        return 1;
    }
    if (D_8009F840) {
        return 0;
    }
    D_800A3320[0] = n = 1;
    if (arg2 >= 0) {
        D_800A3320[1] = arg2;
        n = 2;
    }
    sp = &D_800A3320[n];
    do {
        op = *text++;
        if (op & 0x80) {
            a = op & 0x7F;
        } else {
            if (op >= 9) {
                a = *--sp;
                n--;
                if (op >= 0x1D) {
                    b = *--sp;
                    n--;
                    if (op >= 0x38) {
                        sp--;
                        n--;
                        c = *sp;
                    }
                }
            }
            switch (op) {
            case 1:
                a = *text++;
                a = ~a;
                break;
            case 2:
                a = *text++;
                a += 0x80;
                break;
            case 3:
                a = *text++;
                a = (a << 8) | *text++;
                break;
            case 4:
                a = *text++;
                a = (a << 8) | *text++;
                a = (a << 8) | *text++;
                a = (a << 8) | *text++;
                break;
            case 5:
                a = arg1;
                break;
            case 0x10:
                a = VARS->unk1[a];
                break;
            case 0x11:
                a = *VARS->unk0.unkE4[a];
                break;
            case 0x12:
                a = D_8009F9A4[a] / 5;
                break;
            case 0x13:
                a = D_8009FAD4[a];
                break;
            case 0x1D:
                VARS->unk1[a] = b;
                continue;
            case 0x1E:
                *VARS->unk0.unkE4[a] = b;
                continue;
            case 0x1F:
                D_8009F9A4[a] = b * 5;
                continue;
            case 0x20:
                D_8009FAD4[a] = b;
                continue;
            case 0x15:
                VARS->unk1[a]++;
                break;
            case 0x16:
                COUNT(a)++;
                break;
            case 0x17:
                D_8009F9A4[a] += 5;
                break;
            case 0x18:
                D_8009FAD4[a]++;
                break;
            case 0x19:
                VARS->unk1[a]--;
                break;
            case 0x1A:
                COUNT(a)--;
                break;
            case 0x1B:
                D_8009F9A4[a] -= 5;
                break;
            case 0x1C:
                D_8009FAD4[a]--;
                break;
            case 0x30:
                VARS->unk1[a] += b;
                break;
            case 0x31:
                COUNT(a) += b;
                break;
            case 0x32:
                D_8009F9A4[a] += b * 5;
                break;
            case 0x33:
                D_8009FAD4[a] += b;
                break;
            case 0x34:
                VARS->unk1[a] -= b;
                break;
            case 0x35:
                COUNT(a) -= b;
                break;
            case 0x36:
                D_8009F9A4[a] -= b * 5;
                break;
            case 0x37:
                D_8009FAD4[a] -= b;
                break;
            case 9:
                a = !a;
                break;
            case 0xA:
                a = D_800A8540[a];
                break;
            case 0xB:
                if (a >= 0) {
                    a %= 32;
                    a = D_8009F9F8[a];
                } else {
                    b = func_80019668();
                    b = SIZE_OF(b);
                    a = b % -a;
                }
                break;
            case 0xF:
                a = func_80029A60(a, actor, 1);
                break;
            case 0xE:
                a = func_80029A60(a, actor, 0);
                break;
            case 0xD:
                func_80029974(a);
                continue;
            case 0xC:
                func_800298EC(a);
                continue;
            case 0x14:
                if (a == 0) {
                case 8:
                    text += *text;
                } else {
                    text++;
                }
                continue;
            case 0x21:
                a = b == a;
                break;
            case 0x22:
                a = b != a;
                break;
            case 0x23:
                a = b > a;
                break;
            case 0x24:
                a = b >= a;
                break;
            case 0x25:
                a = b < a;
                break;
            case 0x26:
                a = b <= a;
                break;
            case 0x27:
                a = a + b;
                break;
            case 0x28:
                a = b - a;
                break;
            case 0x29:
                a = a * b;
                break;
            case 0x2A:
                a = b / a;
                break;
            case 0x2B:
                a = b % a;
                break;
            case 0x2C:
                a = b && a;
                break;
            case 0x2D:
                a = b || a;
                break;
            case 0x2E:
                if (b == 0) {
                    return a;
                }
                continue;
            case 0x2F:
                if (b == 0) {
                    a = actor->unk4(0xC, actor, a, 0);
                } else {
                    a = func_8004DE80(b, a);
                }
                break;
            case 0x38:
                if (c == 0) {
                    func_8004DA84(actor, b, a, 1);
                } else {
                    func_8004DC64(c, b, a);
                }
                continue;
            case 0x3A:
                func_8004DDF4(c, b, a);
                continue;
            case 0x39:
                func_8004DD68(c, b, a);
                continue;
            case 0x3B:
                func_8004F0F0(c, b, a);
                continue;
            case 0x3C:
                func_8006158C(c, b, a);
                continue;
            case 0x3D:
                func_80061600(c, b, a);
                continue;
            case 0x3E:
                func_800841C4(c, b, a);
                continue;
            default:
                continue;
            }
        }
        *sp++ = a;
        n++;
    } while (*text != 0);
    n--;
    return D_800A3320[n];
}

/* An arc from an actor that was hit to two others near it, each hit too. */
void func_8006A524(UnkStruct_80047088 *obj, UnkStruct_8002AD58 *from, UnkStruct_80044610 *pos,
                   UnkStruct_800607B8 *def, UnkStruct_80073F88 *arc) {
    UnkStruct_80044610 d;
    UnkStruct_8003C9FC msg;
    u8 side;
    UnkStruct_8002AD58 *actor;
    UnkStruct_80073590 *a;
    s32 left;
    s32 i;
    s32 k;

    if (from == NULL) {
        return;
    }
    side = obj->unk0.unk18;
    left = 2;
    k = (u32) func_80019668() % D_800A8F90.unk0;
    for (i = 0; i < D_800A8F90.unk0; i++) {
        actor = D_800A8F90.unk8[k];
        if (actor->unk8 > 0 && actor != from && actor->unk18 != side && !(actor->unk24 & 1)) {
            d.unk0 = actor->unk28.unk34.unk0 - from->unk28.unk34.unk0;
            d.unk4 = actor->unk28.unk34.unk4 - from->unk28.unk34.unk4;
            d.unk8 = actor->unk28.unk34.unk8 - from->unk28.unk34.unk8;
            if (SIZE_OF(d.unk0) <= 0x7FFF && SIZE_OF(d.unk4) <= 0x7FFF && SIZE_OF(d.unk8) <= 0x7FFF) {
                if (--left < 0) {
                    return;
                }
                if (arc != NULL) {
                    a = func_80073590(from, NULL, -1, 0, arc->unk48, 0);
                    func_8007377C(a, func_80073590(actor, NULL, -1, 0, arc->unk4A & 8 ? 0 : arc->unk48, 0),
                                  (s16) arc->unk36 >> 1, (s16) arc->unk38, arc->unk3B, arc->unk3C, arc->unk3D,
                                  arc->unk3E, arc->unk40, arc->unk42, arc->unk44, 0, 0, 1);
                fire:
                msg.unk0 = obj->unk0.unk14;
                msg.unk6 = 8;
                msg.unk4 = def->unk0;
                msg.unk8 = &obj->unk0;
                actor->unk4(0xE, actor, (uintptr_t) &msg, 0);
                } else {
                    a = func_80073590(from, NULL, -1, 0, 0x30, 0);
                    func_8007377C(a, func_80073590(actor, NULL, -1, 0, 0x30, 0), 6, 1, 0x7F, 0x7F, 0xFF, 0x4B0,
                                  0x7FFF, -0x1800, 0, 0, 0, 1);
                    goto fire;
                }
            }
        }
        k++;
        if (k >= D_800A8F90.unk0) {
            k = 0;
        }
    }
}

void func_8006A880(void) {
    D_8009F848 = 0;
}

void func_8006A88C(void) {
    D_8009F848 = 0;
}

void func_8006A898(UnkStruct_8006A898 *def) {
    func_800607B8(&def->unkC);
    def->unkA = (def->unkA << 12) / 218;
    def->unk8 = (def->unk8 << 12) / 218;
}

/* A weapon's tACT record (kind 0x59's loader: 3D084's func_8004D6D4). */
void func_8006A918(UnkStruct_80019C38 *entry) {
    UnkStruct_800A3340 *weapon;
    UnkStruct_80060F34 *list;
    s32 i;
    s32 n;

    if (D_8009F848 < 6) {
        n = D_8009F848++;
        D_800A3340[n].unk0 =
            *(UnkStruct_8006A918 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) + 0x10);
        func_8006A898(&D_800A3340[n].unk0.unk4);
        func_8006A898(&D_800A3340[n].unk0.unk24);
#ifdef TARGET_PC
        list = port_entry_list(entry);
#else
        list = (UnkStruct_80060F34 *) &func_80019CA0(entry->unk0, entry->unk20, 0x6152534C, entry->unk1C)->unk8;
#endif
        for (i = 0; i < 4; i++) {
            if (list->unk4[i].unk4.unk0 != 0) {
                D_800A3340[n].unk44[i] = func_80019BF0(list->unk4[i].unk0, list->unk4[i].unk4.unk0);
            } else {
                D_800A3340[n].unk44[i] = NULL;
            }
        }
    }
    FREE_ENTRY(entry);
}

UnkStruct_800A3340 *func_8006AAEC(u8 id) {
    s32 i;

    for (i = 0; i < D_8009F848; i++) {
        if (D_800A3340[i].unk0.unk0 == id) {
            return &D_800A3340[i];
        }
    }
    return NULL;
}

/* A player's weapons as a match starts, more of each with
   D_8009FA94's unk8 or unk98. */
void func_8006AB38(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *player;
    UnkStruct_800A3340 *weapon;
    s32 i;
    s32 n;
    s32 strong;

    player = obj->unkAC;
    for (i = 0; i < 3; i++) {
        weapon = func_8006AAEC(player->unk90[i]);
        n = weapon->unk0.unk4.unk2;
        strong = weapon->unk0.unk24.unk2;
        switch (obj->unkAC->unkC1 == 0 ? D_8009FA94->unk8 : D_8009FA94->unk98) {
        case 0:
            break;
        case 1:
            n += n >> 2;
            strong += strong >> 2;
            break;
        case 2:
            n += n >> 1;
            strong += strong >> 1;
            break;
        case 3:
            strong = n = 9999;
            break;
        }
        player->unk84[i] = n;
        player->unk84[3 + i] = strong;
        player->unk93[i] = weapon->unk0.unk4.unk6;
        player->unk78[i] = 0;
        if (weapon->unk0.unk4.unk1 & 4) {
            player->unkA5 = 0;
        }
        if (weapon->unk0.unk4.unk0 == 0xD) {
            func_8005D3FC(&obj->unk0, i);
        }
    }
    player->unk98 = NULL;
    player->unk6C = NULL;
    player->unk70 = NULL;
    player->unk68 = -1;
}

/* A shot of most kinds: 1 if it was. */
u8 func_8006ACB0(UnkStruct_80047088 *obj, s32 which) {
    UnkStruct_80044610 dir;
    UnkStruct_80044610 pos;
    UnkStruct_80044610 to;
    UnkStruct_8003D680 at;
    UnkStruct_8002AD58 *shot;
    UnkStruct_800471C4 *player;
    UnkStruct_800A3340 *weapon;
    UnkStruct_8006A898 *def;
    UnkStruct_8002AD58 *target;
    s32 kind;
    s32 flags;
    s32 side;
    s32 effect;
    s32 how;

    shot = NULL;
    if (D_800A8F90.unk4 - D_800A8F90.unk0 < 10) {
        return 0;
    }
    player = obj->unkAC;
    side = player->unk84[3 + which] > 0 ? player->unk84[3 + which] & 1 : player->unk84[which] & 1;
    func_80017668(&player->unk178[side], 0, &pos);
    weapon = func_8006AAEC(player->unk90[which]);
    if (which == 1) {
        player->unk174[side] = 0x84;
    }
    if (player->unk6C != NULL) {
        to = player->unk6C->unk28.unk34;
    } else {
        to.unk0 = pos.unk0 + obj->unkA0.unk0;
        to.unk4 = pos.unk4 + obj->unkA0.unk4;
        to.unk8 = pos.unk8 + obj->unkA0.unk8;
    }
    def = player->unk84[3 + which] > 0 ? &weapon->unk0.unk24 : &weapon->unk0.unk4;
    kind = def->unk0;
    func_80046C84(def->unkC.unk10[0], obj);
    if (kind == 2 && player->unk6C == NULL) {
        kind = 1;
    }
    if (kind == 9 || kind == 1 || kind == 3 || kind == 0x12 || kind == 0x13 || kind == 0x15) {
        dir.unk0 = to.unk0 - pos.unk0;
        dir.unk4 = to.unk4 - pos.unk4;
        dir.unk8 = to.unk8 - pos.unk8;
        func_8001A180(&dir);
    }
    flags = (def->unk1 & 1) << 19;
    flags |= 0x201;
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 0x12:
    case 0x13:
    case 0x15:
        if (kind == 2) {
            func_8005E2A0(&pos, &dir, def->unkC.unk6, def->unkC.unkA << 4, &to, &player->unk6C->unk78,
                          player->unk6C->unk84);
            target = player->unk6C;
            effect = 0;
        } else {
            target = kind == 3 || kind == 0x12 || kind == 0x13 || kind == 0x15 ? player->unk6C : NULL;
            effect = def->unkC.unkF;
        }
        how = 0;
        if (def->unk1 & 2) {
            how = 1;
        }
        if (def->unk1 & 8) {
            how |= 2;
        }
        shot = func_8005E47C(&def->unkC, weapon->unk44[0] != NULL ? weapon->unk44[0]->unk0 : NULL, &pos, &dir,
                             &obj->unkDC->unk0, target, flags, kind, 0xFF, 0, effect, how);
        break;
    case 8:
        shot = func_8005EE04(&def->unkC, weapon->unk44, &pos, &obj->unkDC->unk0, &dir, 0, flags);
        break;
    case 9:
        func_8005E624(def->unkC.unk6 << 4, &dir, &pos, &to, def->unkC.unkA << 4);
        shot = func_8005EE04(&def->unkC, weapon->unk44, &pos, &obj->unkDC->unk0, &dir, 1, flags);
        break;
    case 4:
    case 0x14:
        shot = func_8005E9E4(kind, &def->unkC, weapon->unk44, &pos, &obj->unkDC->unk0, player->unk6C, &to, flags,
                             def->unkC.unkF);
        break;
    case 5:
        shot = func_8005ECB8(&def->unkC, weapon->unk44, &pos, &obj->unkDC->unk0, flags);
        break;
    case 6:
        shot = func_8005EB74(&def->unkC, weapon->unk44, &pos, &obj->unkDC->unk0, player->unk6C, &to, flags);
        break;
    case 0xF:
        func_8005C048(&obj->unk0, &def->unkC);
        return 1;
    case 0x11:
        func_8005CBCC(&obj->unk0, &obj->unk0, obj->unkAC->unk6C, &player->unk178[side], 0, &def->unkC);
        return 1;
    case 0xD:
        return func_8005D690(&obj->unk0, &def->unkC, def);
    }
    if (shot != NULL && def->unk1 & 4) {
        player->unk98 = shot;
        player->unk9C = shot->unk8;
    }
    func_80017668(&obj->unkDC->unk0.unk28, side, &pos);
    if (def->unkC.unkF != 0) {
        if (shot != NULL) {
            func_800402DC(shot, def->unkC.unkF, NULL, 1, NULL);
        } else {
            at.unk10 = pos;
            at.unk44 = &player->unk178[side];
            at.unk48 = 0;
            at.unk49 = 0x64;
            func_800402DC(NULL, def->unkC.unkF, &at, 1, NULL);
        }
    }
    return 1;
}

/* A shot that is there at once (a beam, an arc): kinds 0xA, 0xB, 0xC and
   0xE. */
void func_8006B23C(UnkStruct_80047088 *obj, s32 which, s32 arg2) {
    UnkStruct_80044610 to;
    UnkStruct_80044610 out;
    UnkStruct_80044610 pos;
    UnkStruct_8003D680 at;
    UnkStruct_80044610 d;
    s32 a1[2]; /* two angles' sine and cosine */
    s32 a2[2];
    UnkStruct_8003C9FC msg;
    u8 effect;
    u8 strong;
    UnkStruct_8003CF6C *model;
    UnkStruct_800471C4 *player;
    UnkStruct_800A3340 *weapon;
    UnkStruct_8006A898 *def;
    UnkStruct_80073F88 *arc;
    UnkStruct_8002AD58 *target;
    UnkStruct_80073590 *a;
    s32 radius;
    s32 side;
    u8 show;
    u8 hit;

    player = obj->unkAC;
    target = player->unk6C;
    weapon = func_8006AAEC(player->unk90[which]);
    strong = player->unk84[3 + which] > 0;
    def = strong ? &weapon->unk0.unk24 : &weapon->unk0.unk4;
    func_80046CF0(obj, def->unkC.unk10[0]);
    side = player->unk84[3 + which] > 0 ? player->unk84[3 + which] & 1 : player->unk84[which] & 1;
    arc = NULL;
    if (def->unk0 == 0xB) {
        if (def->unkC.unkF != 0) {
            arc = (UnkStruct_80073F88 *) D_800A7040[1][def->unkC.unkF];
            if (arc != NULL && arc->unk0.unk4 != 0x58) {
                arc = NULL;
            }
        }
        model = &player->unk178[0];
        func_80017668(model, 0, &pos);
    } else {
        model = &player->unk178[side];
        func_80017668(model, 0, &pos);
    }
    effect = arc != NULL ? arc->unk0.unk15 : def->unkC.unkF;
    show = 0;
    if (target != NULL) {
        if (arc != NULL) {
            if (arc->unk0.unk1E < 4) {
                func_80017668(&target->unk28, (s8) arc->unk0.unk1E, &to);
                goto check;
            }
            radius = arc->unk34 << 4;
            if (arc->unk34 < 0) {
                radius = target->unk28.unk40 >> 1;
            }
        } else if (def->unk0 == 0xC) {
            to = target->unk28.unk34;
            goto check;
        } else {
            radius = def->unkC.unk2 != 0 ? def->unkC.unk2 : (s16) target->unk28.unk46 >> 1;
        }
        show = 1;
        func_8001846C(func_80019668() & 0xFFF, &a1[0], &a1[1]);
        func_8001846C(func_80019668() & 0xFFF, &a2[0], &a2[1]);
        a1[0] >>= 2;
        a1[1] >>= 2;
        a2[1] >>= 2;
        to.unk0 = MUL_FIXED16((a2[1] * a1[0]) >> 12, radius);
#ifdef TARGET_PC
        /* The original's product here is lost: GCC has it in lo while
           MUL_FIXED16's mult, of the line above, runs (its asm doesn't say
           that it uses lo; 8006B494 to 8006B4BC in us).  What is read is
           that one's: up and down, the beam's end hardly leaves the
           target's middle. */
        to.unk4 = MUL_FIXED16((s32) ((u32) ((a2[1] * a1[0]) >> 12) * (u32) radius) >> 12, radius);
#else
        to.unk4 = MUL_FIXED16((a2[1] * a1[1]) >> 12, radius);
#endif
        to.unk8 = MUL_FIXED16(a2[0], radius);
        d.unk0 = pos.unk0 - target->unk28.unk34.unk0;
        d.unk4 = pos.unk4 - target->unk28.unk34.unk4;
        d.unk8 = pos.unk8 - target->unk28.unk34.unk8;
        if (func_8001AB00(&d, &to) < 0) {
            to.unk0 = target->unk28.unk34.unk0 - to.unk0;
            to.unk4 = target->unk28.unk34.unk4 - to.unk4;
            to.unk8 = target->unk28.unk34.unk8 - to.unk8;
        } else {
            to.unk0 += target->unk28.unk34.unk0;
            to.unk4 += target->unk28.unk34.unk4;
            to.unk8 += target->unk28.unk34.unk8;
        }
    } else {
        to.unk0 = pos.unk0 + (((obj->unkA0.unk0 >> 4) * def->unkC.unkA) >> 8);
        to.unk4 = pos.unk4 + (((obj->unkA0.unk4 >> 4) * def->unkC.unkA) >> 8);
        to.unk8 = pos.unk8 + (((obj->unkA0.unk8 >> 4) * def->unkC.unkA) >> 8);
    }
check:
    hit = func_800684AC(&pos, &to, &out, 0, 1);
    if (hit) {
        to = out;
        show = 1;
    }
    if (def->unk0 != 0xE) {
        if (strong && def->unkC.unk2 > 0) {
            if (!hit) {
                if (target != NULL) {
                    func_800410BC(&target->unk28.unk4.unk24, (s16) def->unkC.unk0, def->unkC.unk2 << 4, &obj->unk0);
                    if ((target->unk24 & 0x200080) == 0x200000) {
                        goto send;
                    }
                } else {
                    func_800410BC(&to, (s16) def->unkC.unk0, def->unkC.unk2 << 4, &obj->unk0);
                }
            }
        } else if (!hit && target != NULL) {
        send:
            msg.unk6 = arg2;
            msg.unk4 = def->unkC.unk0;
            msg.unk0 = obj->unk0.unk14;
            msg.unk8 = &obj->unk0;
            target->unk4(0xE, target, (uintptr_t) &msg, 0);
        }
    }
    if (def->unk0 == 0xB) {
        if (arc != NULL) {
            a = func_80073500(&pos, 0, arc->unk48, 0);
            func_8007377C(a, func_80073500(&to, 0, arc->unk4A & 8 ? 0 : arc->unk48, 0), (s16) arc->unk36,
                          (s16) arc->unk38, arc->unk3B, arc->unk3C, arc->unk3D, arc->unk3E, arc->unk40, arc->unk42,
                          arc->unk44, 0, 0, 1);
        } else {
            a = func_80073500(&pos, 0, 0x18, 0);
            func_8007377C(a, func_80073500(&to, 0, 0, 0), 0x20, 1, 0x7F, 0x7F, 0xFF, 0x2AA, 0x4000, -0x3000, 0, 0, 0,
                          1);
        }
        if (strong) {
            func_8006A524(obj, hit ? NULL : target, &to, &def->unkC, arc);
        }
    } else if (def->unk0 == 0xA) {
        obj->unkAC->unk2FC = side;
    } else if (def->unk0 == 0xC) {
        if (strong) {
            func_8006F0E8(0x300, 0x30, (func_80019668() & 0x1F000) + 0x60000, D_8009F380, &pos, &to);
        } else {
            func_8006F0E8(0x200, 0x30, (func_80019668() & 0x1F000) + 0x30000, D_8009F384, &pos, &to);
        }
    } else if (def->unk0 == 0xE) {
        func_8005BDE4(&obj->unk0, &obj->unk0, target, &player->unk178[0], 0, &def->unkC);
        show = 0;
        effect = 0;
    }
    if (show) {
        at.unk10 = to;
        at.unk49 = 5;
        at.unk0 = 0x800;
        if (def->unkC.unkE != 0) {
            func_800402DC(NULL, def->unkC.unkE, &at, 1, NULL);
        }
    }
    if (effect != 0) {
        at.unk48 = 0;
        at.unk49 = 0x60;
        at.unk44 = model;
        func_800402DC(NULL, effect, &at, 1, NULL);
    }
}

void func_8006BA50(UnkStruct_80047088 *obj, s32 which) {
    UnkStruct_800471C4 *player;
    UnkStruct_800A3340 *weapon;
    UnkStruct_8006A898 *def;
    UnkStruct_8002AD58 *actor;
    UnkStruct_80019C38 *entry;
    s32 n;
    s32 kind;
    s32 key;
    u8 strong;
    u8 fired;

    fired = 1;
    if ((u32) which >= 3) {
        return;
    }
    player = obj->unkAC;
    if (which == 2 && player->unk98 != NULL) {
        if (player->unk9C != player->unk98->unk8) {
            player->unk98 = NULL;
        } else {
            key = player->unk98->unk14;
            kind = player->unk98->unk16;
            for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
                if (actor->unk8 != 0 && actor->unk14 == key && actor->unk16 == kind) {
                    switch (actor->unk16) {
                    case 7:
                        actor->unk1C = -1;
                        break;
                    case 0xF:
                        ((UnkStruct_80037708 *) actor)->unkC4 = 0;
                        break;
                    default:
                        actor->unk1C = -1;
                        break;
                    }
                }
            }
            player->unk98 = NULL;
            return;
        }
    }
    if (player->unk78[which] > 0) {
        return;
    }
    n = player->unk84[3 + which];
    strong = n > 0;
    if (!strong) {
        n = player->unk84[which];
        if (n <= 0) {
            func_80046C84(0xD, obj);
            return;
        }
    }
    if (n == 5) {
        func_80046C84(0xE, obj);
    }
    weapon = func_8006AAEC(player->unk90[which]);
    def = strong ? &weapon->unk0.unk24 : &weapon->unk0.unk4;
    switch (def->unk0) {
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xE:
        func_8006B23C(obj, which, def->unkC.unk13);
        break;
    default:
        fired = func_8006ACB0(obj, which);
        break;
    }
    if (!fired) {
        return;
    }
    if (D_8009FA8C[player->unkC1] == 0) {
        n--;
    } else {
        n ^= 1;
    }
    if (strong) {
        player->unk84[3 + which] = n;
    } else {
        player->unk84[which] = n;
    }
    if (--player->unk93[which] == 0) {
        player->unk93[which] = def->unk6;
        player->unk78[which] += def->unk8;
    } else {
        player->unk78[which] += def->unkA;
    }
    if (strong && n <= 0) {
        player->unk84[3 + which] = 0;
        player->unk93[which] = weapon->unk0.unk4.unk6;
        entry = weapon->unk44[0];
        weapon->unk44[0] = weapon->unk44[3];
        weapon->unk44[3] = entry;
    }
}

/* The most a player can have of a weapon. */
s32 func_8006BD48(UnkStruct_80047088 *obj, UnkStruct_800A3340 *weapon, u8 strong) {
    s32 n;

    if (strong) {
        n = weapon->unk0.unk24.unk4;
    } else {
        n = weapon->unk0.unk4.unk4;
    }
    switch (obj->unkAC->unkC1 == 0 ? D_8009FA94->unk8 : D_8009FA94->unk98) {
    case 0:
        break;
    case 1:
        n += n >> 2;
        break;
    case 2:
        n += n >> 1;
        break;
    case 3:
        n = 9999;
        break;
    }
    return n;
}

void func_8006BDFC(UnkStruct_80047088 *obj, s32 which) {
    UnkStruct_800471C4 *player;
    UnkStruct_800A3340 *weapon;
    UnkStruct_80019C38 *entry;

    player = obj->unkAC;
    weapon = func_8006AAEC(player->unk90[which]);
    if (player->unk84[3 + which] <= 0) {
        player->unk93[which] = weapon->unk0.unk24.unk6;
        entry = weapon->unk44[0];
        weapon->unk44[0] = weapon->unk44[3];
        weapon->unk44[3] = entry;
    }
    player->unk84[3 + which] = func_8006BD48(obj, weapon, 1);
}

/* n more for a weapon (negative: all it can have): 1 if it is full. */
s32 func_8006BE90(UnkStruct_80047088 *obj, s32 which, s32 n, s32 arg3) {
    UnkStruct_800471C4 *player;
    s32 most;

    player = obj->unkAC;
    most = func_8006BD48(obj, func_8006AAEC(player->unk90[which]), 0);
    if (player->unk84[which] < most) {
        if (n < 0 || (player->unk84[which] += n) > most) {
            player->unk84[which] = most;
        }
        return 0;
    }
    return 1;
}

/* A weapon's picture, or (-1) the frame's end. */
void func_8006BF44(s32 which, s32 bright, s32 x, s32 y) {
    UnkStruct_8009FA90 *p;
    u32 tex;
    s32 u;
    s32 v;

    if (which == -1) {
        u = 0x96;
        v = 0xBC;
    } else {
        u = 0xA6;
        v = which * 16 + 0x9C;
    }
    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)[0];
    setaddr(&p->tpage, 0);
    tex = D_800A8E80[9];
    setlen(&p->tpage, 1);
    p->tpage.code[0] = (tex & 0x9FF) | 0xE1000600;
    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)[0];
    p->sprt.code = 0x66;
    setaddr(&p->sprt, 0);
    setlen(&p->sprt, 4);
    if (bright && D_8009FAA4 & 0x40) {
        setRGB0(&p->sprt, 0xC0, 0xA0, 0xA0);
    } else {
        setRGB0(&p->sprt, 0x60, 0x60, 0x60);
    }
    p->sprt.x0 = x;
    p->sprt.y0 = y - 0x10;
    p->sprt.w = 0x10;
    p->sprt.h = 0x10;
    p->sprt.u0 = u;
    p->sprt.v0 = v;
    p->sprt.clut = tex >> 16;
}

/* Where the player's weapons are down the screen (PAL's has 20 lines more
   above). */
#if VERSION_US
#define WEAPONS_Y 224
#else
#define WEAPONS_Y 244
#endif

/* A player's weapons along the bottom: what each has left. */
void func_8006C080(UnkStruct_80047088 *obj) {
    s32 i;
    UnkStruct_800471C4 *player;
    s32 strong;

    player = obj->unkAC;
    for (i = 0; i < 3; i++) {
        func_8006AAEC(player->unk90[i]);
        strong = 0;
        if (D_8009FA8C[player->unkC1] == 0 && player->unk84[3 + i] > 0) {
            strong = 1;
            func_800491F8(player->unk84[3 + i], i * 0x29 + 0x33, WEAPONS_Y - 18, D_8009FAA4 & 0x40 ? 9 : 0xC);
        }
        func_8006BF44(i, D_8009FA8C[player->unkC1] != 0 || strong, i * 0x29 + 0x22, WEAPONS_Y);
        func_800491F8(D_8009FA8C[player->unkC1] != 0 ? player->unk84[3 + i] : player->unk84[i], i * 0x29 + 0x33,
                      WEAPONS_Y - 8, 8);
    }
    func_8006BF44(-1, D_8009FA8C[player->unkC1], 0xC, WEAPONS_Y);
    if (D_8009F9EC != NULL) {
        func_8006BF44(-1, 0, 0x124, WEAPONS_Y);
    }
}

/* The nearest actor of another side that `actor` faces, but `not`. */
UnkStruct_8002AD58 *func_8006C224(UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *not, s32 range, s32 cosmin) {
    UnkStruct_8002AD58 *best;
    UnkStruct_8002AD58 *other;
    s32 nearest;
    s32 dist;
    s32 i;

    nearest = range;
    best = NULL;
    for (i = 0; i < D_800A8F90.unk0; i++) {
        other = D_800A8F90.unk8[i];
        if (other->unk18 != actor->unk18 && other->unk8 > 0 && other != not && other != actor
            && !(other->unk24 & 0x20005)) {
            dist = func_8004E5F0(actor, other, range, cosmin);
            if (dist >= 0 && dist < nearest) {
                best = other;
                nearest = dist;
            }
        }
    }
    return best;
}

/* What the player aims at; `next`, another than now. */
void func_8006C34C(UnkStruct_80047088 *obj, u8 next) {
    UnkStruct_800471C4 *player;
    UnkStruct_8002AD58 *found;

    player = obj->unkAC;
    if (!next || player->unk6C == NULL) {
        player->unk70 = player->unk6C;
    }
    found = func_8006C224(&obj->unk0, player->unk70, 0x18000, 0xF9EE);
    if (found != NULL) {
        player->unk6C = found;
        player->unk68 = found->unk8;
        if (next) {
            player->unk70 = NULL;
        }
    }
}

void func_8006C3E0(UnkStruct_80047088 *obj, s32 dt) {
    UnkStruct_800471C4 *player;
    s32 i;

    player = obj->unkAC;
    for (i = 0; i < 3; i++) {
        if (player->unk78[i] > 0) {
            player->unk78[i] -= dt;
            if (player->unk78[i] < 0) {
                player->unk78[i] = 0;
            }
        }
    }
    if (player->unk6C != NULL) {
        if (player->unk6C->unk24 & 0x20001 || player->unk6C->unk8 != player->unk68
            || func_8004E5F0(&obj->unk0, player->unk6C, 0x18000, 0xE804) < 0) {
            player->unk6C = NULL;
        }
    }
}

void func_8006C488(UnkStruct_80047088 *obj) {
    func_80046CF0(obj, obj->unkAC->unk84[3] > 0 ? 0x33 : 0x32);
}
