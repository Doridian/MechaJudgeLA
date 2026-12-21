#include "common.h"
#include "psyq/libc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "game/fixed.h"
#include "game/model.h"
#include "game/object.h"
#include "game/player.h"
#include "14FA8.h"
#include "1ADB4.h"
#include "228E4.h"
#include "2B10C.h"
#include "2FD70.h"
#include "356F8.h"
#include "39C00.h"
#include "3D084.h"
#include "4214.h"
#include "48F14.h"
#include "51FD8.h"
#include "550BC.h"
#include "5A31C.h"
#include "64904.h"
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
static UnkStruct_8005A654 **D_8009F7D8; /* the strips func_8005A414 loads */
static s32 D_8009F7DC; /* how many */
/* The round map func_8005AB8C draws: what is up on it (sine and cosine),
   and its middle. */
static s32 D_8009F7E0;
static s32 D_8009F7E4;
static UnkStruct_8009F7E8 D_8009F7E8;
static SVECTOR D_8009F7F0; /* what func_8005B934 returns */
s32 D_8009F7F8;
UnkStruct_80060E28 *D_8009F800;

UnkStruct_8006F898 D_8009F36C = { 0x00007F00 };
u32 D_8009F370 = 0;
UnkStruct_8002AD58 *D_8009F374 = NULL;
UnkStruct_8006F898 D_8009F378 = { 0x08087F00 };

UnkStruct_8009AF3C D_8009AF3C = {
    { 1, 2 },
    {
        { -0x40, 0, 0, 0 },
        { 0x40, 0, 0, 0 },
        { 0x40, 0, -0x80, 0 },
        { -0x40, 0, -0x80, 0 },
        { -0x80, 0, 0, 0 },
        { 0, 0, 0x80, 0 },
        { 0x80, 0, 0, 0 },
    },
};

UnkStruct_80014C64 D_8009AF78 = {
    0x7F7F7F00, 0x7F7F7F00, 0x40, 0x40, { { 0xCF, 0xB1, 0xE2, 0xF0 } }, 9, { 0, 0, 0 }, 3,
};

UnkStruct_8009AF94 D_8009AF94[3] = {
    { { 0xD7, 0x16, 0xE3, 0x34 } }, { { 0xE5, 0x16, 0xF0, 0x34 } }, { { 0xF2, 0x16, 0xFE, 0x34 } },
};

UnkStruct_8005A0C4 D_8009AFA0 = { 300, 300, 0x600000 / 300, 300 / 3, 2, { 0, 0x14 }, 0xE };

UnkStruct_8009AFB4 D_8009AFB4[3] = { { 0x18, -3 }, { 0x1E, 0 }, { 0x18, 3 } };

UnkStruct_8001C214 D_8009AFC0[5] = {
    { { 12, 16, 56, 1 } }, { { 12, 71, 56, 1 } }, { { 12, 17, 1, 54 } }, { { 67, 17, 1, 54 } }, { { 13, 17, 54, 54 } },
};

/* Commons in the .bss. */
UnkStruct_8003BE2C D_800A22A0; /* the pool of UnkStruct_8005B934s */
UnkStruct_8003BE2C D_800A22B0; /* of UnkStruct_8005CA04s */
UnkStruct_8005B3D4 D_800A22C0;
UnkStruct_8005D3FC *D_800A22F0[4]; /* the shields */
UnkStruct_800A2300 D_800A2300[1];


void func_80058714(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *data;
    s32 i;

    obj->unk0.unk8 &= ~0x800000;
    obj->unkDC->unk0.unk8 &= ~0x800000;
    obj->unk0.unk19 &= 0xF;
    data = obj->unkAC;
    obj->unk0.unk28.unk4.unk24 = data->unkC4;
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    func_80017668(&obj->unk0.unk28, 0, &obj->unkDC->unk0.unk28.unk4.unk24);
    obj->unkB0 = data->unkD2;
    if (obj->unkB0 < 0) {
        obj->unkB0 = -obj->unkB0;
        data->unk2FD = 1;
        data->unkAD = 1;
    } else {
        data->unk2FD = 0;
        data->unkAD = 0;
    }
    obj->unkB4 = 0;
    obj->unkB2 = 0;
    obj->unkC4 = NULL;
    obj->unk0.unk24 &= ~0x3000010;
    obj->unkDC->unk0.unk24 &= ~0x3000000;
    data->unkC0 = 0;
    obj->unk0.unk1C = obj->unk0.unk1E;
    func_8005A190(data, 0, obj->unk0.unk1C);
    func_8006BE90(obj, 0, -1, 0);
    func_8006BE90(obj, 1, -1, 0);
    func_8006BE90(obj, 2, -1, 0);
    for (i = 2; i >= 0; i--) {
        data->unk8A[i] = 0;
    }
    func_80051AF8(obj);
    if (obj->unk0.unk98 != NULL) {
        func_80069D68(obj->unk0.unk98, 0, -1, &obj->unk0);
    }
}

s32 func_800588D4(UnkStruct_80047088 *obj, s32 dt) {
    s32 ground;
    s32 flags;
    UnkStruct_800471C4 *data;
    s32 which;
    s32 n;
    s32 hurt;
    s32 m;

    obj->unkAC->unk2FC = -1;
    func_8005A190(obj->unkAC, 0, obj->unk0.unk1C);
    if (obj->unk0.unkC[0].unk0 != 0) {
        func_800585B8(obj);
    }
    if (obj->unkAC->unkDE != 0
        && func_80066F78(&obj->unk0.unk28.unk4.unk24, 0, NULL, &ground) > obj->unk0.unk28.unk4.unk24.unk4 + 0x3800) {
        func_80058378(obj, obj->unk0.unk1C + 1, 0);
    }
    if (obj->unkAC->unk31A > 0) {
        obj->unkAC->unk31A -= dt;
    }
    if (obj->unkAC->unk318 > 0) {
        obj->unkAC->unk318 -= dt;
        if (obj->unkAC->unk318 <= 0) {
            obj->unk0.unk24 &= ~0xA5;
            obj->unkDC->unk0.unk24 &= ~0xA5;
            func_80058714(obj);
        }
        return 0;
    }
    n = dt + obj->unkB6;
    obj->unkB6 = n & 7;
    data = obj->unkAC;
    n >>= 3;
    m = dt + obj->unkB7;
    obj->unkB7 = m & 1;
    m >>= 1;
    which = data->unkC1;
    if (D_8009FA94->unk5C == 1) {
        data->unk20[2 + data->unkAD] += dt;
        if (obj->unkAC->unk20[1] == 0 && D_8009FA94->unk84[which] > 0) {
            obj->unkAC->unk20[1] = D_8009FAA4;
        }
    }
    if (which < 2) {
        if (D_8009FA00 == 4) {
            func_800576A8(&data->unk30, which);
            hurt = func_800586D4(obj, dt, n, &flags);
            if (flags & 1) {
                UnkStruct_8003D680 def;

                def.unk49 = 0x40;
                def.unk44 = &obj->unkDC->unk0.unk28;
                func_800402DC(&obj->unk0, 4, &def, 1, NULL);
                func_80046C84(0x15, obj);
            }
            if (hurt != 0) {
                UnkStruct_8003C9FC hit;

                hit.unk0 = obj->unk0.unk14;
                hit.unk6 = 1;
                hit.unk4 = hurt;
                hit.unk8 = &obj->unk0;
                func_800584BC(0xE, obj, (uintptr_t) &hit, 0, 0);
            }
        }
        if (data->unk6C == NULL) {
            func_8006C34C(obj, 1);
        }
    }
    func_80010750(&obj->unk0.unk28.unk4);
    func_80010234(&obj->unk0.unk28.unk0->unk34->unk8[obj->unk0.unk28.unk48].unk0, &obj->unk0.unk28.unk34, 1);
    func_80057E40(obj->unkDC, dt);
    func_8006C3E0(obj, dt);
    if (D_8009FA00 == 4) {
        func_80055E10(obj, dt);
    }
    func_800569EC(obj, dt, m);
    if (data->unk324 > 0) {
        data->unk324 -= dt;
    }
    if (data->unk326 > 0) {
        data->unk326 -= dt;
    }
    return 0;
}

void func_80058C3C(UnkStruct_80019CA0 *chunks, UnkStruct_80044610 *pos, UnkStruct_80047088 *obj) {
    UnkStruct_8004D444 make;
    UnkStruct_8005EB74 rec;
    UnkStruct_80017994 *view;

    make.unk0 = func_80036E6C;
    make.unk4 = NULL;
    make.unk8 = &rec.unk0;
    make.unkC = NULL;
    rec.unk0.unk0.unk1 = obj->unk0.unk14 | 0x8000;
    if (obj->unk0.unk16 == 0x12) {
        rec.unk0.unk0.unk1 |= 0x4000;
    }
    rec.unk0.unk1D = obj->unk0.unk17;
    rec.unk0.unk1C = obj->unk0.unk18;
    rec.unk0.unk14 = 9;
    rec.unk0.unk4 = 7;
    rec.unk0.unk18 = 1;
    rec.unk0.unk1A = 0;
    rec.unk0.unk1E = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk38 = 0;
    rec.unk0.unk1F = 0;
    rec.unk34 = 0xA000;
    rec.unk24 = chunks;
    rec.unk3C = 0;
    rec.unk48 = 0;
    rec.unk40 = 0;
    rec.unk44 = &obj->unk0;
    rec.unk0.unk20 = 0;
    rec.unk0.unk8 = *pos;
    view = D_8009F9E4;
    func_80017B60(obj->unkAC->unkAC);
    func_8005E624((func_80019668() & 0xF) | 0xE0, &rec.unk28, pos, &D_8009F9E4->unk0, rec.unk34);
    D_8009F9E4 = view;
    func_8004D444(&make);
}

void func_80058D78(UnkStruct_80047088 *obj) {
    UnkStruct_8002AD58 *by;
    UnkStruct_80047088 *other;
    s32 first;

    first = obj->unkAC->unkDE == 0;
    obj->unkAC->unkDE = 0;
    if (func_8002A810(&obj->unk0, 0, first) == 0) {
        return;
    }
    if (first) {
        func_80058C3C(obj->unkEC, &obj->unkDC->unk0.unk28.unk34, obj);
        func_800402DC(&obj->unk0, 3, NULL, 1, NULL);
        func_800402DC(&obj->unkDC->unk0, 9, NULL, 1, NULL);
        if (D_8009FA94->unk5C == 1) {
            func_80046C84(0x41, obj);
        }
    }
    obj->unk0.unk8 |= 0x800000;
    obj->unkDC->unk0.unk8 |= 0x800000;
    if (D_8009FA94->unk5C == 1) {
        obj->unkAC->unk318 = first ? 1200 : 150;
        obj->unk0.unk24 |= 0xA5;
        obj->unkDC->unk0.unk24 |= 0xA5;
        obj->unk0.unk1C = obj->unkDC->unk0.unk1C = obj->unk0.unk1E;
        if (obj->unk0.unk20 != 0 && !(obj->unk0.unk24 & 0x40000)) {
            func_8003BA50(&obj->unk0, 0);
        }
        if (obj->unkDC->unk0.unk20 != 0 && !(obj->unkDC->unk0.unk24 & 0x40000)) {
            func_8003BA50(&obj->unkDC->unk0, 0);
        }
        if (obj->unkAC->unk20[0] == 0) {
            obj->unkAC->unk20[0] = D_8009FAA4;
        }
        obj->unkAC->unk0[11]++;
        if (obj->unk0.unk8C != 0) {
            by = func_8004D664(obj->unk0.unk8C & 0x3FFFFFFF);
            if (D_8009FA0C == 1) {
                if (by != NULL && D_8009F9EC != NULL && D_8009F9EC->unk14 == (by->unk14 & 0x3FFF)) {
                    D_8009F9EC->unk134->unk28[10]++;
                    D_8009F9EC->unk134->unk18 = 0;
                }
            } else {
                other = D_8009FA58[(s8) (obj->unkAC->unkC1 ^ 1)];
                if (other != NULL && (by->unk14 & 0x3FFF) == other->unk0.unk14) {
                    other->unkAC->unk0[10]++;
                }
            }
        }
    } else {
        if (D_8009FA00 != 5) {
            func_80025CFC(obj);
        }
        func_8005A190(obj->unkAC, 0, obj->unk0.unk1C);
        obj->unk0.unk4 = func_800578B4;
        obj->unkDC->unk0.unk4 = func_800578E4;
    }
}

s32 func_8005908C(s32 msg, UnkStruct_80047088 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8003C9FC *hit;
    s32 n;

    switch (msg) {
    case 1:
        return sizeof(UnkStruct_80047088);
    case 2:
        func_800579D4(obj, (UnkStruct_8003AA94 *) arg2, arg3);
        /* fallthrough */
    case 3:
    done:
        return 0;
    case 10:
        return obj->unkC4 != (UnkStruct_8002AD58 *) arg2 && obj->unkDC != (UnkStruct_80052D7C *) arg2;
    case 6:
        return func_800588D4(obj, arg2);
    case 4:
        func_80058D78(obj);
        goto done;
    case 5:
        if (obj->unkAC != NULL) {
            func_800181D4(obj->unkAC);
            obj->unkAC = NULL;
        }
        goto done;
    case 9:
        hit = (UnkStruct_8003C9FC *) arg2;
        if (hit->unk8 != &obj->unk0) {
            n = func_8002AD58(msg, &obj->unk0, arg2, arg3);
            if (n > 0) {
                obj->unkDC->unk0.unk24 |= 0x2000000;
                obj->unk0.unk1C += n;
                func_80058378(obj, n, hit->unk8 != NULL ? hit->unk8->unk8 : 0);
            }
        }
        goto done;
    case 11:
    case 14:
        return func_800584BC(msg, obj, arg2, arg3, 0);
    default:
        return func_8002AD58(msg, &obj->unk0, arg2, arg3);
    }
}

void func_8005920C(UnkStruct_80052D7C *obj, UnkStruct_8003AA94 *def, s32 arg2) {
    UnkStruct_8005920C *rec;

    func_8002AD58(2, &obj->unk0, (uintptr_t) def, arg2);
    rec = (UnkStruct_8005920C *) def->unk8.unk0;
    obj->unkB4 = rec->unk24;
    func_80013BD8(&obj->unk0.unk28, obj->unkB4->unkE0, 0);
    obj->unk0.unk28.unk4A |= 0x30;
    func_80044988(obj->unk0.unk28.unk0->unk10, &obj->unkA0, 1, 0);
    obj->unk0.unk74 = 0;
    obj->unk0.unk28.unk4.unk24 = rec->unk0.unk8;
    obj->unk0.unk24 = (obj->unk0.unk24 & ~0x40000000) | 0xA20210;
}

INCLUDE_ASM("asm/nonmatchings/48F14", func_800592D0);

void func_800596C4(UnkStruct_80047088 *obj) {
    UnkStruct_80044610 from;
    UnkStruct_80044610 to;
    UnkStruct_8003CF6C *gun;
    UnkStruct_8009AF94 *tex;
    u32 r;

    if (obj->unkAC->unk2FC >= 0) {
        gun = &obj->unkAC->unk178[obj->unkAC->unk2FC];
        func_80017668(gun, 0, &from);
        to.unk0 = from.unk0 + ((gun->unk4.unk0.unk0[2].unk0 << 4) >> 8);
        to.unk4 = from.unk4 + ((gun->unk4.unk0.unk0[2].unk4 << 4) >> 8);
        to.unk8 = from.unk8 + ((gun->unk4.unk0.unk0[2].unk8 << 4) >> 8);
        r = func_80019668();
        tex = &D_8009AF78.unk10;
        *tex = D_8009AF94[r % 3];
        func_80014C64(&from, &to, &D_8009AF78, r / 3);
    }
}

void func_800597C0(UnkStruct_80052D7C *obj) {
    UnkStruct_80044610 pos;
    UnkStruct_8001047C screen;
    SVECTOR v;
    u8 flag;
    UnkStruct_80047088 *player;
    UnkStruct_800471C4 *data;
    s32 groups;
    s32 frames;
    s32 step;
    s32 i;

    player = obj->unkB4;
    if (player->unkAC->unk318 > 0) {
        return;
    }
    data = player->unkAC;
    func_80013AA0(player->unk0.unk92, data->unk324 > 0 ? (D_8009FAA4 & 0xFF) >> 2 : player->unk0.unk93);
    groups = 1;
    if (data->unkBC != 0) {
        groups = 5;
    }
    if (data->unkBC != 0x10000) {
        groups |= 2;
    }
    func_80017508(&player->unk0.unk28, &player->unk0.unk24, groups);
    groups = 1;
    if (data->unkBC != 0) {
        groups = 0xB;
    }
    if (data->unkBC != 0x10000) {
        groups |= 4;
    }
    func_80017508(&obj->unk0.unk28, &obj->unk0.unk24, groups);
    func_80017508(&data->unk178[0], &obj->unk0.unk24, 1);
    func_80017508(&data->unk178[1], &obj->unk0.unk24, 1);
    func_80013AA0(0, 0);
    func_80017508(&data->unk210, &obj->unk0.unk24, 1);
    func_800592D0(player);
    step = 0;
    frames = data->unk210.unk0->unk8->unkC;
    for (i = 0; i < 2; i++) {
        D_8009F36C.unk1[1] = (data->unk210.unk0->unk8->unkD + step) % frames * 0xFF / frames;
        D_8009F36C.unk1[2] = 0;
        D_8009F36C.unk1[3] = 0;
        func_80017668(&data->unk210, D_8009AF3C.unk0[i], &pos);
        pos.unk0 -= D_8009F9E4->unk58.unk24.unk0;
        pos.unk4 -= D_8009F9E4->unk58.unk24.unk4;
        pos.unk8 -= D_8009F9E4->unk58.unk24.unk8;
        v.vx = pos.unk0 >> 4;
        v.vy = pos.unk4 >> 4;
        v.vz = pos.unk8 >> 4;
        func_80010820(&D_8009F9E4->unk28.unk0);
        func_8001010C(&v, (SVECTOR *) &screen, 1);
        if (func_80019D90((SVECTOR *) &screen, 0x700) == 2) {
            func_8001047C(&v, &screen, &flag, 1);
            func_8001484C((SVECTOR *) &screen, D_8009F36C.unk0, D_8009F370, 4, 0x70, 0x200, 0);
            step += frames >> 1;
        }
    }
    func_800596C4(obj->unkB4);
}

s32 func_80059ABC(s32 msg, UnkStruct_80052D7C *obj, uintptr_t arg2, s32 arg3) {
    switch (msg) {
    case 1:
        return sizeof(UnkStruct_80052D7C);
    case 2:
        func_8005920C(obj, (UnkStruct_8003AA94 *) arg2, arg3);
        return 0;
    case 9:
        return 0;
    case 6:
        return 0;
    case 10:
        return obj->unkB4 != (UnkStruct_80047088 *) arg2;
    case 3:
        if (!(obj->unkB4->unk0.unk24 & 0x20)) {
            func_800597C0(obj);
            return 5;
        }
        return 0;
    case 11:
    case 14:
        return func_800584BC(msg, obj->unkB4, arg2, arg3, 1);
    case 4:
        if (D_8009FA94->unk5C == 1) {
            return 0;
        }
        /* fallthrough */
    default:
        return func_8002AD58(msg, &obj->unk0, arg2, arg3);
    }
}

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
    sprintf(path, "%s_%c%d.dem", name, players + '@', D_8009FA84);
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

u8 func_8005A2BC(UnkStruct_8005A654 **strips, s32 count) {
    UnkStruct_8009F77C *out;
    s32 i;
    s32 j;
    u32 x;
    s32 y;

    out = func_80017EBC(count * sizeof(UnkStruct_8005A2BC) + sizeof(s32), 2);
    if (out == NULL) {
        return 0;
    }
    out->unk0 = count;
    for (i = 0; i < count; i++) {
        out->unk4[i].unk0 = strips[i]->unk2;
        out->unk4[i].unk1 = func_800195F0(strips[i]->unk3);
        y = strips[i]->unk5;
        x = strips[i]->unk4 >> 4;
        out->unk4[i].unk8 = strips[i]->unk8;
        for (j = 0; j < out->unk4[i].unk0; j++) {
            strips[i]->unk8[j].unk6 += 0x80;
            strips[i]->unk8[j].unk7 = (x << 6) | y;
            x++;
            if (x == 4) {
                x = 0;
                y++;
            }
        }
    }
    func_8004979C(out);
    return 1;
}

void func_8005A414(UnkStruct_80019C38 *entry) {
    RECT rect;
    RECT rest;
    u32 *data; /* the chunk, its strips, their data */
    s32 count;
    s32 size;
    s32 i;
    s32 j;
    s32 x;
    s32 y;

    data = (u32 *) entry->unk0;
    count = ((UnkStruct_80019CA0 *) data)->unk8;
    if (count > 0) {
        D_8009F7DC = count;
        D_8009F7D8 = func_80017EBC(count * sizeof(UnkStruct_8005A654 *), 2);
        data += 3;
        if (D_8009F7D8 != NULL) {
            for (i = 0; i < count; i++) {
                size = ((UnkStruct_8005A414 *) data)->unk2 * sizeof(UnkStruct_8005A654_2);
                D_8009F7D8[i] = func_80017EBC(size + 8, 2);
                *(u32 *) D_8009F7D8[i] = *data;
                memcpy(D_8009F7D8[i]->unk8, ((UnkStruct_8005A414 *) data)->unk4, size);
                size += 4;
                data = (u32 *) ((u8 *) data + size);
            }
            data += 2;
            x = 0;
            y = 0;
            for (i = 0; i < count; i++) {
                D_8009F7D8[i]->unk4 = x;
                D_8009F7D8[i]->unk5 = y;
                for (j = 0; j < D_8009F7D8[i]->unk2; j++) {
                    rect.x = x + 0x140;
                    rect.y = y + 0x1E0;
                    rect.w = 16;
                    rect.h = 1;
                    LoadImage(&rect, data);
                    DrawSync(0);
                    x += 16;
                    data += 8;
                    if (x == 64) {
                        x = 0;
                        y++;
                    }
                }
            }
            rest.x = 0x140;
            rest.y = 0;
            rest.w = 64;
            rest.h = 0x1E0;
            LoadImage(&rest, data + 2);
            DrawSync(0);
            if (func_8005A2BC(D_8009F7D8, count)) {
                goto done;
            }
        }
    }
    func_8005A220();
done:
    func_800181D4(entry);
}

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

void func_8005A740(s32 x, s32 angle, s32 colour) {
    s32 sin;
    s32 cos;
    LINE_F2 *p;

    func_8001846C(angle, &sin, &cos);
    p = &NEW_PRIM()->f2;
    SET_TAG(p, 3);
    SET_COLOUR(p, 0x40808080);
    p->x0 = (x + cos * 24) >> 16;
    p->y0 = (sin * 24 + 0x2C0000) >> 16;
    p->x1 = (x + cos * 30) >> 16;
    p->y1 = (sin * 30 + 0x2C0000) >> 16;
}

void func_8005A828(s32 x, s32 angle, s32 colour) {
    s32 sin;
    s32 cos;
    POLY_F3 *p;
    DVECTOR *v;
    s32 i;

    func_8001846C(angle, &sin, &cos);
    p = &NEW_PRIM()->f3;
    v = (DVECTOR *) &p->x0;
    SET_TAG(p, 4);
    SET_COLOUR(p, colour | 0x20000000);
    for (i = 0; i < 3; i++) {
        v[i].vx = (x + (cos * D_8009AFB4[i].unk0 - sin * D_8009AFB4[i].unk2)) >> 16;
        v[i].vy = (sin * D_8009AFB4[i].unk0 + cos * D_8009AFB4[i].unk2 + 0x2C0000) >> 16;
    }
}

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

void func_8005AB8C(UnkStruct_80047088 *obj, UnkStruct_80044610 *pos, UnkStruct_80044610 *dir) {
    UnkStruct_8009FA90 *p;
    s32 x;
    s32 y;
    s32 left;
    s32 i;
    u32 flags;
    UnkStruct_800426A8 *map;

    D_8009F7E8.unk4 = pos->unk0;
    D_8009F7E8.unk0 = pos->unk8;
    left = 0;
    func_8001846C(-0x400 - func_80018580(dir->unk8, dir->unk0) * 16, &D_8009F7E0, &D_8009F7E4);
    if (obj->unkAC->unkC1 != 0) {
        left = 80;
    }
    if (obj->unkAC->unk310 == 0) {
        DR_TPAGE *tp;
        SPRT *b;

        tp = &NEW_PRIM()->tpage;
        setlen(tp, 1);
        tp->code[0] = 0xE100069E;
        setaddr(tp, 0);
        TAKE_PRIM(p);
        p->sprt.code = 0x66;
        setRGB0(&p->sprt, 0x80, 0x80, 0x80);
        p->sprt.x0 = left + 12;
        p->sprt.y0 = 16;
        p->sprt.u0 = 0xC7;
        p->sprt.v0 = 0x94;
        p->sprt.w = 56;
        p->sprt.h = 56;
        setaddr(&p->sprt, 0);
        setlen(&p->sprt, 4);
        p->sprt.clut = D_800A8E80[9] >> 16;
        b = &NEW_PRIM()->sprt;
        *b = p->sprt;
    } else {
        s32 j;
        s32 r = 0x40;
        s32 g = 0x28;
        s32 bl = 0;
        UnkStruct_8001C214 *rect = D_8009AFC0;

        for (j = 0; j < 5; j++, rect++) {
            if (j == 4) {
                r = 0x10;
                g = 0x18;
                bl = 0x28;
            }
            p = NEW_PRIM();
            setaddr(&p->rect, 0);
            setlen(&p->rect, 3);
            p->rect.code = 0x62;
            setRGB0(&p->rect, r, g, bl);
            p->tile.unk8.unk0[0] = rect->unk0[0];
            p->tile.unk8.unk0[1] = rect->unk0[1];
            p->rect.x0 += left;
        }
    }
    if (obj->unkAC->unk310 != 0) {
        for (i = 0; i < 2 && D_8009FA58[i] != NULL; i++) {
            if (!(D_8009FA58[i]->unk0.unk24 & 0x20)) {
                func_800694C8(&x, &y, D_8009FA58[i]->unk0.unk28.unk4.unk24.unk8, D_8009FA58[i]->unk0.unk28.unk4.unk24.unk0);
                x += left;
                func_8001C214(0xFFFF, (x + 13) * 2, (y + 17) * 2, 4, 4, 0);
            }
        }
        if (D_8009F9EC != NULL && D_8009FA94->unk5C == 1) {
            func_800694C8(&x, &y, D_8009F9EC->unk50.unk8, D_8009F9EC->unk50.unk0);
            x += left;
            func_8001C214(0xFFFF, (x + 13) * 2, (y + 17) * 2, 4, 4, 0);
        }
        map = obj->unkAC->unk300;
        if (map != NULL) {
            flags = map->unkA4;
            if (flags & 0x492492) {
                for (i = 0; i < 8; i++) {
                    if (flags & 2) {
                        s32 colour;

                        func_800694C8(&x, &y, map->unkB0[i].unk0.unk0 << 9, map->unkB0[i].unk0.unk2 << 9);
                        colour = D_800A6F60[map->unkA8[i] & 0x1F];
                        p = NEW_PRIM();
                        x += left;
                        SET_TAG(&p->rect, 3);
                        SET_COLOUR(&p->rect, colour | 0x60000000);
                        p->rect.x0 = x + 13;
                        p->rect.y0 = y + 17;
                        *(s32 *) &p->rect.w = 0x20002;
                    }
                    flags >>= 3;
                }
            }
        }
    } else if (obj->unk0.unk24 & 0x10) {
        func_8001C214(0xFFFF, 78, 86, 4, 4, 0);
    }
}

s32 func_8005B088(UnkStruct_80044610 *pos, s32 colour, s32 arg2, s32 arg3) {
    UnkStruct_8009FA90 *p;
    s32 a;
    s32 b;
    s32 dz;
    s32 dx;
    s32 x;
    s32 sum;

    dz = pos->unk8 - D_8009F7E8.unk0;
    a = ((dz >> 31) + dz) ^ (dz >> 31);
    if (a > 0x25555) {
        return 0;
    }
    dx = pos->unk0 - D_8009F7E8.unk4;
    b = ((dx >> 31) + dx) ^ (dx >> 31);
    if (b > 0x25555) {
        return 0;
    }
    if (a < b) {
        a ^= b;
        b ^= a;
        a ^= b;
    }
    if ((a >> 1) < b) {
        sum = a + b;
        sum = (sum << 6) + (sum << 3) + (sum << 1) + a + (b << 5);
        b = a - b;
        a = sum >> 7;
    }
    sum = a + (b >> 2) - (b >> 6);
    if (sum > 0x25555) {
        return 0;
    }
    b = MUL_FIXED16(D_8009F7E0, dz) + MUL_FIXED16(D_8009F7E4, dx);
    b += b >> 1;
    b >>= 12;
    x = MUL_FIXED16(D_8009F7E4, dz) - MUL_FIXED16(D_8009F7E0, dx);
    x += x >> 1;
    x >>= 12;
    if (arg3 == 0) {
        SPRT *sprt = &NEW_PRIM()->sprt;

        SET_TAG(sprt, 4);
        SET_COLOUR(sprt, colour | 0x66000000);
        sprt->x0 = (x + (arg2 * 2 + 0x35)) >> 1;
        sprt->y0 = (b + 0x56) >> 1;
        sprt->w = 3;
        sprt->h = 3;
        sprt->u0 = 0x80;
        sprt->v0 = 0xC9;
        sprt->clut = D_800A8E80[9] >> 16;
    } else if (arg3 == 1) {
        POLY_F3 *f3 = &NEW_PRIM()->f3;

        SET_TAG(f3, 4);
        SET_COLOUR(f3, colour | 0x20000000);
        f3->x0 = (x + (arg2 * 2 + 0x38)) >> 1;
        f3->y0 = (b + 0x54) >> 1;
        f3->x1 = (x + (arg2 * 2 + 0x40)) >> 1;
        f3->y1 = (b + 0x5C) >> 1;
        f3->x2 = (x + (arg2 * 2 + 0x30)) >> 1;
        f3->y2 = (b + 0x5C) >> 1;
    } else {
        POLY_F4 *f4 = &NEW_PRIM()->f4;

        SET_TAG(f4, 5);
        SET_COLOUR(f4, colour | 0x28000000);
        f4->x0 = (x + (arg2 * 2 + 0x38)) >> 1;
        f4->y0 = (b + 0x52) >> 1;
        f4->x1 = (x + (arg2 * 2 + 0x3E)) >> 1;
        f4->y1 = (b + 0x58) >> 1;
        f4->x2 = (x + (arg2 * 2 + 0x32)) >> 1;
        f4->y2 = (b + 0x58) >> 1;
        f4->x3 = (x + (arg2 * 2 + 0x38)) >> 1;
        f4->y3 = (b + 0x5E) >> 1;
    }
    return 1;
}

void func_8005B3D4(s32 dt) {
    UnkStruct_8003C9FC hit;
    UnkStruct_80073590 *from;

    if (D_800A22C0.unk28 < 0) {
        return;
    }
    if (D_800A22C0.unk0 != NULL && D_800A22C0.unk8 != D_800A22C0.unk0->unk8) {
        D_800A22C0.unk0 = NULL;
    }
    if (D_800A22C0.unk4 != NULL && D_800A22C0.unkC != D_800A22C0.unk4->unk8) {
        D_800A22C0.unk4 = NULL;
    }
    D_800A22C0.unk28 -= dt;
    if (D_800A22C0.unk28 < 0 && D_800A22C0.unk4 != NULL && D_800A22C0.unk0 != NULL) {
        from = func_80073500(&D_800A22C0.unk1C, 0, 0x100, 0);
        func_8007377C(from, func_80073500(&D_800A22C0.unk10, 0, 0x100, 0), 4, 1, 0xFF, 0x60, 0, 0x800, 0, 0, 0, 0, 0, 1);
        if (func_8001A4E8(&D_800A22C0.unk10, &D_800A22C0.unk0->unk28.unk34) <
            (D_800A22C0.unk2C + (s16) D_800A22C0.unk0->unk28.unk46) * 16) {
            hit.unk4 = D_800A22C0.unk2A;
            hit.unk6 = 8;
            hit.unk0 = D_800A22C0.unk4->unk14;
            hit.unk8 = D_800A22C0.unk4;
            D_800A22C0.unk0->unk4(0xE, D_800A22C0.unk0, (uintptr_t) &hit, 0);
        }
    }
}

void func_8005B5A0(UnkStruct_8005B934 *elem, UnkStruct_8002AD58 *actor, UnkStruct_800754B8 *node) {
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

void func_8005B6A8(UnkStruct_800762B0 *obj, UnkStruct_8005B934 *elem) {
    UnkStruct_800754B8 *piece;
    UnkStruct_800754B8 *prev;
    UnkStruct_8002AD58 *actor;
    UnkStruct_80044610 d;
    UnkStruct_8003D680 def;
    s32 i;

    if (obj->unk0.unk20->unk4 != 0x57) {
        return;
    }
    prev = NULL;
    for (piece = (UnkStruct_800754B8 *) obj->unk64.unk4; piece != NULL; piece = piece->unk0) {
        if (!(elem->unk2A & 8) && piece->unk12 <= 0) {
            func_8005B5A0(elem, elem->unk4, piece);
            for (i = 0; i < D_800A8F90.unk0; i++) {
                actor = D_800A8F90.unk8[i];
                if (actor->unk8 > 0) {
                    if ((elem->unk8->unk14 != actor->unk14 && !(actor->unk24 & 0x80) && elem->unk8->unk18 != actor->unk18 &&
                         actor->unk16 != 2 && actor->unk16 != 7 && actor->unk16 != 0xF) ||
                        actor->unk16 == 0x19) {
                        d.unk0 = actor->unk28.unk34.unk0 - elem->unk8->unk28.unk34.unk0;
                        d.unk4 = actor->unk28.unk34.unk4 - elem->unk8->unk28.unk34.unk4;
                        d.unk8 = actor->unk28.unk34.unk8 - elem->unk8->unk28.unk34.unk8;
                        if ((((d.unk0 >> 31) + d.unk0) ^ (d.unk0 >> 31)) < 0x10000 &&
                            (((d.unk4 >> 31) + d.unk4) ^ (d.unk4 >> 31)) < 0x10000 &&
                            (((d.unk8 >> 31) + d.unk8) ^ (d.unk8 >> 31)) < 0x10000) {
                            func_8005B5A0(elem, actor, piece);
                        }
                    }
                }
            }
        }
        if (prev != NULL) {
            if (func_800684AC(&prev->unk4, &piece->unk4, &def.unk10, 0, 1)) {
            hit:
            piece->unk18 |= 1;
            def.unk49 = 5;
            def.unk0 = piece->unk10 * 16;
            func_800402DC(NULL, elem->unk1E, &def, func_8003BF50(elem->unk8), NULL);
            return;
            }
        } else if (func_800684AC(&elem->unk2C, &piece->unk4, &def.unk10, 0, 1)) {
            goto hit;
        }
        prev = piece;
    }
}

s32 func_8005B934(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3) {
    UnkStruct_8005B934 *elem;
    UnkStruct_8003CF6C *model;
    UnkStruct_80044610 *from;
    UnkStruct_80044610 d;
    s32 x;
    s32 y;
    s32 z;
    s32 speed;

    switch ((u32) msg) {
    case 3:
        if (obj->unk20->unk4 == 0x57) {
            ((UnkStruct_800762B0 *) obj)->unk8E = (((UnkStruct_800762B0 *) obj)->unk8E & ~8) | 1;
            obj->unk10 &= ~4;
            x = ((UnkStruct_800762B0 *) obj)->unk9A[0];
            y = ((UnkStruct_800762B0 *) obj)->unk9A[1];
            z = ((UnkStruct_800762B0 *) obj)->unk9A[2];
            obj->unk1C->unk48->unk0.unk0->unk28 = (u32) SquareRoot12(((x * x) >> 8) + ((y * y) >> 8) + ((z * z) >> 8)) >> 2;
        }
        break;
    case 1:
        if (obj->unk20->unk4 == 0x57) {
            UnkStruct_8005B934 *hit = obj->unk1C->unk48->unk0.unk0;
            if (hit->unk18 >= 0) {
                hit->unk18 -= arg2;
                if (hit->unk18 < 0) {
                    hit->unk2A |= 2;
                    if (obj != NULL) {
                        obj->unk24(8, obj, 0, 0);
                    }
                    break;
                }
            }
            if (hit->unk8 == NULL) {
                hit->unk2A |= 2;
                obj->unkF |= 1;
                break;
            }
            func_8005B6A8((UnkStruct_800762B0 *) obj, hit);
        }
        break;
    case 2:
        obj->unk1C->unk48->unk0.unk0->unk2A |= 1;
        break;
    case 4:
        if (arg3 == 1) {
            from = (UnkStruct_80044610 *) arg2;
            elem = obj->unk1C->unk48->unk0.unk0;
            model = NULL;
            if (obj->unk1C != NULL) {
                model = obj->unk1C->unk34;
            }
            if (elem->unk8 != NULL && model != NULL) {
                speed = elem->unk8->unk84 * 16;
                if (elem->unk4 != NULL) {
                    d.unk0 = elem->unk4->unk28.unk34.unk0 - from->unk0;
                    d.unk4 = elem->unk4->unk28.unk34.unk4 - from->unk4;
                    d.unk8 = elem->unk4->unk28.unk34.unk8 - from->unk8;
                    func_8001A180(&d);
                    D_8009F7F0.vz = ((func_8001AB00(&d, &model->unk4.unk0.unk0[2]) >> 4) * elem->unk28) >> 12;
                    D_8009F7F0.vy = ((func_8001AB00(&d, &model->unk4.unk0.unk0[1]) >> 4) * elem->unk28) >> 12;
                    D_8009F7F0.vx = ((func_8001AB00(&d, &model->unk4.unk0.unk0[0]) >> 4) * elem->unk28) >> 12;
                    D_8009F7F0.vz += ((func_8001AB00(&elem->unk8->unk78, &model->unk4.unk0.unk0[2]) >> 4) * speed) >> 12;
                } else {
                    D_8009F7F0.vz = ((func_8001AB00(&elem->unk8->unk78, &model->unk4.unk0.unk0[2]) >> 4) * speed) >> 12;
                    D_8009F7F0.vx = D_8009F7F0.vy = 0;
                    D_8009F7F0.vz += elem->unk28;
                }
            } else {
                D_8009F7F0.vx = 0;
                D_8009F7F0.vy = 0;
                D_8009F7F0.vz = elem->unk28;
            }
            return (s32) &D_8009F7F0;
        }
        break;
    }
    return 0;
}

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

void func_8005BDE4(UnkStruct_8002AD58 *owner, s32 arg1, UnkStruct_8002AD58 *target, UnkStruct_8003CF6C *model, u8 index,
                   UnkStruct_800607B8 *def) {
    UnkStruct_80044610 pos;
    UnkStruct_80044610 d;
    UnkStruct_8003D680 make;
    UnkStruct_8005B934 *elem;
    s32 i;
    s32 table;
    u8 near;

    for (i = 0; i < D_8009FA0C; i++) {
        func_80069580(i, &pos);
        d.unk0 = model->unk34.unk0 - pos.unk0;
        d.unk4 = model->unk34.unk4 - pos.unk4;
        d.unk8 = model->unk34.unk8 - pos.unk8;
        if (func_8001A100(&d) < 0x20000) {
            near = 1;
        }
    }
    if (!near) {
        return;
    }
    elem = func_8005BCD4(&D_800A22A0, owner);
    if (elem == NULL) {
        elem = (UnkStruct_8005B934 *) func_8003BEF0(&D_800A22A0);
        if (elem != NULL) {
            elem->unk8 = owner;
            elem->unkC = arg1;
            elem->unk4 = target;
            if (elem->unk8 != NULL) {
                elem->unk14 = elem->unk8->unk8;
            }
            if (target != NULL) {
                elem->unk10 = target->unk8;
            }
            make.unk49 = 0;
            if (model != NULL) {
                make.unk44 = model;
                make.unk49 = 0x40;
            }
            if ((s8) index >= 0) {
                make.unk48 = index;
                make.unk49 |= 0x20;
                func_80017668(model, (s8) index, &elem->unk2C);
            }
            table = func_8003BF50(owner);
            D_800A6578[table][def->unkF].unk0.unk0 &= ~4;
            elem->unk20.unk4 = func_8005B934;
            elem->unk20.unk0.unk0 = elem;
            elem->unk18 = 50;
            if (func_800402DC(owner, def->unkF, make.unk49 != 0 ? &make : NULL, table, &elem->unk20) == NULL) {
                elem->unk2A = 1;
                return;
            }
            elem->unk1C = def->unk0;
            elem->unk1E = def->unkE;
            elem->unk2A = 0;
        }
    } else {
        elem->unk18 = 50;
        elem->unk4 = target;
        if (target != NULL) {
            elem->unk10 = target->unk8;
        }
    }
}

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

void func_8005C184(UnkStruct_80044610 *pos, s32 arg1, UnkStruct_8005CA04 *node) {
    UnkStruct_8003D680 def;
    UnkStruct_8003C14C *obj;
    UnkStruct_8002AD58 *actor;

    if (--node->unk29 >= 0) {
        return;
    }
    def.unk49 = 5;
    def.unk0 = arg1;
    def.unk10 = *pos;
    D_8009F374 = node->unk8;
    obj = func_800402DC(NULL, node->unk1E, &def, func_8003BF50(node->unk8), NULL);
    if (obj != NULL) {
        actor = node->unk8;
        if (actor != NULL) {
            if (actor->unk16 == 1) {
                if (((UnkStruct_80047088 *) actor)->unkAC != NULL) {
                    if (((UnkStruct_80047088 *) actor)->unkAC->unkC1 == 0) {
                        obj->unk10 |= 8;
                    } else {
                        obj->unk10 |= 0x10;
                    }
                }
            } else if (actor->unk16 == 0x12) {
                if (((UnkStruct_80052D7C *) actor)->unkB4->unkAC != NULL) {
                    if (((UnkStruct_80052D7C *) actor)->unkB4->unkAC->unkC1 == 0) {
                        obj->unk10 |= 8;
                    } else {
                        obj->unk10 |= 0x10;
                    }
                }
            }
        }
    }
    D_8009F374 = NULL;
    node->unk29 = 5;
}

u8 func_8005C2C8(UnkStruct_8005CA04 *node, s32 value) {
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

void func_8005C344(UnkStruct_8003C14C *made, UnkStruct_8005CA04 *node) {
    UnkStruct_800762B0 *obj;
    UnkStruct_8003D680 def;
    UnkStruct_80044610 dir;
    UnkStruct_80044610 to;
    UnkStruct_800754B8 *first;
    UnkStruct_800754B8 *last;
    UnkStruct_800754B8 *piece;
    UnkStruct_8002AD58 *actor;
    s32 dist;
    s32 r;
    s32 along;
    s32 i;
    s32 limit;

    if (made->unk20->unk4 != 0x57) {
        return;
    }
    obj = (UnkStruct_800762B0 *) made;
    last = first = (UnkStruct_800754B8 *) obj->unk64.unk4;
    if (first == NULL) {
        return;
    }
    while (last->unk0 != NULL) {
        last = last->unk0;
    }
    if (first->unk0 != NULL) {
        UnkStruct_80044610 hitAt;
        s32 dx;
        s32 dz;
        s32 dx2;
        s32 dz2;

        if (func_800684AC(&node->unk2C, &last->unk4, &hitAt, 0, 1) != 0) {
            dx = hitAt.unk0 - node->unk2C.unk0;
            def.unk10.unk4 = hitAt.unk4 - node->unk2C.unk4;
            dz = hitAt.unk8 - node->unk2C.unk8;
            def.unk10.unk0 = dx;
            def.unk10.unk8 = dz;
            dist = SquareRoot12(func_80019FCC((VECTOR *) &def.unk10)) * 4 >> 4;
            dx2 = first->unk4.unk0 - node->unk2C.unk0;
            def.unk10.unk4 = first->unk4.unk4 - node->unk2C.unk4;
            dz2 = first->unk4.unk8 - node->unk2C.unk8;
            def.unk10.unk0 = dx2;
            def.unk10.unk8 = dz2;
            dist -= SquareRoot12(func_80019FCC((VECTOR *) &def.unk10)) * 4 >> 4;
            if (dist < 0) {
                if (node->unk28 & 2) {
                    first->unk18 |= 1;
                    return;
                }
                first->unk4 = hitAt;
                first->unk0->unk18 |= 1;
                func_8005C184(&hitAt, first->unk10 * 16, node);
                return;
            }
            for (piece = (UnkStruct_800754B8 *) obj->unk64.unk4; piece != NULL && dist >= 0; piece = piece->unk0) {
                dist -= obj->unk90;
            }
            if (piece != NULL) {
                last = piece;
                if (last->unk0 != NULL) {
                    last->unk0->unk18 |= 1;
                    func_8005C184(&hitAt, first->unk10 * 16, node);
                }
                last->unk4 = hitAt;
            }
        }
    } else {
        UnkStruct_80044610 hitAt;

        if (func_800684AC(&node->unk2C, &first->unk4, &hitAt, 0, 1) != 0) {
            if (node->unk28 & 2) {
                first->unk18 |= 1;
            } else {
                first->unk4 = hitAt;
            }
            func_8005C184(&hitAt, first->unk10 * 16, node);
        }
    }
    if (!(node->unk28 & 8) && first != last) {
        for (i = 0; i < D_800A8F90.unk0; i++) {
            actor = D_800A8F90.unk8[i];
            if (node->unk8->unk14 != actor->unk14 && actor->unk8 > 0) {
                limit = 0x14000;
                r = (s16) actor->unk28.unk46 + last->unk10;
                r = (r * r) >> 8;
                dir.unk0 = last->unk4.unk0 - first->unk4.unk0;
                dir.unk4 = last->unk4.unk4 - first->unk4.unk4;
                dir.unk8 = last->unk4.unk8 - first->unk4.unk8;
                if ((((dir.unk0 >> 31) + dir.unk0) ^ (dir.unk0 >> 31)) < limit &&
                    (((dir.unk4 >> 31) + dir.unk4) ^ (dir.unk4 >> 31)) < limit &&
                    (((dir.unk8 >> 31) + dir.unk8) ^ (dir.unk8 >> 31)) < limit) {
                    func_8001A180(&dir);
                    to.unk0 = actor->unk28.unk34.unk0 - last->unk4.unk0;
                    to.unk4 = actor->unk28.unk34.unk4 - last->unk4.unk4;
                    to.unk8 = actor->unk28.unk34.unk8 - last->unk4.unk8;
                    along = func_8001AB00(&to, &dir);
                    if (along >= 0) {
                        def.unk10 = last->unk4;
                        near:
                        if (func_80019FCC((VECTOR *) &to) < r && !func_8005C2C8(node, (s32) actor)) {
                            UnkStruct_8003C9FC hit;
                            UnkStruct_8003C14C *burst;
                            UnkStruct_8002AD58 *owner;

                            hit.unk6 = node->unk2B;
                            hit.unk4 = node->unk1C;
                            hit.unk0 = node->unk8->unk14;
                            hit.unk8 = node->unk8;
                            actor->unk4(0xE, actor, (uintptr_t) &hit, 0);
                            def.unk49 = 5;
                            def.unk0 = last->unk10 * 16;
                            D_8009F374 = node->unk8;
                            burst = func_800402DC(NULL, node->unk1E, &def, func_8003BF50(node->unk8), NULL);
                            if (burst != NULL) {
                                owner = node->unk8;
                                if (owner != NULL) {
                                    if (owner->unk16 == 1) {
                                        if (((UnkStruct_80047088 *) owner)->unkAC != NULL) {
                                            if (((UnkStruct_80047088 *) owner)->unkAC->unkC1 == 0) {
                                                burst->unk10 |= 8;
                                            } else {
                                                burst->unk10 |= 0x10;
                                            }
                                        }
                                    } else if (owner->unk16 == 0x12) {
                                        if (((UnkStruct_80052D7C *) owner)->unkB4->unkAC != NULL) {
                                            if (((UnkStruct_80052D7C *) owner)->unkB4->unkAC->unkC1 == 0) {
                                                burst->unk10 |= 8;
                                            } else {
                                                burst->unk10 |= 0x10;
                                            }
                                        }
                                    }
                                }
                            }
                            D_8009F374 = NULL;
                        }
                    } else {
                        UnkStruct_80044610 from;

                        from.unk0 = actor->unk28.unk34.unk0 - first->unk4.unk0;
                        from.unk4 = actor->unk28.unk34.unk4 - first->unk4.unk4;
                        from.unk8 = actor->unk28.unk34.unk8 - first->unk4.unk8;
                        if (func_8001AB00(&from, &dir) <= 0) {
                            continue;
                        }
                        def.unk10.unk0 = last->unk4.unk0 + MUL_FIXED16(dir.unk0, along);
                        def.unk10.unk4 = last->unk4.unk4 + MUL_FIXED16(dir.unk4, along);
                        def.unk10.unk8 = last->unk4.unk8 + MUL_FIXED16(dir.unk8, along);
                        to.unk0 = actor->unk28.unk34.unk0 - def.unk10.unk0;
                        to.unk4 = actor->unk28.unk34.unk4 - def.unk10.unk4;
                        to.unk8 = actor->unk28.unk34.unk8 - def.unk10.unk8;
                        goto near;
                    }
                }
            }
        }
    }
}

s32 func_8005CA04(s32 msg, UnkStruct_8003C14C *obj, s32 arg2, s32 arg3) {
    UnkStruct_8005CA04 *node;

    switch ((u32) msg) {
    case 3:
        if (obj->unk20->unk4 == 0x57) {
            ((UnkStruct_800762B0 *) obj)->unk8E = (((UnkStruct_800762B0 *) obj)->unk8E & ~8) | 1;
        }
        obj->unk10 |= 1;
        break;
    case 1:
        if (obj->unk20->unk4 == 0x57) {
            node = obj->unk1C->unk48->unk0.unk1;
            if (node->unk18 >= 0) {
                node->unk18 -= arg2;
                if (node->unk18 < 0) {
                    node->unk28 |= 2;
                    if (obj != NULL) {
                        obj->unk24(8, obj, 0, 0);
                    }
                }
            }
            if (node->unk8 == NULL) {
                node->unk28 |= 2;
                obj->unkF |= 1;
            }
            func_8005C344(obj, node);
        }
        break;
    case 2:
        obj->unk1C->unk48->unk0.unk1->unk28 |= 1;
        break;
    }
    return 0;
}

UnkStruct_8005CA04 *func_8005CB80(UnkStruct_8003BE2C *pool, UnkStruct_8002AD58 *actor) {
    UnkStruct_8005CA04 *node;

    for (node = (UnkStruct_8005CA04 *) pool->unk4; node != NULL; node = node->unk0) {
        if (node->unk8 == actor && !(node->unk28 & 2)) {
            return node;
        }
    }
    return NULL;
}

void func_8005CBCC(UnkStruct_8002AD58 *owner, s32 arg1, UnkStruct_8002AD58 *target, UnkStruct_8003CF6C *model, s8 index,
                   UnkStruct_800607B8 *def) {
    UnkStruct_8003D680 make;
    UnkStruct_80044610 d;
    UnkStruct_8005CA04 *node;
    s32 table;

    node = func_8005CB80(&D_800A22B0, owner);
    if (node == NULL) {
        make.unk49 = 0xC;
        if (model == NULL || index < 0) {
            return;
        }
        node = (UnkStruct_8005CA04 *) func_8003BEF0(&D_800A22B0);
        if (node == NULL) {
            return;
        }
        func_80017668(model, index, &make.unk10);
        node->unk2C = make.unk10;
        if (target != NULL) {
            if (def->unk6 > 0) {
                func_8005E2A0(&make.unk10, &d, def->unk6 * 16, def->unkA * 16, &target->unk28.unk34, &target->unk78, target->unk84);
            } else {
                d.unk0 = target->unk28.unk34.unk0 - make.unk10.unk0;
                d.unk4 = target->unk28.unk34.unk4 - make.unk10.unk4;
                d.unk8 = target->unk28.unk34.unk8 - make.unk10.unk8;
                func_8001A180(&d);
            }
            func_800193F8(&d, (UnkStruct_800188D0 *) make.unk1C);
        } else {
            s32 t = model->unk4.unk0.unk0[0].unk0;

            make.unk1C[1] = model->unk4.unk0.unk0[0].unk4;
            make.unk1C[2] = model->unk4.unk0.unk0[0].unk8;
            make.unk1C[3] = model->unk4.unk0.unk0[1].unk0;
            make.unk1C[4] = model->unk4.unk0.unk0[1].unk4;
            make.unk1C[5] = model->unk4.unk0.unk0[1].unk8;
            make.unk1C[6] = model->unk4.unk0.unk0[2].unk0;
            make.unk1C[7] = model->unk4.unk0.unk0[2].unk4;
            make.unk1C[8] = model->unk4.unk0.unk0[2].unk8;
            make.unk1C[0] = t;
        }
        D_800A6578[func_8003BF50(owner)][def->unkF].unk0.unk0 &= ~4;
        table = func_8003BF50(owner);
        D_800A6578[table][def->unkF].unk0.unk0 |= 1;
        node->unk20.unk0.unk1 = node;
        node->unk20.unk4 = func_8005CA04;
        if (func_800402DC(NULL, def->unkF, make.unk49 != 0 ? &make : NULL, table, &node->unk20) == NULL) {
            node->unk28 = 1;
            return;
        }
        node->unk2B = def->unk13;
        node->unk1C = def->unk0;
        node->unk8 = owner;
        node->unk1E = def->unkE;
        node->unk28 = 0;
        node->unk2A = 0;
        if (node->unk8 != NULL) {
            node->unk14 = node->unk8->unk8;
        }
        node->unk29 = 0;
    }
    node->unk18 = 150;
    node->unk4 = target;
    if (target != NULL) {
        node->unk10 = target->unk8;
    }
}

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
                if (((UnkStruct_80047088 *) actor)->unkAC[0].unk8A[which] > 0) {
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
            if (player->unkAC->unk8A[shield->unk54] > 0) {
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

    func_8005B3D4(dt);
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

    D_800A22C0.unk28 = -1;
    func_8003BE2C(&D_800A22A0, sizeof(UnkStruct_8005B934), 10);
    func_8003BE2C(&D_800A22B0, sizeof(UnkStruct_8005CA04), 10);
    for (i = 3; i >= 0; i--) {
        D_800A22F0[i] = NULL;
    }
    D_8009F374 = NULL;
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

void func_8005E47C(UnkStruct_800607B8 *def, UnkStruct_80019CA0 *chunks, UnkStruct_80044610 *pos,
                   UnkStruct_80044610 *dir, UnkStruct_8002AD58 *owner, UnkStruct_8002AD58 *target, s32 flags,
                   u8 arg7, u8 arg8, s16 arg9, u8 arg10, s32 arg11) {
    UnkStruct_8004D444 make;
    UnkStruct_8005E47C rec;

    make.unk0 = func_80036624;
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
    func_8004D444(&make);
}

void func_8005E624(s32 speed, UnkStruct_80044610 *out, UnkStruct_80044610 *from, UnkStruct_80044610 *to, s32 gravity) {
    s32 dir[2];
    s32 turn[2];
    s32 dist;
    s32 up;
    s32 range;
    s32 k;
    s32 t;
    s32 v;

    dir[0] = to->unk0 - from->unk0;
    dir[1] = to->unk8 - from->unk8;
    dist = func_8001A7AC(dir);
    if (dist < 2) {
        dist = 2;
    }
    up = to->unk4 - from->unk4;
    range = speed * 300;
    k = (s32) DIVU_FIXED16(MUL_FIXED16(gravity, dist), MUL_FIXED16(range, range)) / 2;
    v = k + DIV_FIXED16(up, dist);
    t = 0x10000 - MUL_FIXED16(k, v) * 4;
    if (t < 0) {
        t = 0;
    } else {
        t = SquareRoot12(t) * 4;
    }
    t += 0x10000;
    t = DIV_FIXED16(t, k * 2);
    func_8001846C((ratan2(t, 0x10000) << 12) >> 12, &turn[0], &turn[1]);
    if (turn[1] < 0) {
        turn[1] = -turn[1];
    }
    func_8001ABE0(MUL_FIXED16(turn[1], range), dir);
    out->unk0 = dir[0];
    out->unk4 = MUL_FIXED16(turn[0], range);
    out->unk8 = dir[1];
}

void func_8005E9E4(s8 arg0, UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, s32 arg5, UnkStruct_80044610 *to, s32 flags, s32 arg8) {
    UnkStruct_8004D444 make;
    UnkStruct_8005EB74 rec;
    UnkStruct_80019C38 *model;

    make.unk0 = func_80036E6C;
    make.unk4 = 0;
    make.unk8 = &rec.unk0;
    make.unkC = 0;
    rec.unk49 = arg0;
    rec.unk4A = arg8;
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
    rec.unk0.unk1E = 0;
    rec.unk0.unk22 = 0;
    rec.unk0.unk23 = 0;
    rec.unk38 = def->unk2 << 4;
    rec.unk34 = def->unkA << 4;
    rec.unk0.unk1F = 0;
    model = *entry;
    rec.unk24 = model->unk0;
    rec.unk3C = def->unk12;
    rec.unk48 = def->unkE;
    rec.unk44 = owner;
    rec.unk0.unk20 = 0;
    rec.unk40 = arg5;
    pos->unk4 += ((UnkStruct_8003CDAC *) model->unk0)->unk34->unk8[0].unkC << 4;
    rec.unk0.unk8 = *pos;
    func_8005E624(def->unk6 << 4, &rec.unk28, pos, to, rec.unk34);
    func_8004D444(&make);
}

void func_8005EB74(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, s32 arg4, s32 arg5, s32 flags) {
    UnkStruct_8004D444 make;
    UnkStruct_8005EB74 rec;

    make.unk0 = func_80036E6C;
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
    rec.unk40 = arg4;
    rec.unk0.unk8 = *pos;
    rec.unk28.unk4 = 0;
    rec.unk28.unk8 = 0;
    func_8004D444(&make);
}

void func_8005ECB8(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, s32 flags) {
    UnkStruct_8004D444 make;
    UnkStruct_8005ECB8 rec;

    make.unk0 = func_80037708;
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
    func_8004D444(&make);
}

void func_8005EE04(UnkStruct_800607B8 *def, UnkStruct_80019C38 **entry, UnkStruct_80044610 *pos,
                   UnkStruct_8002AD58 *owner, UnkStruct_80044610 *dir, u8 aimed, s32 flags) {
    UnkStruct_8004D444 make;
    UnkStruct_8005ECB8 rec;
    s32 n;

    make.unk0 = func_80037708;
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
    func_8004D444(&make);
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

void func_80060838(UnkStruct_80019C38 *entry) {
    UnkStruct_800A2300 *def;
    UnkStruct_80060F34 *list;
    s32 i;
    s32 n;
    u8 *data;

    n = D_8009F7F8++;
    data = func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C);
    def = &D_800A2300[n];
    def->unk0 = *(UnkStruct_80060838 *) (data + 0x10);
    func_800607B8(&def->unk0.unkC);
    def->unk0.unk8 = (def->unk0.unk8 << 12) / 218;
    def->unk0.unkA = (def->unk0.unkA << 12) / 218;
    list = (UnkStruct_80060F34 *) &func_80019CA0(entry->unk0, entry->unk20, 0x6152534C, entry->unk1C)->unk8;
    for (i = 0; i < 4; i++) {
        if (list->unk4[i].unk4.unk0 != 0) {
            def->unk20[i] = func_80019BF0(list->unk4[i].unk0, list->unk4[i].unk4.unk0);
        } else {
            def->unk20[i] = NULL;
        }
    }
    func_800181D4(entry);
}

void func_800609F4(void) {
    D_8009F7F8 = 0;
}

void func_80060A00(void) {
    D_8009F7F8 = 0;
}

u8 func_80060A0C(u32 word, s32 player) {
    u8 known;
    s32 before;
    s32 n;

    word = func_80060DD8(word);
    known = 1;
    switch (word) {
    case 0x11081:
    full:
        before = D_8009FA58[player]->unk0.unk1C;
        D_8009FA58[player]->unk0.unk1C = D_8009FA58[player]->unk0.unk1E;
        func_8005A0C4(D_8009FA58[player]->unkAC->unk54, D_8009FA58[player]->unk0.unk1C, D_8009FA58[player]->unk0.unk1E);
        if (D_8009FA58[player]->unk0.unk20 != 0 && !(D_8009FA58[player]->unk0.unk24 & 0x40000)) {
            func_8003BA50(&D_8009FA58[player]->unk0, before);
        }
        break;
    case 0x1ADCFED:
        if (D_8009FA94->unk5C == 1) {
            D_8009FA70 = 120;
            n = player - 1;
            D_8009FA94->unk40 = D_8009FA94->unk44 - n;
        } else {
            D_8009FA00 = 0xB;
            D_8009FA94->unk40 = D_8009FA94->unk44;
        }
        break;
    case 0x16499A4:
        if (D_8009FA0C == 1 && D_8009FA58[0] != NULL) {
            D_8009FA58[0]->unk0.unk92 = 0x80 - D_8009FA58[0]->unk0.unk92;
        }
        break;
    case 0x31F78DF:
        D_8009FA8C[player] = 1;
        break;
    case 0x1BD6EFD:
        func_8006BE90(D_8009FA58[player], 0, -1, 0);
        break;
    case 0x3449B84:
        func_8006BE90(D_8009FA58[player], 1, -1, 0);
        break;
    case 0x58E758:
        func_8006BE90(D_8009FA58[player], 2, -1, 0);
        break;
    case 0x32D496D:
        func_8006BDFC(D_8009FA58[player], 0);
        break;
    case 0x4F464F:
        func_8006BDFC(D_8009FA58[player], 1);
        break;
    case 0x63A563:
        func_8006BDFC(D_8009FA58[player], 2);
        break;
    case 0xFEDAE5DA:
        D_8009FA58[player]->unkAC->unkDF |= 1;
        break;
    case 0xF8F778:
        D_8009FA94->unk64[D_8009FA58[player]->unkAC->unkC1] += 200;
        break;
    case 0xA9CF51C:
        D_8009FA58[player]->unk0.unk1E = 0x7FFF;
        goto full;
    default:
        known = 0;
        break;
    }
    return known ^ 1;
}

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
            if (D_8009F9EC->unk18 != rec->unk1C) {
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
        if (D_8009F9EC != NULL && D_8009F9EC->unk18 == rec->unk1C) {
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
