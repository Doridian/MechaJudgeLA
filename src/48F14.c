#include "common.h"
#include "psyq/libc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "game/object.h"
#include "game/player.h"
#include "1ADB4.h"
#include "228E4.h"
#include "2B10C.h"
#include "2FD70.h"
#include "356F8.h"
#include "39C00.h"
#include "3D084.h"
#include "4214.h"
#include "48F14.h"
#include "5A31C.h"
#include "5F2F0.h"
#include "A16C.h"
#include "A7CC.h"
#include "A874.h"
#include "CA7C.h"
#include "EB18.h"
#include "text0.h"

/* Commons ($gp-relative, in the .sbss after 3D084's). */
#if VERSION_US
/* one per player: a demo's run's unk2 << 16 (func_80059DB8); in eu and
   de they are elsewhere, and func_80059DB8 reaches them with lui */
s32 D_8009F7C0;
s32 D_8009F7C4;
#endif
UnkStruct_80059BFC *D_8009F7D0; /* the demo (func_80059BFC) */
UnkStruct_8005A654 **D_8009F7D8; /* the strips func_8005A414 loads */
s32 D_8009F7DC; /* how many */
s32 D_8009F7F8;
UnkStruct_80060E28 *D_8009F800;
s32 D_8009F374; /* (in 48F14's .sdata) */

/* Commons in the .bss. */
UnkStruct_8003BE2C D_800A22A0; /* the pool of UnkStruct_8005B934s */
UnkStruct_8003BE2C D_800A22B0; /* of UnkStruct_8005CA04s */
extern s16 D_800A22E8[]; /* (no size: one of 8 bytes or less would be taken for $gp-relative) */
UnkStruct_8005D3FC *D_800A22F0[4]; /* the shields */
UnkStruct_800A2300 D_800A2300[1];

/* A bar as it starts. */
extern UnkStruct_8005A0C4 D_8009AFA0;
extern char D_80011B00[]; /* "%s_%c%d.dem" (48F14's .rodata) */

INCLUDE_ASM("asm/nonmatchings/48F14", func_80058714);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800588D4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80058C3C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80058D78);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005908C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005920C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800592D0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800596C4);

INCLUDE_ASM("asm/nonmatchings/48F14", func_800597C0);

INCLUDE_ASM("asm/nonmatchings/48F14", func_80059ABC);

UnkStruct_80059BFC *func_80059BA0(char *name) {
    UnkStruct_80059BFC *buf;
    s32 size;

    if (func_8001E110(name, D_8009F238, (void **) &buf, &size, 0) <= 0) {
        if (buf != NULL) {
            func_800181D4(buf);
        }
        return NULL;
    }
    return buf;
}

void func_80059BFC(s32 players, s32 seed, char *name) {
    char path[0x100];
    s32 len;
    s32 mis;
    s32 i;
    UnkStruct_80059DB8 *run;
    UnkStruct_80059BFC *demo;

    func_800197A8(seed);
    if (D_8009FA84 <= 0) {
        return;
    }
    len = strlen(name);
    mis = 0;
    if (name[len - 4] == '.' && name[len - 3] == 'm' && name[len - 2] == 'i' && name[len - 1] == 's') {
        mis = 1;
        name[len - 4] = '\0';
    }
    sprintf(path, D_80011B00, name, players + '@', D_8009FA84);
    if (mis) {
        name[len - 4] = '.';
    }
    demo = D_8009F7D0 = func_80059BA0(path);
    if (demo != NULL) {
        run = (UnkStruct_80059DB8 *) (demo + 1);
        D_8009FA94->unk8 = demo->unk1;
        D_8009FA94->unk98 = demo->unk1;
        D_8009FA94->unk28[0] = demo->unk2[0];
        D_8009FA94->unk28[1] = demo->unk2[1];
        D_8009FA94->unk28[2] = demo->unk2[2];
        D_8009FA94->unk28[3] = demo->unk2[3];
        D_8009FA94->unk28[4] = demo->unk2[4];
        D_8009FA94->unk28[5] = demo->unk2[5];
        for (i = 0; i < players; i++) {
            demo->unkC[i] = run;
            demo->unk14[i] = run;
            run += demo->unk8[i];
        }
        D_8009F7D0->unk1C = (UnkStruct_80059DB8_2 *) run;
        D_8009F7D0->unk20 = (UnkStruct_80059DB8_2 *) run;
        return;
    }
    D_8009FA84 = 0;
}

void func_80059DB0(void) {
}

/* eu and de: D_8009F7C0 and D_8009F7C4 are not $gp-relative (above) */
#if VERSION_US
s32 func_80059DB8(void) {
    UnkStruct_80059BFC *demo;
    UnkStruct_80059DB8 *run;
    UnkStruct_80059DB8_2 *run2;
    s32 i;

    if (D_8009F7C0 != 0 || D_8009F7C4 != 0) {
        return -1;
    }
    demo = D_8009F7D0;
    for (i = 0; i < D_8009F7D0->unk0; i++) {
        run = demo->unk14[i];
        if (run->unk0 == 0) {
            run++;
            if (run->unk0 == 0) {
                return -1;
            }
            demo->unk14[i] = run;
        }
        run->unk0--;
#ifdef TARGET_PC
        *(i == 0 ? &D_8009F7C0 : &D_8009F7C4) = run->unk2 << 16;
#else
        /* fake: indexes past D_8009F7C0 into D_8009F7C4, the next word.
           Probably one `s32 D_8009F7C0[2]` in the original, but maspsx
           reaches its [1] with lui, not $gp, so they are two commons
           here, adjacent only in the PlayStation's link. */
        (&D_8009F7C0)[i] = run->unk2 << 16;
#endif
    }
    run2 = demo->unk20;
    if (run2->unk0 == 0) {
        run2++;
        demo->unk20 = run2;
    }
    run2->unk0--;
    return run2->unk1;
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_80059DB8);
#endif

#ifdef NON_MATCHING
/* 82 differing words (us 82, eu 82, de 82): the original indexes D_8009FA94 as words from its start ((player + 0x21) * 4), and lays the 15 to 18 branches out otherwise */
s32 func_80059E9C(UnkStruct_800471C4 *counts, s32 which) {
    s32 *p;

    if (which < 15) {
        switch (which) {
        case 12:
            if (counts != NULL) {
                p = &D_8009FA94->unk84[counts->unkC1];
            } else {
                p = &D_8009FA94->unk84[1];
            }
            break;
        case 13:
            if (counts != NULL) {
                p = &D_8009FA94->unk64[counts->unkC1];
            } else {
                p = &D_8009FA94->unk64[1];
            }
            break;
        case 14:
            if (counts != NULL) {
                p = &D_8009FA94->unk7C[counts->unkC1];
            } else {
                p = &D_8009FA94->unk7C[1];
            }
            break;
        default:
            if (counts != NULL) {
                return counts->unk0[which];
            }
            return D_8009F9EC->unk134->unk28[which];
        }
        return *p;
    }
    if (which < 19) {
        if (which >= 17) {
            if (counts == NULL) {
                return 0;
            }
        } else if (counts == NULL) {
            return D_8009F9EC->unk134->unk48[which - 15];
        }
        return counts->unk20[which - 15];
    }
    if (counts == NULL) {
        counts = D_8009FA58[0]->unkAC;
    }
    return counts->unk20[2] + counts->unk20[3];
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_80059E9C);
#endif

void func_8005A044(void) {
    s32 i;
    u8 *p;

    i = 1;
    p = &D_8009FA8C[1];
    do {
        *p-- = 0;
    } while (--i >= 0);
}

void func_8005A068(void) {
}

void func_8005A070(UnkStruct_800471C4 *player) {
    func_8001E318(&player->unk54[0], &D_8009AFA0, sizeof(UnkStruct_8005A0C4));
}

void func_8005A09C(UnkStruct_8005A0C4 *bar) {
    func_8001E318(bar, &D_8009AFA0, sizeof(UnkStruct_8005A0C4));
}

void func_8005A0C4(UnkStruct_8005A0C4 *bar, s32 value, s32 max) {
    if (value < 0) {
        value = 0;
    }
    bar->unk0 = max;
    bar->unk4 = value;
    bar->unk8 = 0x600000 / max;
    bar->unkC = max / 3;
    if (bar->unkC < value) {
        bar->unk10 = 2;
    } else if (value > 0) {
        bar->unk10 = 1;
    } else {
        bar->unk10 = 0;
    }
}

void func_8005A154(UnkStruct_800471C4 *player, UnkStruct_8005A0C4 *bar, s32 up) {
    func_80046C84(bar->unk13, D_8009FA58[player->unkC1]);
}

void func_8005A190(UnkStruct_800471C4 *player, s32 index, s32 value) {
    UnkStruct_8005A0C4 *bar;

    if (value < 0) {
        value = 0;
    }
    bar = &player->unk54[index];
    bar->unk4 = value;
    if (value >= bar->unkC) {
        bar->unk10 = 2;
    } else if (bar->unk10 == 2) {
        bar->unk10 = 1;
        func_8005A154(player, bar, 1);
    } else if (bar->unk10 == 1 && value <= 0) {
        bar->unk10 = 0;
        func_8005A154(player, bar, 0);
    }
}

void func_8005A220(void) {
    s32 i;

    if (D_8009F7D8 != NULL) {
        for (i = D_8009F7DC - 1; i >= 0; i--) {
            func_800181D4(D_8009F7D8[i]);
        }
        func_800181D4(D_8009F7D8);
        D_8009F7D8 = NULL;
    }
    D_8009F7DC = 0;
}

void func_8005A290(void) {
    func_8005A220();
}

void func_8005A2B0(void) {
    D_8009F7D8 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A2BC);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A414);

s32 func_8005A654(s32 id) {
    s32 i;

    for (i = 0; i < D_8009F7DC; i++) {
        if (D_8009F7D8[i]->unk0 == id) {
            return i;
        }
    }
    return -1;
}

s32 func_8005A6A4(s32 arg0, UnkStruct_80049C38 *record, UnkStruct_800498F0 **out) {
    s32 i;
    s32 n;
    UnkStruct_800498F0 *block;

    i = func_8005A654(arg0);
    if (i < 0) {
        return 0;
    }
    record->unk15 = ~i;
    n = D_8009F7D8[i]->unk2 * (s16) record->unk28;
    block = func_80049C38(record, n);
    if (out != NULL) {
        *out = block;
    }
    return n;
}

void func_8005A738(void) {
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A740);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005A828);

u8 func_8005A934(UnkStruct_80047088 *obj, s32 z, s32 x, s32 *angle) {
    s32 dz;
    s32 dx;
    s32 a;

    dz = z - obj->unk0.unk28.unk4.unk24.unk8;
    dx = x - obj->unk0.unk28.unk4.unk24.unk0;
    /* (the sign folded in by hand: GCC's abs branches) */
    if ((((dz >> 31) + dz) ^ (dz >> 31)) > 0x2000 || (((dx >> 31) + dx) ^ (dx >> 31)) > 0x2000) {
        a = ratan2(dx, dz);
        a = (a << 12) >> 12;
        a -= obj->unkB0;
        a -= 0x400;
        *angle = a;
        return 1;
    }
    return 0;
}

void func_8005A9C4(UnkStruct_80047088 *obj) {
    s32 angle;
    s32 x;
    UnkStruct_80047088 *other;
    UnkStruct_800426A8 *marks;
    u32 bits;
    s32 i;

    x = 0x280000;
    if (obj->unkAC->unkC1 == 1) {
        x = 0x780000;
    }
    angle = -obj->unkB0 - 0x800;
    func_8005A740(x, angle, 0xF8F8F8);
    if (D_8009FA0C >= 2 && D_8009FA94->unk5C == 0) {
        other = D_8009FA58[1 - obj->unkAC->unkC1];
        if (func_8005A934(obj, ((UnkStruct_8002AD58 *) other)->unk28.unk4.unk24.unk8,
                          ((UnkStruct_8002AD58 *) other)->unk28.unk4.unk24.unk0, &angle)) {
            func_8005A740(x, angle, 0xF800);
        }
    }
    if (D_8009FAA4 & 0x180) {
        marks = obj->unkAC->unk300;
        if (marks != NULL) {
            bits = marks->unkA4;
            if (bits & 0x249249) {
                for (i = 0; i < 8; i++) {
                    if ((bits & 1) && func_8005A934(obj, marks->unkB0[i].unk0.unk0 << 9,
                                                    marks->unkB0[i].unk0.unk2 << 9, &angle)) {
                        func_8005A828(x, angle, D_800A6F60[marks->unkA8[i] & 0x1F]);
                    }
                    bits >>= 3;
                }
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005AB8C);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B088);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B3D4);

void func_8005B5A0(UnkStruct_8005B934 *elem, UnkStruct_8002AD58 *actor, UnkStruct_8005B5A0 *node) {
    VECTOR d;
    UnkStruct_8003C9FC ev;
    s32 dist;
    s32 r;

    if (actor == NULL) {
        return;
    }
    d.vx = node->unk4.unk0 - actor->unk28.unk34.unk0;
    d.vy = node->unk4.unk4 - actor->unk28.unk34.unk4;
    d.vz = node->unk4.unk8 - actor->unk28.unk34.unk8;
    dist = func_80019FCC(&d);
    r = node->unk10 + (s16) actor->unk28.unk46;
    r = (r * r) >> 8;
    if (dist < r) {
        ev.unk6 = 2;
        ev.unk4 = elem->unk1C;
        ev.unk0 = elem->unk8->unk14;
        ev.unk8 = elem->unk8;
        actor->unk4(0xE, actor, (uintptr_t) &ev, 0);
        node->unk12 = 10;
        if (elem->unk2A & 4) {
            elem->unk2A |= 8;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B6A8);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005B934);

UnkStruct_8005B934 *func_8005BCD4(UnkStruct_8003BE2C *pool, UnkStruct_8002AD58 *actor) {
    UnkStruct_8005B934 *node;

    for (node = (UnkStruct_8005B934 *) pool->unk4; node != NULL; node = node->unk0) {
        if (node->unk8 == actor && !(node->unk2A & 2)) {
            return node;
        }
    }
    return NULL;
}

void func_8005BD20(UnkStruct_8003BE2C *pool, s32 dt) {
    UnkStruct_8005B934 *node;
    UnkStruct_8005B934 *prev;
    UnkStruct_8005B934 *next;

    prev = NULL;
    for (node = (UnkStruct_8005B934 *) pool->unk4; node != NULL; node = next) {
        next = node->unk0;
        if (node->unk2A & 1) {
            func_8003BF1C(pool, (UnkStruct_8003BEF0 *) prev, (UnkStruct_8003BEF0 *) node);
        } else {
            if (node->unk4 != NULL && node->unk10 != node->unk4->unk8) {
                node->unk4 = NULL;
            }
            prev = node;
            if (node->unk8 != NULL && node->unk14 != node->unk8->unk8) {
                node->unk8 = NULL;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005BDE4);

void func_8005C048(UnkStruct_8002AD58 *actor, UnkStruct_800607B8 *def) {
    UnkStruct_8003C14C *obj;

    obj = func_800402DC(actor, def->unkF, NULL, func_8003BF50(actor), NULL);
    if (obj != NULL && obj->unk20->unk4 == 0x5C) {
        obj->unk20->unk2E = def->unk0;
    }
}

void func_8005C0C0(UnkStruct_8003BE2C *pool, s32 dt) {
    UnkStruct_8005CA04 *node;
    UnkStruct_8005CA04 *prev;
    UnkStruct_8005CA04 *next;

    prev = NULL;
    for (node = (UnkStruct_8005CA04 *) pool->unk4; node != NULL; node = next) {
        next = node->unk0;
        if (node->unk28 & 1) {
            func_8003BF1C(pool, (UnkStruct_8003BEF0 *) prev, (UnkStruct_8003BEF0 *) node);
        } else {
            if (node->unk4 != NULL && node->unk10 != node->unk4->unk8) {
                node->unk4 = NULL;
            }
            prev = node;
            if (node->unk8 != NULL && node->unk14 != node->unk8->unk8) {
                node->unk8 = NULL;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C184);

s32 func_8005C2C8(UnkStruct_8005CA04 *node, s32 value) {
    s32 i;

    if (node->unk2A >= 10) {
        return 1;
    }
    for (i = 0; i < node->unk2A; i++) {
        if (node->unk38[i] == value) {
            return 1;
        }
    }
    node->unk38[node->unk2A] = value;
    node->unk2A++;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005C344);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CA04);

UnkStruct_8005CA04 *func_8005CB80(UnkStruct_8003BE2C *pool, UnkStruct_8002AD58 *actor) {
    UnkStruct_8005CA04 *node;

    for (node = (UnkStruct_8005CA04 *) pool->unk4; node != NULL; node = node->unk0) {
        if (node->unk8 == actor && !(node->unk28 & 2)) {
            return node;
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005CBCC);

void func_8005CEA8(UnkStruct_8005CEA8 *spark) {
    spark->unk18 = 1;
    spark->unk14 = 0;
    spark->unkC[0] = 0;
    spark->unk10[0] = 0;
    spark->unk19 = 0;
    spark->unk0.unk0 = 0;
    spark->unk0.unk4 = 0;
    spark->unk0.unk8 = 0x10000;
}

s32 func_8005CED4(UnkStruct_8005D3FC *shield, UnkStruct_80044610 *out, UnkStruct_8002AD58 *actor) {
    UnkStruct_80044610 d;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (shield->unk58[i].unk19 & 1) {
            out->unk0 = ((shield->unk58[i].unk0.unk0 >> 4) * shield->unk48) >> 8;
            out->unk4 = ((shield->unk58[i].unk0.unk4 >> 4) * shield->unk48) >> 8;
            out->unk8 = ((shield->unk58[i].unk0.unk8 >> 4) * shield->unk48) >> 8;
            func_80010820(&shield->unk18.unk0);
            func_8001006C(out, out, 1);
            if (!(shield->unk0->unk18 & 4)) {
                d.unk0 = actor->unk28.unk4.unk24.unk0 - shield->unk18.unk24.unk0;
                d.unk4 = actor->unk28.unk4.unk24.unk4 - shield->unk18.unk24.unk4;
                d.unk8 = actor->unk28.unk4.unk24.unk8 - shield->unk18.unk24.unk8;
                if (func_8001AB00(out, &d) < 0) {
                    return 0;
                }
            }
            out->unk0 = shield->unk18.unk24.unk0 + out->unk0;
            out->unk4 = shield->unk18.unk24.unk4 + out->unk4;
            out->unk8 = shield->unk18.unk24.unk8 + out->unk8;
            shield->unk58[i].unk19 &= ~1;
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
/* 130 differing words (us 130, eu 130, de 130): the angles' folding branches */
void func_8005D060(UnkStruct_8005D3FC *shield, UnkStruct_8005CEA8 *spark) {
    UnkStruct_80044610 p;
    UnkStruct_800188D0 m;
    UnkStruct_80073590 *from;
    s8 other;
    s16 a;
    s16 t;
    s32 wait;

    if (D_8009FAA4 > spark->unk14) {
        other = spark->unk18 ^ 1;
        wait = (func_80019668() & 0x7F) + 0x3F;
        spark->unk14 = D_8009FAA4 + wait;
        p.unk0 = ((spark->unk0.unk0 >> 4) * shield->unk48) >> 8;
        p.unk4 = ((spark->unk0.unk4 >> 4) * shield->unk48) >> 8;
        p.unk8 = ((spark->unk0.unk8 >> 4) * shield->unk48) >> 8;
        func_80010820(&shield->unk18.unk0);
        func_8001006C(&p, &p, 1);
        p.unk0 += shield->unk18.unk24.unk0;
        p.unk4 += shield->unk18.unk24.unk4;
        p.unk8 += shield->unk18.unk24.unk8;
        from = func_80073500(&p, 0, 0x10, 0);
        spark->unkC[spark->unk18] = spark->unkC[other] + (func_80019668() >> 22);
        spark->unk10[spark->unk18] = spark->unk10[other] + (func_80019668() >> 22);
        if (shield->unk0->unk18 & 4) {
            a = spark->unkC[spark->unk18];
            t = 0x400 - a;
            if (t >= 0) {
                t = a + 0x400;
                if (t < 0) {
                    spark->unkC[spark->unk18] = -0x400 - t;
                }
            } else {
                spark->unkC[spark->unk18] = t + 0x400;
            }
        }
        if (shield->unk0->unk18 & 1) {
            a = spark->unk10[spark->unk18];
            t = 0x200 - a;
            if (t >= 0) {
                t = a + 0x200;
                if (t < 0) {
                    spark->unk10[spark->unk18] = -0x200 - t;
                }
            } else {
                spark->unk10[spark->unk18] = t + 0x200;
            }
        }
        func_800188D0(spark->unkC[spark->unk18], spark->unk10[spark->unk18], 0, &m);
        spark->unk0 = m.unk0[2];
        p.unk0 = ((spark->unk0.unk0 >> 4) * shield->unk48) >> 8;
        p.unk4 = ((spark->unk0.unk4 >> 4) * shield->unk48) >> 8;
        p.unk8 = ((spark->unk0.unk8 >> 4) * shield->unk48) >> 8;
        func_80010820(&shield->unk18.unk0);
        func_8001006C(&p, &p, 1);
        p.unk0 += shield->unk18.unk24.unk0;
        p.unk4 += shield->unk18.unk24.unk4;
        p.unk8 += shield->unk18.unk24.unk8;
        func_8007377C(from, func_80073500(&p, 0, 0x10, 0), 8, 1, 0x30, 0x30, 0x40, 0x200, 0x3000, 0, 0, 0, 0, 1);
        spark->unk18 = other;
        if ((func_80019668() & 7) == 7) {
            spark->unk19 |= 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D060);
#endif

#ifdef NON_MATCHING
/* 2 differing words (us 2, eu 2, de 2): the order of an addu */
UnkStruct_8005D3FC *func_8005D3FC(UnkStruct_8002AD58 *actor, s32 which) {
    s32 j;
    s32 i;

    for (j = 0; j < 4; j++) {
        if (D_800A22F0[j] == NULL) {
            D_800A22F0[j] = func_80017EBC(sizeof(UnkStruct_8005D3FC), 2);
            if (actor->unk16 == 1) {
                if (((UnkStruct_80047088 *) actor)->unkAC->unk84[3 + which] > 0) {
                    D_800A22F0[j]->unk0 = func_8006C84C(0x100, 9);
                    D_800A22F0[j]->unk1AB[0] = 0x7F;
                    D_800A22F0[j]->unk1AB[1] = 0x60;
                    D_800A22F0[j]->unk1AB[2] = 0;
                    D_800A22F0[j]->unk1A8[0] = 0x40;
                    D_800A22F0[j]->unk1A8[1] = 0x40;
                    D_800A22F0[j]->unk1A8[2] = 0x60;
                } else {
                    D_800A22F0[j]->unk0 = func_8006C84C(0x100, 9);
                    D_800A22F0[j]->unk1AB[0] = 0x60;
                    D_800A22F0[j]->unk1AB[1] = 0x30;
                    D_800A22F0[j]->unk1AB[2] = 0;
                    D_800A22F0[j]->unk1A8[0] = 0x40;
                    D_800A22F0[j]->unk1A8[1] = 0x40;
                    D_800A22F0[j]->unk1A8[2] = 0x40;
                }
            } else {
                D_800A22F0[j]->unk0 = func_8006C84C(0x200, 0xD);
                D_800A22F0[j]->unk1AB[0] = 0x7F;
                D_800A22F0[j]->unk1AB[1] = 0x7F;
                D_800A22F0[j]->unk1AB[2] = 0x7F;
                D_800A22F0[j]->unk1A8[0] = 0x60;
                D_800A22F0[j]->unk1A8[1] = 0x30;
                D_800A22F0[j]->unk1A8[2] = 0;
            }
            D_800A22F0[j]->unk4 = actor;
            D_800A22F0[j]->unk8 = actor->unk8;
            D_800A22F0[j]->unk52 = 0;
            D_800A22F0[j]->unkC = 0;
            D_800A22F0[j]->unk4C = actor->unk28.unk46 * 2;
            D_800A22F0[j]->unk48 = 0;
            D_800A22F0[j]->unk4A = 0;
            D_800A22F0[j]->unk50 = 0;
            D_800A22F0[j]->unk14 = 0;
            D_800A22F0[j]->unk54 = which;
            D_800A22F0[j]->unk1AE = 0;
            for (i = 0; i < 12; i++) {
                func_8005CEA8(&D_800A22F0[j]->unk58[i]);
            }
            return D_800A22F0[j];
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D3FC);
#endif

#ifdef NON_MATCHING
/* 18 differing words (us 18, eu 18, de 18): which saved register holds actor and def */
s32 func_8005D690(UnkStruct_8002AD58 *actor, UnkStruct_800607B8 *def, UnkStruct_80060838 *arg2) {
    s32 ret;
    UnkStruct_8005D3FC *shield;
    s32 i;

    ret = 0;
    shield = NULL;
    for (i = 0; i < 4; i++) {
        if (D_800A22F0[i] != NULL && D_800A22F0[i]->unk4 == actor) {
            shield = D_800A22F0[i];
            break;
        }
    }
    if (shield == NULL) {
        shield = func_8005D3FC(actor, 0);
        if (shield == NULL) {
            return 0;
        }
        shield->unk4C = def->unk2;
        shield->unk4E = def->unk4;
        if (shield->unk4E < shield->unk4C) {
            shield->unk4E = shield->unk4C * 8 / 5;
        }
        shield->unk50 = def->unk0;
    }
    if (actor->unk16 == 1 && arg2 != NULL) {
        UnkStruct_80047088 *player;

        if (shield->unkC < D_8009FAA4) {
            if (shield->unk52 & 1) {
                shield->unk52 &= ~1;
            } else {
                shield->unk52 |= 1;
            }
        }
        player = (UnkStruct_80047088 *) actor;
        shield->unkC = D_8009FAA4 + 60;
        if (shield->unk52 & 1) {
            shield->unk10 = arg2->unkA;
            if (player->unkAC->unk84[3 + shield->unk54] > 0) {
                shield->unk52 |= 4;
                shield->unk0->unk18 &= ~4;
            } else {
                shield->unk52 &= ~4;
                shield->unk0->unk18 |= 4;
            }
            shield->unk4C = arg2->unkC.unk2;
            shield->unk4E = arg2->unkC.unk4;
            if (shield->unk4E < shield->unk4C) {
                shield->unk4E = shield->unk4C * 8 / 5;
            }
            ret = 1;
            shield->unk50 = arg2->unkC.unk0;
        } else {
            ret = 0;
        }
    } else {
        shield->unkC = D_8009FAA4 + 120;
        shield->unk52 |= 1;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D690);
#endif

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005D8F4);

void func_8005DFF0(UnkStruct_8005D3FC *shield) {
    u8 r;
    u8 g;
    u8 b;

    if (shield->unk52 & 1) {
        if (shield->unk1AE > 0) {
            r = shield->unk1AB[0];
            g = shield->unk1AB[1];
            b = shield->unk1AB[2];
            shield->unk1AE--;
        } else {
            r = shield->unk1A8[0];
            g = shield->unk1A8[1];
            b = shield->unk1A8[2];
        }
        func_8006CB58(shield->unk0, &shield->unk18, shield->unk48, 0, 0, 0, r, g, b);
    }
}

void func_8005E074(UnkStruct_8005D3FC *shield) {
    func_8006CA68(shield->unk0);
    func_800181D4(shield);
}

void func_8005E0AC(s32 dt) {
    s32 i;

    func_8005B3D4();
    func_8005BD20(&D_800A22A0, dt);
    func_8005C0C0(&D_800A22B0, dt);
    for (i = 0; i < 4; i++) {
        if (D_800A22F0[i] != NULL && func_8005D8F4(D_800A22F0[i], dt) != 1) {
            func_8005E074(D_800A22F0[i]);
            D_800A22F0[i] = NULL;
        }
    }
}

void func_8005E160(UnkStruct_80044610 *pos) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800A22F0[i] != NULL) {
            func_8005DFF0(D_800A22F0[i]);
        }
    }
}

void func_8005E1BC(void) {
    s32 i;

    D_800A22E8[0] = -1;
    func_8003BE2C(&D_800A22A0, sizeof(UnkStruct_8005B934), 10);
    func_8003BE2C(&D_800A22B0, sizeof(UnkStruct_8005CA04), 10);
    for (i = 3; i >= 0; i--) {
        D_800A22F0[i] = NULL;
    }
    D_8009F374 = 0;
}

void func_8005E22C(void) {
    s32 i;

    func_8003BDEC(&D_800A22A0);
    func_8003BDEC(&D_800A22B0);
    for (i = 0; i < 4; i++) {
        if (D_800A22F0[i] != NULL) {
            func_8005E074(D_800A22F0[i]);
        }
    }
}

#ifdef NON_MATCHING
/* 71 differing words (us 71, eu 71, de 71): the loop's registers and its counter's increment */
void func_8005E2A0(UnkStruct_80044610 *from, UnkStruct_80044610 *out, s32 speed, s32 range, UnkStruct_80044610 *pos,
                   UnkStruct_80044610 *vel, s32 t) {
    UnkStruct_80044610 step;
    UnkStruct_80044610 p;
    s32 d;
    s32 i;

    step = *vel;
    d = 0;
    step.unk0 = (step.unk0 * t) >> 10;
    step.unk4 = (step.unk4 * t) >> 10;
    step.unk8 = (step.unk8 * t) >> 10;
    i = ((t << 4) < speed) * 8;
    p = *pos;
    for (i++;; i++) {
        d += speed << 6;
        p.unk0 += step.unk0;
        p.unk4 += step.unk4;
        p.unk8 += step.unk8;
        if (d >= func_8001A4E8(&p, from) || d >= range || i >= 9) {
            break;
        }
    }
    p.unk0 -= from->unk0;
    p.unk4 -= from->unk4;
    step.unk0 >>= 1;
    step.unk4 >>= 1;
    step.unk8 >>= 1;
    p.unk4 -= step.unk4;
    p.unk0 -= step.unk0;
    p.unk8 -= from->unk8;
    p.unk8 -= step.unk8;
    func_8001A180(&p);
    *out = p;
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E2A0);
#endif

UnkStruct_8002AD58 *func_8005E47C(UnkStruct_800607B8 *def, UnkStruct_80019CA0 *chunks, UnkStruct_80044610 *pos,
                   UnkStruct_80044610 *dir, UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *target, s32 flags,
                   u8 arg7, u8 arg8, s16 arg9, u8 arg10, s32 arg11) {
    UnkStruct_8004D444 make;
    UnkStruct_8005E47C rec;

    make.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_80036624;
    make.unk8 = &rec.unk0;
    make.unk4 = 0;
    make.unkC = 0;
    rec.unk0.unk4 = 2;
    rec.unk54 = arg11;
    rec.unk0.unk0.unk1 = owner->unk14 | 0x8000;
    if (owner->unk16 == 0x12) {
        rec.unk0.unk0.unk1 |= 0x4000;
    }
    rec.unk0.unk1D = owner->unk17;
    rec.unk0.unk1C = owner->unk18;
    rec.unk0.unk1E = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk0.unk1F = 0;
    rec.unk4D = arg7;
    rec.unk50 = arg8;
    rec.unk4E = arg9;
    rec.unk51 = arg10;
    rec.unk0.unk14 = flags | 8;
    if (owner->unk24 & 0x100) {
        rec.unk0.unk14 = flags | 0x108;
    } else {
        rec.unk0.unk14 &= ~0x100;
    }
    rec.unk0.unk18 = 0x28;
    rec.unk0.unk8 = *pos;
    rec.unk28 = dir;
    rec.unk24 = chunks;
    rec.unk48 = def->unk6;
    if (def->unk8 != 0) {
        rec.unk2C = (s16) rec.unk48 << 1;
        rec.unk4A = def->unk8;
    } else {
        rec.unk2C = (s16) rec.unk48 << 4;
        rec.unk4A = 0;
    }
    rec.unk0.unk1A = def->unk0;
    rec.unk3C = def->unkA << 4;
    rec.unk34 = target;
    rec.unk38 = owner;
    rec.unk40 = def->unk12;
    rec.unk4C = def->unkE;
    rec.unk0.unk20 = 0;
    if (target != NULL) {
        rec.unk30 = 1;
    } else {
        rec.unk30 = 0;
    }
    rec.unk44 = def->unk2 << 4;
    return func_8004D444(&make);
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E624);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005E9E4);

UnkStruct_8002AD58 *func_8005EB74(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, s32 arg4, s32 arg5, s32 flags) {
    UnkStruct_8004D444 make;
    UnkStruct_8005EB74 rec;

    make.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_80036E6C;
    make.unk4 = 0;
    make.unk8 = &rec.unk0;
    make.unkC = 0;
    rec.unk0.unk0.unk1 = owner->unk14 | 0x8000;
    if (owner->unk16 == 0x12) {
        rec.unk0.unk0.unk1 |= 0x4000;
    }
    rec.unk0.unk1D = owner->unk17;
    rec.unk0.unk1C = owner->unk18;
    rec.unk0.unk14 = flags | 8;
    if (owner->unk24 & 0x100) {
        rec.unk0.unk14 = flags | 0x108;
    } else {
        rec.unk0.unk14 &= ~0x100;
    }
    rec.unk0.unk4 = 7;
    rec.unk0.unk18 = 0x28;
    rec.unk0.unk1A = def->unk0;
    rec.unk38 = def->unk2 << 4;
    rec.unk34 = def->unkA << 4;
    rec.unk0.unk1E = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk0.unk1F = 0;
    rec.unk24 = (*entry)->unk0;
    rec.unk48 = def->unkE;
    rec.unk3C = def->unk12;
    rec.unk44 = owner;
    rec.unk0.unk20 = 0;
    rec.unk28.unk0 = 0;
    rec.unk40 = (UnkStruct_8002AD58 *) arg4;
    rec.unk0.unk8 = *pos;
    rec.unk28.unk4 = 0;
    rec.unk28.unk8 = 0;
    return func_8004D444(&make);
}

UnkStruct_8002AD58 *func_8005ECB8(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, s32 flags) {
    UnkStruct_8004D444 make;
    UnkStruct_8005ECB8 rec;

    make.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_80037708;
    make.unk4 = 0;
    make.unk8 = &rec.unk0;
    make.unkC = 0;
    rec.unk0.unk0.unk1 = owner->unk14 | 0x8000;
    if (owner->unk16 == 0x12) {
        rec.unk0.unk0.unk1 |= 0x4000;
    }
    rec.unk0.unk1D = owner->unk17;
    rec.unk0.unk1C = owner->unk18;
    rec.unk0.unk14 = flags | 8;
    if (owner->unk24 & 0x100) {
        rec.unk0.unk14 = flags | 0x108;
    } else {
        rec.unk0.unk14 &= ~0x100;
    }
    rec.unk0.unk4 = 0xF;
    rec.unk0.unk18 = 1000;
    rec.unk0.unk1A = def->unk0;
    rec.unk38 = def->unk2 << 4;
    rec.unk0.unk1E = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk0.unk1F = 0;
    rec.unk34 = 0x10000;
    rec.unk24 = (*entry)->unk0;
    rec.unk3C = -1;
    rec.unk48 = def->unkE;
    rec.unk0.unk21 = def->unk12;
    rec.unk40 = def->unkC;
    rec.unk44 = owner;
    rec.unk0.unk20 = 0;
    rec.unk4A = def->unk4;
    rec.unk28.unk0 = 0;
    rec.unk0.unk8 = *pos;
    rec.unk28.unk4 = 0;
    rec.unk28.unk8 = 0;
    return func_8004D444(&make);
}

UnkStruct_8002AD58 *func_8005EE04(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, UnkStruct_80044610 *dir, u8 aimed, s32 flags) {
    UnkStruct_8004D444 make;
    UnkStruct_8005ECB8 rec;
    s32 n;

    make.unk0 = (s32 (*)(s32, UnkStruct_8002AD58 *, uintptr_t, s32)) func_80037708;
    make.unk4 = 0;
    make.unk8 = &rec.unk0;
    make.unkC = 0;
    rec.unk0.unk0.unk1 = owner->unk14 | 0x8000;
    if (owner->unk16 == 0x12) {
        rec.unk0.unk0.unk1 |= 0x4000;
    }
    rec.unk0.unk1D = owner->unk17;
    rec.unk0.unk1C = owner->unk18;
    rec.unk0.unk14 = flags | 8;
    if (owner->unk24 & 0x100) {
        rec.unk0.unk14 = flags | 0x108;
    } else {
        rec.unk0.unk14 &= ~0x100;
    }
    rec.unk0.unk4 = 0xF;
    rec.unk0.unk18 = 20000;
    rec.unk0.unk1A = def->unk0;
    rec.unk38 = def->unk2 << 4;
    rec.unk34 = def->unkA << 4;
    rec.unk0.unk1E = 0;
    rec.unk0.unk1F = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk24 = (*entry)->unk0;
    rec.unk3C = def->unk12;
    rec.unk48 = def->unkE;
    rec.unk0.unk20 = 0;
    rec.unk0.unk21 = def->unk12;
    rec.unk4A = 0;
    n = def->unkC;
    rec.unk40 = n + n * (func_80019668() & 0x1F) / 64;
    rec.unk44 = owner;
    rec.unk0.unk8 = *pos;
    if (!aimed && owner->unk84 != 0) {
        rec.unk28 = owner->unk78;
        func_8001AB78(owner->unk84 << 8, &rec.unk28);
    } else {
        rec.unk28 = *dir;
        if (!aimed) {
            func_8001AB78(def->unk6, &rec.unk28);
        }
    }
    return func_8004D444(&make);
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005F018);

INCLUDE_ASM("asm/nonmatchings/48F14", func_8005F6E8);

s32 func_8005FF70(s32 key) {
    s32 i;

    for (i = 0; i < D_8009F7F8; i++) {
        if (D_800A2300[i].unk0.unk0 == key) {
            return i;
        }
    }
    return -1;
}

void func_8005FFB8(UnkStruct_800600E8 *arg0, UnkStruct_8002AD58 *actor) {
    s32 i;
    s32 cmd;
    s32 val;
    s32 k;

    for (i = 0; i < 4;) {
        cmd = actor->unkC[i].unk0;
        if (cmd == 0) {
            break;
        }
        val = actor->unkC[i].unk1;
        switch (cmd) {
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            arg0->unk6 = cmd - 0x1E;
            arg0->unk8 = val;
            break;
        case 0x1E:
            if (val == 0) {
                arg0->unk4 |= 0x100;
            } else {
                arg0->unk4 &= ~0x100;
            }
            break;
        case 0x26:
            k = func_8005FF70(val);
            if (k >= 0) {
                arg0->unk0 = &D_800A2300[k];
                arg0->unk20 = arg0->unk0->unk0.unk2;
            }
            break;
        default:
            i++;
            continue;
        }
        func_8002A5B4(actor, i);
    }
}

u8 func_800600E8(UnkStruct_800600E8 *arg0, s32 dt, UnkStruct_8002AD58 *actor) {
    UnkStruct_8002AD58 *found;
    u8 *text;

    arg0->unk16 -= dt;
    if (arg0->unk16 >= 0
        || (arg0->unk16 = arg0->unk14,
            found = func_8004E80C(actor, arg0->unk6, arg0->unk8, arg0->unk7, arg0->unkA * 16, arg0->unkC, (arg0->unk4 >> 6) & 1),
            found == NULL)) {
        if (!(arg0->unk4 & 0x4000)) {
            arg0->unk18 = NULL;
        }
        return 0;
    }
    if (!(arg0->unk4 & 0x4000) || found != arg0->unk18 || found->unk8 != arg0->unk1C) {
        text = actor->unk9C;
        if (text != NULL && *text != 0 && !(actor->unk24 & 0x100000)) {
            func_80069D68(text, (u32) actor->unk1C >> 31, found->unk14 & 0x3FFF, actor);
        }
        arg0->unk18 = found;
        arg0->unk1C = found->unk8;
    }
    return 1;
}

u8 func_80060238(UnkStruct_800600E8 *arg0, s32 dt, UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *other, u8 arg4) {
    UnkStruct_800A2300 *e;
    UnkStruct_8002AD58 *prev;
    u8 *text;
    s32 n;

    if (D_800A8F90.unk4 - D_800A8F90.unk0 < 10) {
        return 0;
    }
    if (arg0->unk0 == NULL) {
        return 0;
    }
    if (other != NULL && other->unkC[0].unk0 != 0) {
        func_8005FFB8(arg0, other);
    }
    if (actor->unkC[0].unk0 != 0) {
        func_8005FFB8(arg0, actor);
    }
    e = arg0->unk0;
    if (e->unk0.unk1 == 0 || (arg0->unk4 & 0x100) || arg0->unk20 == 0) {
        return 0;
    }
    if (arg0->unk22 == 0) {
        if (arg0->unk26 > 0) {
            arg0->unk24 += dt;
            if (arg0->unk24 >= e->unk0.unkA) {
                if (arg0->unk4 & 0x20) {
                    arg0->unk23 = 1 - arg0->unk23;
                }
                arg0->unk26--;
                n = e->unk0.unkA;
                if (n < 0) {
                    n = -n;
                    n = (n >> 1) + (u32) func_80019668() % n;
                }
                arg0->unk22 = 1;
                arg0->unk24 -= n;
            }
        } else {
            arg0->unk24 += dt;
            if (arg0->unk24 >= e->unk0.unk8) {
                n = e->unk0.unk8;
                if (n < 0) {
                    n = -n;
                    n = (n >> 1) + (u32) func_80019668() % n;
                }
                arg0->unk24 -= n;
                if (arg0->unk24 > e->unk0.unkA) {
                    arg0->unk24 = e->unk0.unkA;
                }
                arg0->unk26 = e->unk0.unk6;
            }
        }
        if (arg0->unk22 == 0) {
            if (arg0->unk4 & 0x4000) {
                arg0->unk16 -= dt;
                if (arg0->unk16 < 0) {
                    arg0->unk16 = 0;
                }
            }
            return 0;
        }
    }
    if (arg0->unk6 != 0) {
        prev = arg0->unk18;
        if (prev != NULL) {
            if (prev->unk8 != arg0->unk1C) {
                arg0->unk18 = NULL;
            }
            if (arg0->unk18 != NULL && func_8004E5F0(actor, arg0->unk18, arg0->unkA * 16, arg0->unk10) < 0) {
                arg0->unk18 = NULL;
            }
            if (prev != NULL && arg0->unk18 == NULL && (arg0->unk4 & 0x8000)) {
                text = actor->unk9C;
                if (text != NULL && *text != 0 && !(actor->unk24 & 0x100000)) {
                    func_80069D68(text, (u32) actor->unk1C >> 31, 0, actor);
                }
            }
        }
        if (arg0->unk18 == NULL || (arg0->unk4 & 0x4000)) {
            if (!func_800600E8(arg0, dt, actor)) {
                if (!(arg0->unk4 & 0x4000) || arg0->unk18 == NULL) {
                    return 0;
                }
            }
        }
    }
    return func_8005F6E8(arg0, actor, other, arg4);
}

s32 func_8006062C(u32 angle) {
    s32 sin;
    s32 cos;

    if (angle >= 0x800) {
        return -0x10000;
    }
    func_8001846C(angle, &sin, &cos);
    return cos;
}

void func_80060668(UnkStruct_80060668 *rec, UnkStruct_800600E8 *arg1) {
    if (rec->unk0 < 0) {
        arg1->unk0 = NULL;
        return;
    }
    arg1->unk0 = &D_800A2300[func_8005FF70(rec->unk0)];
    arg1->unk4 = rec->unk2;
    arg1->unk6 = rec->unk5;
    arg1->unk8 = rec->unk6;
    arg1->unk7 = rec->unk4;
    arg1->unkC = func_8006062C((s16) rec->unk8 / 2);
    arg1->unk10 = func_8006062C((s16) rec->unkA / 2);
    arg1->unkA = rec->unkC;
    arg1->unk14 = (rec->unkE << 12) / 218;
    arg1->unk16 = 0;
    arg1->unk20 = arg1->unk0->unk0.unk2;
    arg1->unk18 = NULL;
    arg1->unk1C = 0;
    arg1->unk22 = 0;
    arg1->unk23 = 0;
    arg1->unk24 = arg1->unk0->unk0.unkA;
    arg1->unk26 = arg1->unk0->unk0.unk6;
}

void func_800607B8(UnkStruct_800607B8 *arg0) {
    arg0->unk6 = arg0->unk6 / 300;
    if (arg0->unk8 != 0) {
        arg0->unk8 = (arg0->unk8 << 8) / 300;
    }
    arg0->unkC = (arg0->unkC << 12) / 218;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060838);

void func_800609F4(void) {
    D_8009F7F8 = 0;
}

void func_80060A00(void) {
    D_8009F7F8 = 0;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_80060A0C);

u32 func_80060DD8(u32 state) {
    u32 b17;
    u32 b16;
    s32 i;

    b17 = 0x20000;
    b16 = 0x10000;
    for (i = 9; i >= 0; i--) {
        state <<= 1;
        state ^= (state & 0x4000) >> 3;
        state ^= (state & 0x800) >> 5;
        state ^= (state & b17) >> 2;
        state ^= (state & b16) >> 16;
    }
    return state;
}

void func_80060E28(void) {
    UnkStruct_80060E28 *table;

    table = func_80017EBC(sizeof(UnkStruct_80060E28), 2);
    D_8009F800 = table;
    table->unk0 = 0;
}

void func_80060E50(void) {
    func_800181D4(D_8009F800);
}

void func_80060E74(UnkStruct_80019C38 *entry) {
    UnkStruct_80060E74 *sac;
    UnkStruct_80060F34 *list;
    UnkStruct_80019CA0 *chunk;
    u32 i;

    func_80019A74(entry);
    D_8009F800->unk4[D_8009F800->unk0++] = entry;
    sac = (UnkStruct_80060E74 *) func_80019CA0(entry->unk0, entry->unk20, 0x74534143, entry->unk1C);
    entry->unk4.unk1 = sac;
    entry->unk8 = NULL;
    sac->unk16 = 0;
    sac->unkC *= 5;
    if (sac->unkC < 0) {
        sac->unk14 = sac->unkC = -sac->unkC;
    } else {
        sac->unk14 = (u32) func_80019668() % sac->unkC;
    }
    sac->unk18 = entry->unk38;
    sac->unk1C = sac->unk18 + entry->unk30;
    chunk = func_80019CA0(entry->unk0, entry->unk20, 0x6152534C, entry->unk1C);
    sac->unk20.unk8 = (UnkStruct_8002A5F4 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4);
    sac->unk20.unk4 = (UnkStruct_80060F34 *) &chunk->unk8;
    list = sac->unk20.unk4;
    list->unk0 = (u32) (chunk->unk4 - sizeof(UnkStruct_80019CA0)) / sizeof(UnkStruct_80060FAC);
    for (i = 0; i < list->unk0; i++) {
        if (list->unk4[i].unk4.unk0 != 0) {
            list->unk4[i].unk4.unk1 = func_80019BF0(list->unk4[i].unk0, list->unk4[i].unk4.unk0);
        }
    }
    sac->unk20.unk0 = func_8002AE54(sac->unk20.unk8->unk4);
    sac->unk20.unkC = entry;
}

#ifdef NON_MATCHING
/* 38 differing words (us 38, eu 38, de 38): a1/a2 and v1/a0 swapped (D_8009F9EC and the record, the counts and the kind) */
void func_80061020(UnkStruct_8002AD58 *actor) {
    UnkStruct_80019C38 **p;
    UnkStruct_80060E74 *sac;
    UnkStruct_8002A5F4 *rec;
    UnkStruct_800471C4 *counts;
    s32 n;
    s32 id;

    id = actor->unk14;
    p = D_8009F800->unk4;
    for (n = D_8009F800->unk0; n > 0; n--) {
        sac = (*p++)->unk4.unk1;
        if (sac->unk20.unk8->unk0.unk1 != id) {
            continue;
        }
        sac->unk16--;
        if (D_8009FA94->unk5C != 1) {
            continue;
        }
        rec = sac->unk20.unk8;
        if (D_8009F9EC != NULL) {
            counts = NULL;
            if (D_8009F9EC->unk0.unk0.unk18 != rec->unk1C) {
                counts = D_8009FA58[0]->unkAC;
            }
        } else if (rec->unk1C == D_8009FA58[0]->unk0.unk18) {
            counts = D_8009FA58[0]->unkAC;
        } else {
            counts = D_8009FA58[1]->unkAC;
        }
        switch (rec->unk1D) {
        case 1:
            if (counts != NULL) {
                counts->unk0[0]++;
                goto clear;
            }
            if (D_8009F9EC != NULL) {
                D_8009F9EC->unk134->unk28[0]++;
            }
            break;
        case 2:
            if (counts != NULL) {
                counts->unk0[2]++;
                goto clear;
            }
            if (D_8009F9EC != NULL) {
                D_8009F9EC->unk134->unk28[2]++;
            }
            break;
        case 3:
            if (counts != NULL) {
                counts->unk0[4]++;
                goto clear;
            }
            if (D_8009F9EC != NULL) {
                D_8009F9EC->unk134->unk28[4]++;
            }
            break;
        case 4:
            if (counts != NULL) {
                counts->unk0[6]++;
            clear:
                if (D_8009F9EC != NULL) {
                    D_8009F9EC->unk134->unk18 = 0;
                }
                break;
            }
            if (D_8009F9EC != NULL) {
                D_8009F9EC->unk134->unk28[6]++;
            }
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_80061020);
#endif

void func_8006125C(UnkStruct_80019C38 *entry, s32 arg1) {
    UnkStruct_80060E74 *sac;
    UnkStruct_8002A5F4 *rec;
    UnkStruct_800471C4 *counts;
    UnkStruct_80047088 *player;

    sac = entry->unk4.unk1;
    if (func_80069D68(sac->unk18, 0, -1, NULL) == 0) {
        return;
    }
    if (sac->unk12 > 0) {
        sac->unk12--;
    }
    sac->unk16++;
    if (D_8009FA94->unk5C == 1) {
        rec = sac->unk20.unk8;
        if (D_8009F9EC != NULL && D_8009F9EC->unk0.unk0.unk18 == rec->unk1C) {
            counts = NULL;
        } else {
            player = D_8009FA58[0];
            if (player == NULL || rec->unk1C != player->unk0.unk18) {
                player = D_8009FA58[1];
                if (player == NULL || rec->unk1C != player->unk0.unk18) {
                    goto done;
                }
            }
            counts = player->unkAC;
        }
        switch (rec->unk1D) {
        case 1:
            if (counts != NULL) {
                counts->unk0[1]++;
            } else {
                D_8009F9EC->unk134->unk28[1]++;
            }
            break;
        case 2:
            if (counts != NULL) {
                counts->unk0[3]++;
            } else {
                D_8009F9EC->unk134->unk28[3]++;
            }
            break;
        case 3:
            if (counts != NULL) {
                counts->unk0[5]++;
            } else {
                D_8009F9EC->unk134->unk28[5]++;
            }
            break;
        case 4:
            if (counts != NULL) {
                counts->unk0[7]++;
            } else {
                D_8009F9EC->unk134->unk28[7]++;
            }
            break;
        }
    }
done:
    func_8004D4F8(&sac->unk20);
    func_80069D68(sac->unk1C, 0, -1, NULL);
}

#ifdef NON_MATCHING
/* 8 differing words (us 8, eu 8, de 8): the registers of the two counts' updates */
void func_800614BC(UnkStruct_80019C38 *entry, s32 msg, s32 arg) {
    UnkStruct_80060E74 *sac = entry->unk4.unk1;
    u16 flags;

    switch (msg) {
    case 0x46:
        if (arg != 0) {
            if (sac->unk10 & 1) {
                sac->unk10 &= ~1;
                sac->unk14 = 0;
            }
            return;
        }
        flags = sac->unk10 | 1;
        break;
    case 0x47:
        if (sac->unk16 >= sac->unkE || sac->unk12 == 0) {
            return;
        }
        if (arg != 0) {
            flags = sac->unk10;
            sac->unk10 = (flags & 0xF0FF) | ((((flags >> 8) & 0xF) + 1) << 8);
            return;
        }
        flags = (sac->unk10 & 0xFFF) | ((sac->unk10 + 0x1000) & 0xF000);
        break;
    default:
        return;
    }
    sac->unk10 = flags;
}
#else
INCLUDE_ASM("asm/nonmatchings/48F14", func_800614BC);
#endif

void func_8006158C(s32 key, s32 msg, s32 arg) {
    UnkStruct_80019C38 **p;
    UnkStruct_80019C38 *entry;
    s32 n;

    p = D_8009F800->unk4;
    for (n = D_8009F800->unk0; n > 0; n--) {
        entry = *p++;
        if (entry->unk4.unk1->unk20.unk8->unk0.unk1 == key) {
            func_800614BC(entry, msg, arg);
            return;
        }
    }
}

void func_80061600(s32 kind, s32 msg, s32 arg) {
    UnkStruct_80019C38 **p;
    UnkStruct_80019C38 *entry;
    s32 n;

    p = D_8009F800->unk4;
    for (n = D_8009F800->unk0; n > 0; n--) {
        entry = *p++;
        if (entry->unk4.unk1->unk20.unk8->unk1D == kind) {
            func_800614BC(entry, msg, arg);
        }
    }
}

void func_800616A0(s32 dt) {
    UnkStruct_80019C38 **p;
    UnkStruct_80019C38 *entry;
    UnkStruct_80060E74 *sac;
    s32 n;
    s32 i;
    u16 flags;

    p = D_8009F800->unk4;
    for (n = D_8009F800->unk0; n > 0; n--) {
        entry = *p++;
        sac = entry->unk4.unk1;
        for (i = (sac->unk10 >> 8) & 0xF; i > 0; i--) {
            func_8006125C(entry, 1);
        }
        for (i = sac->unk10 >> 12; i > 0; i--) {
            func_8006125C(entry, 0);
        }
        flags = sac->unk10;
        sac->unk10 = flags & 0xFF;
        if (sac->unk16 < sac->unkE && sac->unk12 != 0 && !(flags & 1)) {
            sac->unk14 -= dt;
            if (sac->unk14 < 0) {
                sac->unk14 += sac->unkC;
                func_8006125C(entry, 1);
            }
        }
    }
}
