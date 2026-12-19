#include "common.h"
#include "356F8.h"
#include "119FC.h"
#include "14FA8.h"
#include "4214.h"
#include "A874.h"

/* .sdata */
s32 D_8009F32C = 0; /* how many of D_800A10C0 are held */
s32 D_8009F330 = 0; /* func_800451F8: 0 to 0x7F */
s32 D_8009F334 = 0; /* func_80045238: 0 to 0x7F */
s32 D_8009F338 = 0; /* func_80045294: 0 to 0x7F */
s32 D_8009F33C = 1; /* the next voice's serial */
u8 D_8009F340 = 0; /* 0: no sound starts (func_80044FEC) */
s32 D_8009F344 = 0; /* D_8009FA2C when func_800462D0 last ran */

/* .sbss and .bss (commons: the asm's .sbss and .bss pieces place them) */
s32 D_8009F720; /* how many of D_800A1160 are in use */
UnkStruct_800A1160 *D_8009F724; /* the free ones */
UnkStruct_800A1160 *D_8009F728; /* the first in use */
UnkStruct_800A1160 *D_8009F72C; /* the last in use */
s32 D_8009F730; /* func_800451B4 */
s32 D_8009F734; /* func_800451EC: 1 one listener, 2 two */
u8 D_8009F738; /* 1: voices at half volume (func_800452D4) */
u8 D_8009F739;
UnkStruct_800AACC8 *D_8009F73C; /* the free voices */
s32 D_8009F740; /* how many */
UnkStruct_800AACC8 *D_8009F744; /* the voices of kind 1 (and others) */
s32 D_8009F748;
UnkStruct_800AACC8 *D_8009F74C; /* of kind 0 */
s32 D_8009F750;
UnkStruct_800AACC8 *D_8009F754; /* of kind 2 */
s32 D_8009F758;
u8 D_8009F75C; /* how many of D_800A7938 func_80047344 filled */
UnkStruct_8004749C D_800A10C0[4];
UnkStruct_800A10E0 D_800A10E0[2][3];
UnkStruct_800A1160 D_800A1160[30];
UnkStruct_800A1160 *D_800A1780[30];
UnkStruct_800A1800 D_800A1800;
UnkStruct_800A1810 D_800A1810[2];
u8 D_800A1830[0x46]; /* ids below 0x46: banks */
u8 D_800A1880[0x46];
u8 D_800A18D0[0x3C]; /* ids 0x46 to 0x81 */
UnkStruct_800A1920 D_800A1920[2];
UnkStruct_800A7938 D_800A7938[0x6E];
UnkStruct_800AACC8 D_800AACC8[24];

void func_80044EF8(void) {
    s32 i;
    u8 *a;
    u8 *b;
    u8 ff;

    a = D_800A1830;
    b = D_800A1880;
    i = 0;
    do {
        i++;
        *a++ = 0xFF;
        *b++ = 0xFF;
    } while (i < 0x46);
    a = D_800A18D0;
    ff = 0xFF;
    for (i = 0x3B; i >= 0; i--) {
        *a++ = ff;
    }
    D_8009F75C = 0;
    for (i = 0; i < 0x6E; i++) {
        func_80045504(i);
    }
}

void func_80044F8C(void) {
    func_800451B4(1);
    func_800451EC(0);
    func_800451F8(0x40);
    func_80045238(0x40);
    func_80045294(0x40);
    func_800453B8();
    D_800A1800.unk0 = -1;
    D_8009F739 = 0;
    D_8009F340 = 1;
}

void func_80044FEC(void) {
    D_8009F340 = 0;
}

void func_80044FF8(s32 arg0, UnkStruct_80044FF8 *arg1) {
    D_800A1800.unk0 = arg0;
    if (arg0 != -1) {
        D_800A1800.unk4 = arg1;
        D_800A1800.unk8 = arg1->unk8;
    }
}

u8 func_80045028(s32 arg0) {
    if (D_800A1800.unk0 != -1) {
        if (arg0 == D_800A1800.unk0) {
            return 1;
        }
    }
    return 0;
}

s8 func_80045050(void) {
    s32 v;

    v = func_800452C8();
    if (v != 0) {
        v += v >> 1;
        if (v >= 0x80) {
            v = 0x7F;
        }
        func_800452D4();
    }
    return v;
}

u8 func_800450A4(s32 arg0, UnkStruct_800458E8 *arg1) {
    UnkStruct_80044FF8 *p;
    s32 v;

    p = func_80045164(arg0);
    if (p != NULL) {
        if (func_800458E8(p->unk50, p->unk58, arg1, NULL) != 0) {
            func_800460D4(arg1);
            v = arg1->unk0;
            v += (arg1->unk0 >> 1) + (arg1->unk0 >> 2);
            if (D_8009F738 != 0) {
                if (v >= 0x40) {
                    v = 0x3F;
                }
            } else if (v >= 0x80) {
                v = 0x7F;
            }
            arg1->unk0 = v;
        } else {
            arg1->unk0 = 0;
            arg1->unk1 = 0x40;
        }
    }
    return p != NULL;
}

UnkStruct_80044FF8 *func_80045164(s32 arg0) {
    if (func_80045028(arg0) && D_800A1800.unk4->unk8 == D_800A1800.unk8) {
        return D_800A1800.unk4;
    }
    return NULL;
}

void func_800451B4(s32 arg0) {
    D_8009F730 = arg0 != 0;
    func_80024730(D_8009F334);
}

s32 func_800451E0(void) {
    return D_8009F730;
}

void func_800451EC(s32 arg0) {
    D_8009F734 = arg0;
}

void func_800451F8(s32 arg0) {
    if (arg0 >= 0) {
        if (arg0 < 0x80) {
            D_8009F330 = arg0;
        } else {
            D_8009F330 = 0x7F;
        }
    } else {
        D_8009F330 = 0;
    }
}

s32 func_8004522C(void) {
    return D_8009F330;
}

void func_80045238(s32 arg0) {
    if (arg0 >= 0) {
        if (arg0 < 0x80) {
            D_8009F334 = arg0;
        } else {
            D_8009F334 = 0x7F;
        }
    } else {
        D_8009F334 = 0;
    }
    func_80024730(D_8009F334);
}

s32 func_80045288(void) {
    return D_8009F334;
}

void func_80045294(s32 arg0) {
    if (arg0 >= 0) {
        if (arg0 < 0x80) {
            D_8009F338 = arg0;
        } else {
            D_8009F338 = 0x7F;
        }
    } else {
        D_8009F338 = 0;
    }
}

s32 func_800452C8(void) {
    return D_8009F338;
}

void func_800452D4(void) {
    D_8009F738 = 1;
    func_8004530C(D_8009F74C);
    func_8004530C(D_8009F754);
}

void func_8004530C(UnkStruct_800AACC8 *voice) {
    while (voice != NULL) {
        if (voice->unk5 != -1) {
            func_80047800(voice, voice->unk6, voice->unk5, voice->unk7);
        }
        voice = voice->unk1C;
    }
}

void func_80045370(void) {
    if (D_8009F738 != 0) {
        D_8009F738 = 0;
        func_8004530C(D_8009F744);
        func_8004530C(D_8009F74C);
        func_8004530C(D_8009F754);
    }
}

void func_800453B8(void) {
    u32 i;
    UnkStruct_800AACC8 *voice;
    UnkStruct_800A10E0 *e;
    UnkStruct_800A1810 *s;

    D_8009F73C = D_800AACC8;
    voice = D_800AACC8;
    D_8009F740 = 24;
    D_8009F744 = NULL;
    D_8009F748 = 0;
    D_8009F74C = NULL;
    D_8009F750 = 0;
    D_8009F754 = NULL;
    D_8009F758 = 0;
    for (i = 0; i < 24; i++) {
        voice->unkD = i;
        voice->unk1C = voice + 1;
        voice->unk10 = 0;
        voice++;
    }
    voice[-1].unk1C = NULL;
    func_80044EF8();
    func_8004582C();
    e = D_800A10E0[0];
    for (i = 0; i < 6; i++, e++) {
        e->unk0 = 0;
    }
    D_8009F32C = 0;
    for (i = 0, s = D_800A1810; i < 2; i++, s++) {
        s->unk8 = func_80046AD8();
        s->unk0 = 0;
    }
    D_8009F738 = 0;
}

s32 func_80045494(s32 id, u8 *table, s32 count) {
    s32 base;
    s32 i;

    if (id >= 0x46) {
        table = D_800A18D0;
        count = 0x82;
        base = -0x46;
    } else {
        base = 0;
    }
    i = id + base;
    if (id > 0 && id < count) {
        id = table[i];
        if (D_800A7938[id].unk10 != 0) {
            goto end;
        }
    }
    id = 0xFF;
end:
    return id;
}

void func_80045504(s32 index) {
    UnkStruct_800A7938 *bank;

    bank = &D_800A7938[index];
    bank->unk13 = 1;
    bank->unk10 = 0;
    bank->unk15 = 0;
    bank->unk11 = 0;
    bank->unk12 = 0;
    bank->unk14 = 0;
    bank->unk16 = 0xFF;
    bank->unk18 = NULL;
}

void func_80045548(UnkStruct_800A1160 *arg0) {
    if (arg0->unk30 != NULL) {
        arg0->unk30->unk2C = arg0->unk2C;
    } else {
        D_8009F728 = arg0->unk2C;
    }
    if (arg0->unk2C != NULL) {
        arg0->unk2C->unk30 = arg0->unk30;
    } else {
        D_8009F72C = arg0->unk30;
    }
    arg0->unk2C = D_8009F724;
    D_8009F724 = arg0;
    if (D_8009F720 != 0) {
        D_8009F720--;
    } else {
        func_8004582C();
    }
}

void func_800455DC(UnkStruct_800A1160 *arg0) {
    UnkStruct_800A1160 *prev;
    UnkStruct_800A1160 *next;

    next = NULL;
    if (arg0->unk4 == 0) {
        prev = D_8009F72C;
        arg0->unk30 = prev;
    } else {
        prev = NULL;
        for (next = D_8009F728; next != NULL; next = next->unk2C) {
            if (next->unk4 < arg0->unk4) {
                break;
            }
            prev = next;
        }
        arg0->unk30 = prev;
    }
    arg0->unk2C = next;
    if (prev != NULL) {
        prev->unk2C = arg0;
    } else {
        D_8009F728 = arg0;
    }
    if (next != NULL) {
        next->unk30 = arg0;
    } else {
        D_8009F72C = arg0;
    }
    D_8009F720++;
}

s32 func_80045678(s32 id, s32 arg1, s32 x, s32 z) {
    UnkStruct_800A1160 *p;
    s32 index;
    s32 bank;

    index = -1;
    bank = func_80045494(id, D_800A1830, 0x47);
    if (bank != 0xFF && D_8009F720 < 30) {
        p = D_8009F724;
        p->unk0 = arg1;
        p->unk28 = NULL;
        p->unk8 = bank;
        p->unkC = x;
        p->unk10 = z;
        p->unk4 = 0;
        D_8009F724 = p->unk2C;
        index = p->unkA;
        func_800455DC(p);
    }
    return index;
}

void func_8004572C(s32 arg0, s32 x, s32 z, s32 arg3, s32 index) {
    UnkStruct_800A1160 *p;

    if (index >= 0) {
        p = &D_800A1160[index];
        p->unkC = x;
        p->unk10 = z;
    }
}

u8 func_80045768(s32 arg0, s32 index) {
    u8 ret;

    ret = 0;
    if (index >= 0 && D_800A1160[index].unk0 != -1) {
        ret = D_800A1160[index].unk4 != 0;
    }
    return ret;
}

void func_800457B8(s32 arg0, s32 index) {
    UnkStruct_800A1160 *p;

    if (index < 0) {
        return;
    }
    p = &D_800A1160[index];
    if (p->unk0 == -1) {
        return;
    }
    p->unk0 = -1;
    if (p->unk28 != NULL) {
        func_80046698(p->unk28);
    }
    func_80045548(p);
}

void func_8004582C(void) {
    UnkStruct_800A1160 *p;
    s32 i;

    p = D_800A1160;
    for (i = 0; i < 30; i++) {
        p->unk0 = -1;
        p->unkA = i;
        p->unk2C = p + 1;
        p++;
    }
    p[-1].unk2C = NULL;
    D_8009F720 = 0;
    D_8009F724 = D_800A1160;
    D_8009F728 = NULL;
    D_8009F72C = NULL;
}

void func_80045884(s32 *pos, s32 arg1, s32 angle, s32 index) {
    s32 i;
    s32 *dst;

    for (i = 0, dst = D_800A1920[index].unk0; i < 3; i++) {
        *dst++ = *pos++;
    }
    angle = (angle + 0x1000) % 0x1000;
    D_800A1920[index].unkC = angle;
}

INCLUDE_ASM("asm/nonmatchings/356F8", func_800458E8);

INCLUDE_ASM("asm/nonmatchings/356F8", func_800460D4);

INCLUDE_ASM("asm/nonmatchings/356F8", func_800462D0);

UnkStruct_800AACC8 *func_8004665C(void) {
    UnkStruct_800AACC8 *voice;

    if (D_8009F740 != 0) {
        D_8009F740--;
        voice = D_8009F73C;
        D_8009F73C = voice->unk1C;
    } else {
        voice = NULL;
    }
    return voice;
}

void func_80046698(UnkStruct_800AACC8 *voice) {
    if (voice->unk10 == 0) {
        return;
    }
    voice->unk10 = 0;
    func_800243F8(voice);
    if (voice->unk20 != NULL) {
        voice->unk20->unk1C = voice->unk1C;
    } else {
        switch (voice->unkC) {
            case 0:
                D_8009F74C = voice->unk1C;
                break;
            case 2:
                D_8009F754 = voice->unk1C;
                break;
            default:
                D_8009F744 = voice->unk1C;
                break;
        }
    }
    if (voice->unk1C != NULL) {
        voice->unk1C->unk20 = voice->unk20;
    }
    voice->unk1C = D_8009F73C;
    D_8009F73C = voice;
    switch (voice->unkC) {
        case 0:
            D_8009F750--;
            break;
        case 2:
            D_8009F758--;
            break;
        default:
            D_8009F748--;
            break;
    }
    D_8009F740++;
    if (voice->unk0 != 0xFF) {
        func_80046804(voice);
    }
    if (voice->unk18 != NULL) {
        voice->unk18->unk28 = NULL;
    }
}

void func_80046804(UnkStruct_800AACC8 *voice) {
    UnkStruct_800A7938 *bank;

    bank = &D_800A7938[voice->unk0];
    if (voice->unk28 != NULL) {
        voice->unk28->unk24 = voice->unk24;
    } else {
        bank->unk18 = voice->unk24;
    }
    if (voice->unk24 != NULL) {
        voice->unk24->unk28 = voice->unk28;
    }
    bank->unk12--;
}

void func_80046870(UnkStruct_800AACC8 *voice) {
    UnkStruct_800AACC8 *prev;
    UnkStruct_800AACC8 *next;

    switch (voice->unkC) {
        case 0:
            if (D_8009F74C != NULL) {
                D_8009F74C->unk20 = voice;
            }
            voice->unk20 = NULL;
            voice->unk1C = D_8009F74C;
            D_8009F74C = voice;
            D_8009F750++;
            break;
        case 2:
            if (D_8009F754 != NULL) {
                D_8009F754->unk20 = voice;
            }
            voice->unk20 = NULL;
            voice->unk1C = D_8009F754;
            D_8009F754 = voice;
            D_8009F758++;
            break;
        default:
            prev = NULL;
            for (next = D_8009F744; next != NULL; next = next->unk1C) {
                if (voice->unk8 < next->unk8) {
                    break;
                }
                prev = next;
            }
            voice->unk20 = prev;
            voice->unk1C = next;
            if (prev != NULL) {
                prev->unk1C = voice;
            } else {
                D_8009F744 = voice;
            }
            if (next != NULL) {
                next->unk20 = voice;
            }
            D_8009F748++;
            break;
    }
    if (voice->unk0 != 0xFF) {
        func_800469A0(voice);
    }
}

void func_800469A0(UnkStruct_800AACC8 *voice) {
    UnkStruct_800A7938 *bank;
    UnkStruct_800AACC8 *prev;
    UnkStruct_800AACC8 *next;

    bank = &D_800A7938[voice->unk0];
    prev = NULL;
    for (next = bank->unk18; next != NULL; next = next->unk24) {
        if (voice->unk8 < next->unk8) {
            break;
        }
        prev = next;
    }
    voice->unk28 = prev;
    voice->unk24 = next;
    if (prev != NULL) {
        prev->unk24 = voice;
    } else {
        bank->unk18 = voice;
    }
    if (next != NULL) {
        next->unk28 = voice;
    }
    bank->unk12++;
}

void func_80046A34(UnkStruct_800AACC8 *voice) {
    if (voice != NULL) {
        func_80046698(voice);
    }
}

UnkStruct_800AACC8 *func_80046A58(s32 arg0, s32 arg1, s32 arg2, s32 id) {
    UnkStruct_800AACC8 *voice;
    s32 bank;

    voice = NULL;
    bank = func_80045494(id, D_800A1830, 0x47);
    if (bank != 0xFF) {
        voice = func_80046B04(arg0, arg1, arg2, bank);
    }
    return voice;
}

UnkStruct_800AACC8 *func_80046AD8(void) {
    return func_80046B04(0x7F, 0xA, 2, 0xFF);
}

UnkStruct_800AACC8 *func_80046B04(s32 arg0, s32 arg1, s32 arg2, s32 bank) {
    UnkStruct_800AACC8 *voice;
    UnkStruct_800AACC8 *other;
    UnkStruct_800A7938 *b;
    s32 order;

    voice = NULL;
    order = arg0 + arg1 * 16;
    b = &D_800A7938[bank];
    if (bank == 0xFF || b->unk12 < b->unk14) {
        voice = func_8004665C();
        if (voice == NULL) {
            other = D_8009F744;
            if (other != NULL && other->unk8 < order) {
                func_80046698(other);
                voice = func_8004665C();
            }
        }
    } else {
        other = b->unk18;
        if (other != NULL && other->unk8 < order && (other->unkC == 1 || other->unk18 != NULL)) {
            func_80046698(other);
            voice = func_8004665C();
        }
    }
    if (voice != NULL) {
        voice->unk0 = bank;
        voice->unk4 = arg0;
        voice->unkC = arg2;
        voice->unk18 = NULL;
        voice->unk8 = order;
        if (arg2 == 1) {
            voice->unk8 = order + 100;
        }
        voice->unk10 = D_8009F33C;
        voice->unk5 = -1;
        D_8009F33C++;
        if (D_8009F33C == 0) {
            D_8009F33C = 1;
        }
        voice->unk14 = NULL;
        func_80046870(voice);
    }
    return voice;
}

UnkStruct_800AACC8 *func_80046C84(s32 id, UnkStruct_80047088 *obj) {
    UnkStruct_800AACC8 *voice;
    s32 bank;

    voice = NULL;
    bank = func_80045494(id, D_800A1880, 0x45);
    if (bank != 0xFF) {
        voice = func_80046F9C(0, 0, bank, obj, 1);
    }
    return voice;
}

INCLUDE_ASM("asm/nonmatchings/356F8", func_80046CF0);

UnkStruct_800AACC8 *func_80046E88(s32 id, s32 x, s32 z, s32 arg3, UnkStruct_800AACC8 *voice, UnkStruct_80047088 *obj) {
    UnkStruct_800AACC8 *new;
    UnkStruct_800A7938 *b;
    s32 bank;
    UnkStruct_800458E8 sp18;

    new = NULL;
    bank = func_80045494(id, D_800A1830, 0x47);
    if (bank != 0xFF) {
        b = &D_800A7938[bank];
        if (func_800458E8(x, z, &sp18, obj) != 0) {
            if (voice == NULL) {
                voice = new = func_80046B04(sp18.unk0, b->unk13, 0, bank);
            }
            if (voice != NULL) {
                func_800460D4(&sp18);
                if (!func_8004772C(b, voice, sp18.unk1, sp18.unk0, arg3)) {
                    if (new != NULL) {
                        func_80046698(new);
                    }
                    new = NULL;
                }
            }
        }
    }
    return new;
}

UnkStruct_800AACC8 *func_80046F9C(s32 x, s32 z, u32 bank, UnkStruct_80047088 *obj, s8 arg4) {
    UnkStruct_800A7938 *b;
    UnkStruct_800AACC8 *voice;
    UnkStruct_800458E8 sp18;

    voice = NULL;
    if (D_8009F340 != 0 && bank < 0x6E) {
        b = &D_800A7938[bank];
        if (b->unk10 != 0 && func_800458E8(x, z, &sp18, obj) != 0) {
            voice = func_80046B04(sp18.unk0, b->unk13, arg4, bank);
            if (voice != NULL) {
                func_800460D4(&sp18);
                if (!func_8004772C(b, voice, sp18.unk1, sp18.unk0, -1)) {
                    func_80046698(voice);
                    voice = NULL;
                }
            }
        }
    }
    return voice;
}

void func_80047088(s32 arg0, UnkStruct_80047088 *obj) {
    UnkStruct_800A1810 *s;
    UnkStruct_800AACC8 *voice;
    s32 n;

    if (!(arg0 & 0x20)) {
        return;
    }
    s = &D_800A1810[obj->unkAC->unkC1];
    n = arg0 & 7;
    if (s->unk0 != 0) {
        if (n == s->unk4) {
            voice = func_80046C84(n | 0x38, obj);
            if (voice != NULL) {
                voice->unk8 -= 100;
            }
        } else {
            func_80046C84(s->unk4 + 0x32, obj);
            func_800243F8(s->unk8);
            s->unk0 = 0;
        }
    }
    if (n != 7 && s->unk0 == 0) {
        s->unk4 = n;
        if (n != 6) {
            func_80046E88(n + 0x22, 0, 0, -1, s->unk8, obj);
            s->unk0 = 1;
        } else {
            voice = func_80046C84(0x3D, obj);
            if (voice != NULL) {
                voice->unk8 -= 100;
            }
        }
    }
}

void func_800471C4(s32 arg0, UnkStruct_80047088 *obj) {
    UnkStruct_800A1810 *s;

    s = &D_800A1810[obj->unkAC->unkC1];
    if (arg0 == s->unk4) {
        return;
    }
    if (s->unk0 != 0) {
        func_800243F8(s->unk8);
        s->unk0 = 0;
    }
    s->unk4 = arg0;
    if (arg0 == 0xFF) {
        return;
    }
    func_80046E88(arg0, 0, 0, -1, s->unk8, obj);
    s->unk0 = 1;
}

void func_80047284(s32 id, s32 x, s32 z) {
    s32 bank;

    bank = func_80045494(id, D_800A1880, 0x45);
    if (bank != 0xFF) {
        func_80046F9C(x, z, bank, NULL, 1);
    }
}

s32 func_800472E8(s32 key) {
    s32 i;

    for (i = 0; i < 0x6E; i++) {
        if (D_800A7938[i].unk14 == 0) {
            i = -1;
            break;
        }
        if (D_800A7938[i].unk16 == key) {
            break;
        }
    }
    if (i == 0x6E) {
        i = -1;
    }
    return i;
}

INCLUDE_ASM("asm/nonmatchings/356F8", func_80047344);

void func_8004749C(UnkStruct_8004749C *arg0, UnkStruct_800AACC8 *voice) {
    if (voice != NULL && arg0 != NULL) {
        arg0->unk0 = voice;
        arg0->unk4 = voice->unk10;
    }
}

u8 func_800474C4(UnkStruct_8004749C *arg0) {
    u8 ret;

    ret = 0;
    if (arg0->unk0 != NULL) {
        ret = arg0->unk0->unk10 == arg0->unk4;
    }
    return ret;
}

u8 func_800474F0(UnkStruct_8004749C *arg0) {
    u8 ret;

    ret = 0;
    if (arg0 != NULL && arg0->unk0 != NULL && arg0->unk0->unk10 == arg0->unk4) {
        func_80046A34(arg0->unk0);
        arg0->unk0 = NULL;
        ret = 1;
    }
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/356F8", func_80047554);

void func_80047690(u8 arg0) {
    if (arg0) {
        D_8009F739 = 1;
        func_8002A16C(1);
    } else {
        func_80047554(NULL);
    }
}

void func_800476D0(void) {
    UnkStruct_800AACC8 *voice;

    voice = NULL;
    if (func_80024170() && !func_80029BC0()) {
        voice = func_80024188();
    }
    func_80047554(voice);
}

u8 func_8004772C(UnkStruct_800A7938 *bank, UnkStruct_800AACC8 *voice, s32 arg2, s32 arg3, s32 arg4) {
    u8 ret;

    if (bank->unk10 != 0) {
        if (++bank->unk11 >= bank->unk10) {
            bank->unk11 = 0;
        }
        voice->unk14 = &bank->unk0[bank->unk11];
        func_800477D8(voice, arg2, arg3, arg4);
        ret = func_80024358(bank, voice, voice->unk6, voice->unk4, voice->unk7);
    } else {
        ret = 0;
    }
    return ret;
}

void func_800477D8(UnkStruct_800AACC8 *voice, s32 arg1, s32 arg2, s32 arg3) {
    voice->unk5 = arg2;
    if (D_8009F738 != 0) {
        arg2 >>= 1;
    }
    voice->unk4 = arg2;
    voice->unk6 = arg1;
    voice->unk7 = arg3;
}

void func_80047800(UnkStruct_800AACC8 *voice, s32 arg1, s32 arg2, s32 arg3) {
    func_800477D8(voice, arg1, arg2, arg3);
    func_800243C4(voice, voice->unk6, voice->unk4, voice->unk7);
}
