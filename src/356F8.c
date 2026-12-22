#include "common.h"
#include "356F8.h"
#include "119FC.h"
#include "13B14.h"
#include "190BC.h"
#include "4214.h"
#include "A874.h"
#ifdef TARGET_PC
#include "port_match.h"
#include "wide.h"
#endif

/* x, between lo and hi (each argument evaluated more than once, which
   func_800460D4's code repeats) */
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

/* The larger of a and b, without a branch (each argument evaluated more
   than once, which func_800458E8's code repeats). */
#define MAX(a, b) ((a) - ((((a) - (b)) >> 31) & ((a) - (b))))

/* D_8009F330 at distance d from a listener: all of it at 0, none from
   0x20000 on (func_800458E8). */
#define VOLUME(d) CLAMP((s32) D_8009F330 - ((CLAMP(d, 0, 0x20000) * (s32) D_8009F330) >> 17), 0, (s32) D_8009F330)

/* The sounds with a place, of which the nearest 8 are heard. */
#ifdef TARGET_PC
#define MORE_SOUNDS 120 /* (an actor has its sound's index in an s8) */
static UnkStruct_800A1160 more_sounds[MORE_SOUNDS];
static UnkStruct_800A1160 *more_sound_list[MORE_SOUNDS];
#define SOUNDS LIMIT(D_800A1160, more_sounds)
#define SOUND_LIST LIMIT(D_800A1780, more_sound_list)
#else
#define SOUNDS D_800A1160
#define SOUND_LIST D_800A1780
#endif

/* .sdata */
s32 D_8009F32C = 0; /* how many of D_800A10C0 are held */
u32 D_8009F330 = 0; /* func_800451F8: 0 to 0x7F; unsigned, func_800458E8 casts it for its arithmetic */
s32 D_8009F334 = 0; /* func_80045238: 0 to 0x7F */
s32 D_8009F338 = 0; /* func_80045294: 0 to 0x7F */
s32 D_8009F33C = 1; /* the next voice's serial */
u8 D_8009F340 = 0; /* 0: no sound starts (func_80044FEC) */
s32 D_8009F344 = 0; /* D_8009FA2C when func_800462D0 last ran */

/* .sbss */
static s32 D_8009F720; /* how many of D_800A1160 are in use */
static UnkStruct_800A1160 *D_8009F724; /* the free ones */
static UnkStruct_800A1160 *D_8009F728; /* the first in use */
static UnkStruct_800A1160 *D_8009F72C; /* the last in use */
static s32 D_8009F730; /* func_800451B4 */
static s32 D_8009F734; /* func_800451EC: 1 one listener, 2 two */
static u8 D_8009F738; /* 1: voices at half volume (func_800452D4) */
static u8 D_8009F739;
static UnkStruct_800AACC8 *D_8009F73C; /* the free voices */
static s32 D_8009F740; /* how many */
static UnkStruct_800AACC8 *D_8009F744; /* the voices of kind 1 (and others) */
static s32 D_8009F748;
static UnkStruct_800AACC8 *D_8009F74C; /* of kind 0 */
static s32 D_8009F750;
static UnkStruct_800AACC8 *D_8009F754; /* of kind 2 */
static s32 D_8009F758;
static u8 D_8009F75C; /* how many of D_800A7938 func_80047344 filled */

/* .bss */
static UnkStruct_8004749C D_800A10C0[4];
static UnkStruct_800A10E0 D_800A10E0[2][3];
static UnkStruct_800A1160 D_800A1160[30];
static UnkStruct_800A1160 *D_800A1780[30];
static UnkStruct_800A1800 D_800A1800;
static UnkStruct_800A1810 D_800A1810[2];
static u8 D_800A1830[0x46]; /* ids below 0x46: their banks */
static u8 D_800A1880[0x46];
static u8 D_800A18D0[0x46]; /* ids 0x46 to 0x81 (0x3C of it; from its place 0x41 to 0x50 bytes) */
static UnkStruct_800A1920 D_800A1920[2];

/* Commons */
UnkStruct_800A7938 D_800A7938[0x6E];
UnkStruct_800AACC8 D_800AACC8[24];

#ifdef TARGET_PC
/* Where `voice`'s sound is, for the port's --view (with two listeners). */
void port_ear_at(UnkStruct_800AACC8 *voice, s32 x, s32 z, UnkStruct_80047088 *obj) {
    if (D_8009F734 == 2) {
        port_ear(voice->unkD, x, z, obj != NULL ? obj->unkAC->unkC1 : -1, D_800A1920, D_8009F330, D_8009F730);
    } else {
        port_ear_none(voice->unkD);
    }
}
#else
#define port_ear_at(voice, x, z, obj)
#endif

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

void func_80044FF8(s32 arg0, UnkStruct_8002AD58 *arg1) {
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

    v = port_match_shared(func_800452C8());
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
    UnkStruct_8002AD58 *p;
    s32 v;

    p = func_80045164(arg0);
    if (p != NULL) {
        if (func_800458E8(p->unk28.unk4.unk24.unk0, p->unk28.unk4.unk24.unk8, arg1, NULL) != 0) {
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

UnkStruct_8002AD58 *func_80045164(s32 arg0) {
    if (func_80045028(arg0) && D_800A1800.unk4->unk8 == D_800A1800.unk8) {
        return D_800A1800.unk4;
    }
    return NULL;
}

void func_800451B4(s32 arg0) {
    if (port_match_set(PORT_STEREO, arg0)) {
        func_80024730(D_8009F334);
        return;
    }
    D_8009F730 = arg0 != 0;
    func_80024730(D_8009F334);
}

s32 func_800451E0(void) {
    return port_match_get(PORT_STEREO, D_8009F730);
}

void func_800451EC(s32 arg0) {
    D_8009F734 = arg0;
}

void func_800451F8(s32 arg0) {
    if (port_match_set(PORT_SOUNDS, arg0)) {
        return;
    }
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
    return port_match_get(PORT_SOUNDS, D_8009F330);
}

void func_80045238(s32 arg0) {
    if (port_match_set(PORT_MUSIC, arg0)) {
        func_80024730(D_8009F334);
        return;
    }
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
    return port_match_get(PORT_MUSIC, D_8009F334);
}

void func_80045294(s32 arg0) {
    if (port_match_set(PORT_VOICES, arg0)) {
        return;
    }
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
    return port_match_get(PORT_VOICES, D_8009F338);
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
#ifdef TARGET_PC
        if (id == 0xFF) { /* (no bank; the PlayStation reads past them, and says 0xFF too) */
            goto end;
        }
#endif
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

s32 func_80045678(s32 id, s32 arg1, s32 x, s32 z, s32 arg4) {
    UnkStruct_800A1160 *p;
    s32 index;
    s32 bank;

    index = -1;
    bank = func_80045494(id, D_800A1830, 0x47);
    if (bank != 0xFF && D_8009F720 < LIMIT(30, MORE_SOUNDS)) {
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
        p = &SOUNDS[index];
        p->unkC = x;
        p->unk10 = z;
    }
}

u8 func_80045768(s32 arg0, s32 index) {
    u8 ret;

    ret = 0;
    if (index >= 0 && SOUNDS[index].unk0 != -1) {
        ret = SOUNDS[index].unk4 != 0;
    }
    return ret;
}

void func_800457B8(s32 arg0, s32 index) {
    UnkStruct_800A1160 *p;

    if (index < 0) {
        return;
    }
    p = &SOUNDS[index];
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

    p = SOUNDS;
    for (i = 0; i < LIMIT(30, MORE_SOUNDS); i++) {
        p->unk0 = -1;
        p->unkA = i;
        p->unk2C = p + 1;
        p++;
    }
    p[-1].unk2C = NULL;
    D_8009F720 = 0;
    D_8009F724 = SOUNDS;
    D_8009F728 = NULL;
    D_8009F72C = NULL;
}

void func_80045884(s32 *pos, UnkStruct_80044610 *arg1, s32 angle, s32 index) {
    s32 i;
    s32 *dst;

    for (i = 0, dst = D_800A1920[index].unk0; i < 3; i++) {
        *dst++ = *pos++;
    }
    angle = (angle + 0x1000) % 0x1000;
    D_800A1920[index].unkC = angle;
}

s32 func_800458E8(s32 x, s32 z, UnkStruct_800458E8 *arg2, UnkStruct_80047088 *obj) {
    s32 ret;
    s32 d1;
    s32 d2;
    s32 dx;
    s32 dz;
    UnkStruct_800A1920 *l;

    ret = 1;
    if (x == 0 && z == 0) {
        arg2->unk0 = D_8009F330;
        if (D_8009F734 == 2 && D_8009F730 != 0 && obj != NULL) {
            switch (obj->unkAC->unkC1) {
                case 0:
                    arg2->unk1 = 0;
                    break;
                case 1:
                    arg2->unk1 = 0x7F;
                    break;
                default:
                    arg2->unk1 = 0x40;
                    break;
            }
        } else {
            arg2->unk1 = 0x40;
        }
        arg2->unk2 = 1;
    } else {
        switch (D_8009F734) {
            default:
                arg2->unk0 = D_8009F330;
                arg2->unk1 = 0x40;
                arg2->unk2 = 1;
                break;
            case 1:
                l = D_800A1920;
                dx = x - l->unk0[0];
                dz = z - l->unk0[2];
                arg2->unk4[0] = dx;
                arg2->unk4[1] = dz;
                d1 = func_8001A074(arg2->unk4);
                if (d1 > 0x1FFFF) {
                    ret = 0;
                    arg2->unk0 = 0;
                    arg2->unk1 = 0x40;
                    arg2->unk2 = 1;
                } else {
                    arg2->unk0 = CLAMP((s32) D_8009F330 - ((d1 * (s32) D_8009F330) >> 17), 0, (s32) D_8009F330);
                    if (D_8009F730 != 0) {
                        arg2->unk2 = 0;
                    } else {
                        arg2->unk1 = 0x40;
                        arg2->unk2 = 1;
                    }
                }
                break;
            case 2:
                l = D_800A1920;
                dx = x - l->unk0[0];
                dz = z - l->unk0[2];
                arg2->unk4[0] = dx;
                arg2->unk4[1] = dz;
                d1 = func_8001A074(arg2->unk4);
                l++;
                dx = x - l->unk0[0];
                dz = z - l->unk0[2];
                arg2->unkC[0] = dx;
                arg2->unkC[1] = dz;
                d2 = func_8001A074(arg2->unkC);
                if (d1 > 0x1FFFF && d2 > 0x1FFFF) {
                    ret = 0;
                    arg2->unk0 = 0;
                    arg2->unk1 = 0x40;
                    arg2->unk2 = 1;
                } else {
                    arg2->unk0 = MAX(VOLUME(d2), VOLUME(d1));
                    if (D_8009F730 != 0) {
                        arg2->unk2 = 0;
                    } else {
                        arg2->unk1 = 0x40;
                        arg2->unk2 = 1;
                    }
                }
                break;
        }
    }
    return ret;
}

void func_800460D4(UnkStruct_800458E8 *arg0) {
#if VERSION_US
    if (arg0->unk2 != 0) {
        return;
    }
    func_8001A578(D_800A1920[0].unkC, arg0->unk4);
    if (D_8009F734 == 2) {
#else
    /* eu and de read D_8009F734 before the first call */
    s32 mode;

    if (arg0->unk2 != 0) {
        return;
    }
    mode = D_8009F734;
    func_8001A578(D_800A1920[0].unkC, arg0->unk4);
    if (mode == 2) {
#endif
        func_8001A578(D_800A1920[1].unkC, arg0->unkC);
        arg0->unk1 = CLAMP(CLAMP((arg0->unk4[0] >> 11) + 0x20, 0, 0x40) + CLAMP((arg0->unkC[0] >> 11) + 0x20, 0, 0x40), 0, 0x7F);
    } else {
        arg0->unk1 = CLAMP((arg0->unk4[0] >> 10) + 0x40, 0, 0x7F);
    }
    arg0->unk2 = 1;
}

void func_800462D0(void) {
    s32 elapsed;
    u32 i;
    s32 n;
    s32 j;
    s32 count;
    UnkStruct_800A10E0 *e;
    UnkStruct_800AACC8 *voice;
    UnkStruct_800A1160 *p;
    UnkStruct_800A1160 **list;
    UnkStruct_800A7938 *b;

    if (D_8009F340 == 0) {
        return;
    }
    while (D_8009F32C != 0) {
        func_800474F0(&D_800A10C0[--D_8009F32C]);
    }
    elapsed = D_8009FA2C - D_8009F344;
    D_8009F344 = D_8009FA2C;
    elapsed = elapsed < 0 ? 0 : elapsed > 300 ? 300 : elapsed;
    func_80023D78();
    func_8002A26C();
    for (i = 0, e = D_800A10E0[0]; i < 6; i++, e++) {
        if (e->unk0 != 0) {
            if (e->unk4 != 0) {
                e->unk4--;
            } else if ((e->unk0 -= elapsed) <= 0) {
                e->unk0 = 0;
                if (e->unkC.unk4 == e->unkC.unk0->unk10) {
                    func_80046698(e->unkC.unk0);
                }
            }
        }
    }
    func_8002441C();
    for (voice = D_8009F744; voice != NULL; voice = voice->unk1C) {
        if (voice->unk8 > 0) {
            voice->unk8 -= elapsed;
        }
    }
    if (D_8009F720 == 0 || D_8009F739 == 0) {
        return;
    }
    for (p = D_8009F72C, list = SOUND_LIST; p != NULL; p = p->unk30, list++) {
        *list = p;
        if (func_800458E8(p->unkC, p->unk10, &p->unk14, NULL) != 0) {
            p->unk4 = p->unk14.unk0 + D_800A7938[p->unk8].unk13 * 16;
        } else {
            p->unk4 = 0;
        }
    }
    list = SOUND_LIST;
    n = D_8009F720;
    D_8009F728 = NULL;
    D_8009F72C = NULL;
    D_8009F720 = 0;
    for (j = 0; j < n; j++) {
        func_800455DC(*list++);
    }
    count = 0;
    for (p = D_8009F728; p != NULL; p = p->unk2C) {
        if (count < 8 && p->unk4 != 0) {
            if (p->unk28 != NULL) {
                func_800460D4(&p->unk14);
                port_ear_at(p->unk28, p->unkC, p->unk10, NULL);
                func_80047800(p->unk28, p->unk14.unk1, p->unk14.unk0, -1);
                count++;
                if (p->unk28->unk8 != p->unk4) {
                    p->unk28->unk8 = p->unk4;
                    func_80046804(p->unk28);
                    func_800469A0(p->unk28);
                }
            } else {
                b = &D_800A7938[p->unk8];
                voice = func_80046B04(p->unk14.unk0, b->unk13, 0, p->unk8);
                if (voice != NULL) {
                    voice->unk18 = p;
                    p->unk28 = voice;
                    func_800460D4(&p->unk14);
                    port_ear_at(voice, p->unkC, p->unk10, NULL);
                    if (func_8004772C(b, voice, p->unk14.unk1, p->unk14.unk0, -1)) {
                        count++;
                    } else {
                        func_80046698(voice);
                    }
                }
            }
        } else if (p->unk28 != NULL) {
            func_80046698(p->unk28);
        }
    }
}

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
#ifdef TARGET_PC
    b = bank == 0xFF ? NULL : &D_800A7938[bank];
#else
    b = &D_800A7938[bank];
#endif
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
#ifdef TARGET_PC
        port_ear_none(voice->unkD);
#endif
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

void func_80046CF0(UnkStruct_80047088 *obj, s32 id) {
    s32 player;
    s32 bank;
    u32 i;
    u32 free;
    UnkStruct_800A10E0 *e;
    UnkStruct_800AACC8 *voice;

    player = obj->unkAC->unkC1;
    if (player >= 2) {
        return;
    }
    bank = func_80045494(id, D_800A1830, 0x47);
    if (bank == 0xFF) {
        return;
    }
    free = -1;
    e = D_800A10E0[player];
    for (i = 0; i < 3; i++, e++) {
        if (e->unk0 != 0 && e->unk8 == bank) {
            if (e->unkC.unk4 == e->unkC.unk0->unk10) {
                e->unk0 = 30;
                e->unk4 = 1;
                break;
            }
            e->unk0 = 0;
        }
        if (e->unk0 == 0 && free == -1) {
            free = i;
        }
    }
    if (i == 3 && free != -1) {
        e = &D_800A10E0[player][free];
        voice = func_80046F9C(0, 0, bank, obj, 0);
        if (voice != NULL) {
            e->unk0 = 30;
            e->unk4 = 1;
            e->unk8 = bank;
            e->unkC.unk4 = voice->unk10;
            e->unkC.unk0 = voice;
        } else {
            e->unk0 = 0;
        }
    }
}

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
                port_ear_at(voice, x, z, obj);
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
                port_ear_at(voice, x, z, obj);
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

void func_80047284(s32 id, s32 x, s32 z, s32 arg3) {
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

s32 func_80047344(UnkStruct_80047344 *arg0, s32 key) {
    s32 index;
    s32 i;
    s32 id;
    UnkStruct_800A7938 *b;

    index = func_800472E8((u8) key);
    if (index != -1 || D_8009F75C >= 0x6E) {
        return index;
    }
    index = D_8009F75C;
    D_8009F75C = index + 1;
    b = &D_800A7938[index];
    arg0->unk0 = index;
    if (arg0->unk4 == 0) {
        arg0->unk4 = 1;
    } else if (arg0->unk4 > 10) {
        arg0->unk4 = 10;
    }
    b->unk13 = arg0->unk4;
    if (arg0->unk5 > 4) {
        arg0->unk5 = 4;
    }
    b->unk14 = arg0->unk5;
    b->unk15 = arg0->unk6;
    b->unk16 = key;
    for (i = 0; i < 4; i++) {
        id = arg0->unk8[i];
        if (id > 0) {
            if (id >= 0x46) {
                if (id < 0x82) {
                    D_800A18D0[id - 0x46] = index;
                }
            } else if (arg0->unk7 == 1) {
                D_800A1830[id] = index;
            } else {
                D_800A1880[id] = index;
            }
        }
    }
    return index;
}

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

void func_80047554(UnkStruct_800AACC8 *voice) {
    s32 i;
    UnkStruct_80047088 **p;
    UnkStruct_800AACC8 *v;
    UnkStruct_800AACC8 *next;

    D_8009F739 = 0;
    if (voice == NULL) {
        func_80023E84();
    }
    func_80024630(0);
    for (i = 0, p = D_8009FA58; i < 2; i++, p++) {
        if (*p != NULL) {
            func_80047088(0x27, *p);
        }
    }
    while (D_8009F32C != 0) {
        func_800474F0(&D_800A10C0[--D_8009F32C]);
    }
    while (D_8009F744 != NULL) {
        func_80046698(D_8009F744);
    }
    for (v = D_8009F74C; v != NULL; v = next) {
        next = v->unk1C;
        if (v != voice) {
            func_80046698(v);
        }
    }
    if (voice != NULL) {
        func_80021BD0(voice->unkD);
    } else {
        func_80021B90();
    }
}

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
