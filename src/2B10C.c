#include "common.h"
#include "game/fixed.h"
#include "game/object.h"
#include "14FA8.h"
#include "2B10C.h"
#include "228E4.h"
#include "2FD70.h"
#include "30BD0.h"
#include "34DB0.h"
#include "356F8.h"
#include "39C00.h"
#include "3B290.h"
#include "3D084.h"
#include "4214.h"
#include "48F14.h"
#include "550BC.h"
#include "5CCC4.h"
#include "5F2F0.h"
#include "64904.h"
#include "text0.h"
#include "A874.h"
#include "A16C.h"

/* .sdata: 2FD70's and 30BD0's too, one file with this one in the original
   (docs/LAYOUT.md, "Objects") */
UnkStruct_8003FD74 *D_8009F30C = NULL;
s32 D_8009F310 = 0; /* which of D_800A7040's tables */
UnkStruct_8003C14C *D_8009F314 = NULL; /* the objects func_8003E984 made */
s32 D_8009F318 = 0; /* how many UnkStruct_80040E60 there are (30BD0) */
u8 D_8009F31C = 0; /* 1 while func_8003BAE4 runs */
static UnkStruct_8003C980 *D_8009F320 = NULL;
/* func_800410BC's settings, set by func_800413EC and func_80041428 for one
   call (30BD0). */
s32 D_8009F324 = 0; /* the inner radius: nearer is not hit */
u8 D_8009F328 = 0; /* 1: only ahead (func_80041428) */
u8 D_8009F329 = 0; /* 1: only near in height; 2: not below either (func_800413EC) */

/* .bss */
BSS UnkStruct_800A0C70 *D_800A0C70[0x100];
BSS UnkStruct_8003C14C *D_800A1070[7];
BSS UnkStruct_8009AA38 D_800A1090;

/* Commons */
UnkStruct_800A6578 D_800A6578[2][0x100];
UnkStruct_8003C2A4 *D_800A7040[2][0x100];

UnkStruct_8003A90C *func_8003A90C(UnkStruct_8003A90C *entry, s32 key) {
    UnkStruct_8003A90C *found;
    s32 d;

    found = NULL;
    while ((d = key - entry->unk3) < 0 || d >= entry->unk4) {
        if (entry->unk7 & 0x80) {
            goto done;
        }
        entry++;
    }
    found = entry;
done:
    return found;
}

void func_8003A960(UnkStruct_8003BA50 *arg0, UnkStruct_8003CDAC *mesh, s32 index) {
    UnkStruct_8003A90C *grp;
    UnkStruct_8003A960 *faces;
    UnkStruct_8003A9A0 *e;
    s32 first;
    s32 last;
    s32 i;
    u32 *word;
    u32 bits;

    grp = mesh->unk14;
    grp += index;
    faces = mesh->unk24;
    first = grp->unk3;
    last = first + grp->unk4 - 1;
    i = faces->unk0;
    for (e = faces->unk4; i > 0; e++, i--) {
        word = &arg0->unkA8[i / 32];
        bits = *word;
        if ((bits & (1 << (i & 31)))
            && (e->unk4[0] < first || e->unk4[0] > last || e->unk4[1] < first || e->unk4[1] > last
                || e->unk4[2] < first || e->unk4[2] > last
                || (((e->unk0 >> 8) & 0xF) == 4 && (e->unk4[3] < first || e->unk4[3] > last)))) {
            *word = bits & ~(1 << (i & 31));
        }
    }
}


s32 func_8003AA94(s32 msg, UnkStruct_8003BA50 *arg1, UnkStruct_8003AA94 *arg2) {
    UnkStruct_80044610 push;
    UnkStruct_80044610 pos;
    UnkStruct_80044610 vel;
    UnkStruct_8009AA38 m;
    UnkStruct_8009AA38 mats[6];
    u16 spin;
    s16 unused;
    s32 fall;
    UnkStruct_8003AAC8 *src;
    UnkStruct_8002AD58 *from;
    s32 count;
    UnkStruct_8003CDAC *mesh;
    UnkStruct_8003B144 *p;
    UnkStruct_8003A9A0 *e;
    UnkStruct_8003A90C *g;
    UnkStruct_8009AA38 *parent;
    UnkStruct_8009AA38 *mat;
    s16 *values;
    s32 frame;
    s32 v;
    s32 first;
    s32 last;
    s32 i;
    u8 flags;
    u8 pushed;
    s32 depth;
    s32 a;
    s32 b;
    s32 c;

    src = arg2->unk8.unk1;
    from = src->unk0;
    arg1->unkC8 = ALLOC_ARRAY(12, UnkStruct_8003B144, 3);
    arg1->unk0.unk28 = from->unk28;
    arg1->unkA0 = src->unkC;
    arg1->unk0.unk22 = -1;
    arg1->unk0.unk20 = 0;
    arg1->unk0.unk21 = 0;
    arg1->unk0.unk23 = 0;
    arg1->unk0.unk24 = from->unk24;
    arg1->unk0.unk28.unk4A &= ~0x10;
    arg1->unk0.unk14 = from->unk14 | 0x800;
    arg1->unk0.unk16 = 4;
    arg1->unk0.unk92 = from->unk92;
    arg1->unk0.unk93 = from->unk93;
    arg1->unk0.unk94 = 0;
    arg1->unk0.unk98 = 0;
    arg1->unk0.unk9C = 0;
    arg1->unk0.unk84 = 0;
    arg1->unk0.unk24 = (arg1->unk0.unk24 | 0x120001D) & ~0x402000;
    for (i = 0; i < 4; i++) {
        arg1->unk0.unkC[i].unk0 = 0;
    }
    count = 0;
    mesh = arg1->unk0.unk28.unk0;
    p = arg1->unkC8;
    g = mesh->unk14;
    if (src->unk4 != NULL) {
        /* fake: *&, a plain word to the compiler: it orders the copy */
        *&mats[0].unk0.unk0[0].unk0 = D_8009AA38.unk0.unk0[0].unk0;
        mats[0].unk0.unk0[0].unk4 = D_8009AA38.unk0.unk0[0].unk4;
        mats[0].unk0.unk0[0].unk8 = D_8009AA38.unk0.unk0[0].unk8;
        mats[0].unk0.unk0[1].unk0 = D_8009AA38.unk0.unk0[1].unk0;
        mats[0].unk0.unk0[1].unk4 = D_8009AA38.unk0.unk0[1].unk4;
        mats[0].unk0.unk0[1].unk8 = D_8009AA38.unk0.unk0[1].unk8;
        mats[0].unk0.unk0[2].unk0 = D_8009AA38.unk0.unk0[2].unk0;
        mats[0].unk0.unk0[2].unk4 = D_8009AA38.unk0.unk0[2].unk4;
        mats[0].unk0.unk0[2].unk8 = D_8009AA38.unk0.unk0[2].unk8;
        mats[0].unk24.unk0 = D_8009AA38.unk24.unk0;
        mats[0].unk24.unk4 = D_8009AA38.unk24.unk4;
        mats[0].unk24.unk8 = D_8009AA38.unk24.unk8;
        values = mesh->unk18;
        frame = arg1->unk0.unk28.unk48;
        pushed = func_8004B244(src->unk4, src->unk8, &push);
        while (1) {
            p->unk0 = 0;
            p->unk2 = 0;
            p->unk4 = 0;
            p->unkC = 0;
            p->unkE = 0;
            count++;
            flags = g->unk7;
            depth = g->unk0;
            if (flags & 4) {
                a = g->unkE;
            } else {
                a = values[frame + g->unkE];
            }
            if (flags & 2) {
                b = g->unk10;
            } else {
                b = values[frame + g->unk10];
            }
            if (flags & 1) {
                c = g->unk12;
            } else {
                c = values[frame + g->unk12];
            }
            func_80018DC0(a, b, c, &m.unk0);
            if (flags & 0x20) {
                m.unk24.unk0 = g->unk8 * 16;
            } else {
                m.unk24.unk0 = values[frame + g->unk8] * 16;
            }
            if (flags & 0x10) {
                m.unk24.unk4 = g->unkA * 16;
            } else {
                m.unk24.unk4 = values[frame + g->unkA] * 16;
            }
            if (flags & 8) {
                m.unk24.unk8 = g->unkC * 16;
            } else {
                m.unk24.unk8 = values[frame + g->unkC] * 16;
            }
            parent = &mats[depth - 1];
            mat = &mats[depth];
            func_80010820(&parent->unk0);
            func_8001006C(m.unk0.unk0, mat->unk0.unk0, 4);
            mat->unk24.unk0 += parent->unk24.unk0;
            mat->unk24.unk4 += parent->unk24.unk4;
            mat->unk24.unk8 += parent->unk24.unk8;
            pos.unk0 = mat->unk24.unk0;
            pos.unk4 = mat->unk24.unk4;
            pos.unk8 = mat->unk24.unk8;
            func_8004B310(src->unk4, &pos, &push, pushed, &spin, &unused, &fall, &vel);
            p->unk6 = vel.unk0 >> 4;
            p->unk8 = vel.unk4 >> 4;
            p->unkA = vel.unk8 >> 4;
            p->unk10 = fall >> 4;
            p->unk12 = spin >> 4;
            p->unk13 = spin >> 4;
            if (g->unk7 & 0x80) {
                break;
            }
            g++;
            p++;
        }
    } else {
        while (1) {
            p->unk0 = 0;
            p->unk2 = 0;
            p->unk4 = 0;
            p->unkC = 0;
            p->unkE = 0;
            p->unk6 = func_80019668() & 0x3F;
            p->unk8 = (func_80019668() & 0xFF) + 0x100;
            p->unkA = func_80019668() & 0x3F;
            p->unk10 = -0x100;
            p->unk12 = func_80019668();
            p->unk13 = func_80019668();
            count++;
            if (g->unk7 & 0x80) {
                break;
            }
            g++;
            p++;
        }
    }
    i = func_80066F78(&arg1->unk0.unk28.unk34, 0, 0, 0);
    arg1->unkA2 = count;
    arg1->unkA4 = (i - arg1->unk0.unk28.unk34.unk4) >> 3;
    arg1->unkA1 = count;
    for (i = 0; i < 8; i++) {
        arg1->unkA8[i] = 0;
    }
    i = mesh->unk24->unk0;
    for (e = mesh->unk24->unk4; i > 0; e++, i--) {
        g = func_8003A90C(mesh->unk14, e->unk4[0]);
        first = g->unk3;
        last = first + g->unk4 - 1;
        v = e->unk4[0];
        if (v >= first && v <= last) {
            v = e->unk4[1];
            if (v >= first && v <= last) {
                v = e->unk4[2];
                if (v >= first && v <= last) {
                    v = e->unk4[3];
                    if (((e->unk0 >> 8) & 0xF) != 4 || (v >= first && v <= last)) {
                        arg1->unkA8[i / 32] |= 1 << (i & 31);
                    }
                }
            }
        }
    }
    return 0;
}


/* Moves the actor's pieces; one that falls below unkA4 stops. */
void func_8003B144(s32 arg0, UnkStruct_8003BA50 *arg1, s32 dt) {
    UnkStruct_8003B144 *p;
    s32 i;

    p = arg1->unkC8;
    for (i = 0; i < arg1->unkA2; p++, i++) {
        if (p->unk10 != 0) {
            if (p->unk2 < arg1->unkA4) {
                p->unk10 = 0;
                arg1->unkA1--;
                func_8003A960(arg1, arg1->unk0.unk28.unk0, i);
            } else {
                p->unk8 += (p->unk10 * dt) >> 8;
                p->unk0 += (p->unk6 * dt) >> 8;
                p->unk2 += (p->unk8 * dt) >> 8;
                p->unk4 += (p->unkA * dt) >> 8;
                p->unkE += (p->unk13 * dt) >> 6;
                p->unkC += (p->unk12 * dt) >> 6;
            }
        }
    }
    if (arg1->unkA1 <= 0) {
        func_8004D958(&arg1->unk0);
    }
}

/* A kind's handler (280BC makes them): the actor with pieces. */
s32 func_8003B2D0(s32 msg, UnkStruct_8003BA50 *arg1, uintptr_t arg2, s32 arg3) {
    switch (msg) {
        case 1:
            return SIZES_OF(UnkStruct_8003BA50);
        case 2:
            return func_8003AA94(msg, arg1, (UnkStruct_8003AA94 *) arg2);
        case 6:
            func_8003B144(msg, arg1, arg2);
            return 0;
        case 3:
            if (arg1->unk0.unk92 != 0 || arg1->unk0.unk93 != 0) {
                func_80013AA0(arg1->unk0.unk92, arg1->unk0.unk93);
            }
            func_800175A0(&arg1->unk0.unk28, arg1->unkA0, arg1->unkC8, arg1->unkA8);
            if (arg1->unk0.unk92 != 0 || arg1->unk0.unk93 != 0) {
                func_80013AA0(0, 0);
            }
            return 0;
        case 5:
            if (arg1->unkC8 != NULL) {
                func_800181D4(arg1->unkC8);
            }
            return 0;
        case 16:
            return 1;
    }
    return 0;
}

UnkStruct_800A6578 *func_8003B3D8(u8 index, s32 table) {
    return &D_800A6578[table][index];
}

void func_8003B3F8(UnkStruct_8003C14C *obj, u8 index, s32 table) {
    if (D_800A7040[table][index] != NULL) {
        obj->unk10 |= D_800A6578[table][index].unk0.unk0;
    }
}

/* Puts the object at the head of its kind's list of D_800A1070. */
void func_8003B44C(UnkStruct_8003C14C *arg0) {
    s32 i;

    arg0->unk0 = NULL;
    switch (arg0->unk20->unk4) {
        case 0x5D:
            i = 0;
            break;
        case 0x59:
            i = 1;
            break;
        case 0x5C:
            i = 2;
            break;
        case 0x5E:
            i = 3;
            break;
        case 0x5A:
            i = 4;
            break;
        case 0x57:
            i = 5;
            break;
        case 0x58:
            i = 6;
            break;
    }
    arg0->unk0 = D_800A1070[i];
    D_800A1070[i] = arg0;
}

u8 func_8003B4E0(u8 index, u8 slot, u8 arg2) {
    if (!(D_800A0C70[index]->unk18 & 1) && slot == 0 && arg2 != 0 && (func_80019668() & 1)) {
        return D_800A0C70[index]->unk1A;
    }
    return D_800A0C70[index]->unk4[slot].unk0;
}

u8 func_8003B5AC(u8 index, u8 slot, s32 which) {
    if (D_800A0C70[index] == NULL) {
        return 0;
    }
    switch ((u32) which) {
        case 3:
            return 0;
        case 0:
            return D_800A0C70[index]->unk4[slot].unk3;
        case 2:
            return D_800A0C70[index]->unk4[slot].unk1;
        case 1:
        default:
            return D_800A0C70[index]->unk4[slot].unk2;
    }
}

s32 func_8003B65C(s32 value, s32 max) {
    if (value <= max >> 2) {
        return 0;
    }
    if (value < max >> 1) {
        return 1;
    }
    if (value < (max * 3) >> 2) {
        return 2;
    }
    return 3;
}

void func_8003B6A4(UnkStruct_8002AD58 *arg0) {
    UnkStruct_8003FD74 *next;
    UnkStruct_8003FD74 *p;
    UnkStruct_8003FD74 *prev;
    UnkStruct_8003C14C *obj;
    s32 i;

    prev = NULL;
    for (i = 0; i < 7; i++) {
        /* fake: a do-while(0) around the list's loop: only it gives arg0 and
           prev the original's registers */
        do {
            for (obj = D_800A1070[i]; obj != NULL; obj = obj->unk0) {
                if (obj->unk1C != NULL && obj->unk1C->unk38 == 0) {
                    if (obj->unk1C->unk4.unk1.unk0 != arg0) {
                        continue;
                    }
                } else if (arg0 != NULL) {
                    continue;
                }
                if (obj->unk10 & 4) {
                    func_8003CA80(obj);
                }
            }
        } while (0);
    }
    for (p = D_8009F30C; p != NULL; p = next) {
        next = p->unk0;
        if (p->unk10 == arg0) {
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

u8 func_8003B7D8(UnkStruct_8002AD58 *arg0) {
    if (arg0->unk20 != 0 && !(arg0->unk24 & 0x40000) && D_800A0C70[arg0->unk20] != NULL) {
        return D_800A0C70[arg0->unk20]->unk1;
    }
    return 0;
}

u8 func_8003B838(UnkStruct_8002AD58 *arg0) {
    if (arg0->unk20 != 0 && !(arg0->unk24 & 0x40000) && D_800A0C70[arg0->unk20] != NULL) {
        return D_800A0C70[arg0->unk20]->unk0;
    }
    return 0;
}

void func_8003B898(u8 index, UnkStruct_8002AD58 *arg1, UnkStruct_8003D680 *arg2, u16 mask, s32 arg4) {
    u8 i;
    u8 kind;
    u8 found;
    u8 twice;

    found = 0;
    twice = arg4 == 2;
    if (arg1->unk24 & 0x40000) {
        func_800402DC(arg1, arg1->unk20, arg2, func_8003BF50(arg1), NULL);
        return;
    }
    if (D_800A0C70[index] == NULL) {
        return;
    }
    if (arg4 == 0) {
        if (D_800A0C70[index]->unk1A != 0) {
            func_800402DC(arg1, D_800A0C70[index]->unk1A, arg2, func_8003BF50(arg1), NULL);
        }
        return;
    }
    for (i = 0; i < 5; i++) {
        if (mask & 1) {
            kind = func_8003B4E0(index, i, twice);
            if (kind != 0) {
                func_800402DC(arg1, kind, arg2, func_8003BF50(arg1), NULL);
                found = 1;
            }
        }
        mask >>= 1;
    }
    if (!found) {
        kind = func_8003B4E0(index, 0, twice);
        if (kind != 0) {
            func_800402DC(arg1, kind, arg2, func_8003BF50(arg1), NULL);
        }
    }
}

void func_8003BA50(UnkStruct_8002AD58 *arg0, s32 old) {
    s32 before;
    s32 now;

    if (arg0->unk1C >= 0) {
        before = func_8003B65C(old, arg0->unk1E);
        now = func_8003B65C(arg0->unk1C, arg0->unk1E);
        if (D_800A0C70[arg0->unk20] != NULL && now != before) {
            arg0->unk24 |= 0x4000;
        }
    }
}

void func_8003BAE4(UnkStruct_8002AD58 *arg0, u16 mask) {
    u8 i;
    u8 kind;
    u8 found;
    s32 quarter;

    func_8003B6A4(arg0);
    found = 0;
    quarter = func_8003B65C(arg0->unk1C, arg0->unk1E);
    if (quarter == 3) {
        return;
    }
    D_8009F31C = 1;
    for (i = 0; i < 5; i++) {
        if (mask & 1) {
            kind = func_8003B5AC(arg0->unk20, i, quarter);
            if (kind != 0) {
                func_800402DC(arg0, kind, NULL, func_8003BF50(arg0), NULL);
                found = 1;
            }
        }
        mask >>= 1;
    }
    if (!found) {
        kind = func_8003B5AC(arg0->unk20, 0, quarter);
        if (kind != 0) {
            func_800402DC(arg0, kind, NULL, func_8003BF50(arg0), NULL);
        }
    }
    D_8009F31C = 0;
}

void func_8003BC0C(UnkStruct_8002AD58 *arg0) {
    u8 kind;

    if (arg0->unk20 != 0) {
        kind = func_8003B838(arg0);
        if (kind != 0) {
            func_800402DC(arg0, kind, NULL, func_8003BF50(arg0), NULL);
        }
    }
}

void func_8003BC7C(UnkStruct_8003BC7C *record) {
    UnkStruct_800A0C70 *entry;

    if (D_800A0C70[record->unk14] != NULL) {
        func_800181D4(D_800A0C70[record->unk14]);
    }
    entry = ALLOC(UnkStruct_800A0C70, 2);
    D_800A0C70[record->unk14] = entry;
    entry->unk0 = record->unk18;
    entry->unk1 = record->unk19;
    entry->unk2 = record->unk1A;
    entry->unk3 = record->unk1B;
    entry->unk1A = record->unk15;
    entry->unk4[0] = record->unk1C[0];
    entry->unk4[1] = record->unk1C[1];
    entry->unk4[2] = record->unk1C[2];
    entry->unk4[3] = record->unk1C[3];
    entry->unk4[4] = record->unk1C[4];
    entry->unk18 = record->unk16;
}

void func_8003BDA0(UnkStruct_80019C38 *arg0) {
    /* the chunk's data starts 4 bytes into the record */
    func_8003BC7C((UnkStruct_8003BC7C *) (func_80019C38(arg0->unk0, arg0->unk20, 0x74414354, arg0->unk1C) - 4));
    func_800181D4(arg0);
}

void func_8003BDEC(UnkStruct_8003BE2C *pool) {
    if (pool->unk0 != NULL) {
        func_800181D4(pool->unk0);
        pool->unk0 = NULL;
    }
}

u8 func_8003BE2C(UnkStruct_8003BE2C *pool, s32 size, s32 count) {
    s32 i;

    pool->unk0 = ALLOC_BOTH(size * count, 1);
    if (pool->unk0 == NULL) {
        return 0;
    }
#ifdef TARGET_PC
    size = PORT_SIZES_HOST(size);
#endif
    for (i = 0; i < count - 1; i++) {
        ((UnkStruct_8003BEF0 *) (pool->unk0 + i * size))->unk0 = (UnkStruct_8003BEF0 *) (pool->unk0 + (i + 1) * size);
    }
    ((UnkStruct_8003BEF0 *) (pool->unk0 + i * size))->unk0 = NULL;
    pool->unk4 = NULL;
    pool->unk8 = (UnkStruct_8003BEF0 *) pool->unk0;
    return 1;
}

UnkStruct_8003BEF0 *func_8003BEF0(UnkStruct_8003BE2C *pool) {
    UnkStruct_8003BEF0 *elem;

    elem = pool->unk8;
    if (elem != NULL) {
        pool->unk8 = elem->unk0;
        elem->unk0 = pool->unk4;
        pool->unk4 = elem;
    }
    return elem;
}

void func_8003BF1C(UnkStruct_8003BE2C *pool, UnkStruct_8003BEF0 *prev, UnkStruct_8003BEF0 *elem) {
    if (prev != NULL) {
        prev->unk0 = elem->unk0;
    } else {
        pool->unk4 = elem->unk0;
    }
    elem->unk0 = pool->unk8;
    pool->unk8 = elem;
}

/* Whether the actor is of kind 1 or 0x12, or (kinds 2, 7 and 0xF) the one
   it points to is of kind 0x12. */
s32 func_8003BF50(UnkStruct_8002AD58 *arg0) {
    s32 ret = 0;

    if (arg0 != NULL) {
        switch (arg0->unk16) {
            case 1:
            case 0x12:
                ret = 1;
                break;
            case 7:
                arg0 = ((UnkStruct_80036E6C *) arg0)->unkC0;
                ret = 0;
                if (arg0 != NULL) {
                    ret = arg0->unk16 == 0x12;
                }
                break;
#ifdef TARGET_PC
            case 0xF: /* (its pointer isn't as far on as kind 2's) */
                arg0 = ((UnkStruct_80037708 *) arg0)->unkC8;
                ret = 0;
                if (arg0 != NULL) {
                    ret = arg0->unk16 == 0x12;
                }
                break;
            case 2:
#else
            case 2:
            case 0xF:
#endif
                arg0 = ((UnkStruct_80036624 *) arg0)->unkC8;
                ret = 0;
                if (arg0 != NULL) {
                    ret = arg0->unk16 == 0x12;
                }
                break;
            default:
                ret = 0;
                break;
        }
    }
    return ret;
}

/* Makes the objects of a mission's tACT chunks (size bytes of them), each
   by its kind's function; 0x56 sets which of D_800A7040's tables the ones
   after it go in.  0: a kind it doesn't know. */
s32 func_8003BFD0(s32 *chunk, s32 size) {
    s32 table;
    s32 n;

    table = D_8009F310;
    D_8009F310 = 0;
    do {
        chunk++; /* the tag */
        n = *chunk++;
        switch (((UnkStruct_8003C2A4 *) chunk)->unk4) {
            case 0x56:
                D_8009F310 = ((UnkStruct_8003BFD0 *) chunk)->unk14;
                break;
            case 0x5E:
                func_80044770((UnkStruct_80044770 *) chunk);
                break;
            case 0x5D:
                func_80040DCC((UnkStruct_80040DCC *) chunk);
                break;
            case 0x5C:
                func_8006EAF0((UnkStruct_8003C590 *) chunk);
                break;
            case 0x5A:
                func_8004C884((UnkStruct_8004C920 *) chunk);
                break;
            case 0x5B:
                func_8003BC7C((UnkStruct_8003BC7C *) chunk);
                break;
            case 0x59:
                func_800703A8((UnkStruct_800703A8 *) chunk);
                break;
            case 0x58:
                func_80073F88((UnkStruct_80073F88 *) chunk);
                break;
            case 0x57:
                func_800767E4((UnkStruct_800767E4 *) chunk);
                break;
            default:
                return 0;
        }
        chunk = (s32 *) ((u8 *) chunk + (n - 8));
        size -= n;
    } while (size > 0);
    D_8009F310 = table;
    return 1;
}

void func_8003C110(UnkStruct_80019C38 *arg0) {
    func_8003BFD0((s32 *) arg0->unk0, arg0->unk20);
    func_800181D4(arg0);
}

void func_8003C14C(UnkStruct_8003C14C *obj, UnkStruct_8003C2A4 *record) {
    obj->unk6 = record->unk15;
    obj->unk11 = record->unk16;
    obj->unk34.unk0.unk0[0].unk0 = D_8009AA38.unk0.unk0[0].unk0;
    obj->unk34.unk0.unk0[0].unk4 = D_8009AA38.unk0.unk0[0].unk4;
    obj->unk34.unk0.unk0[0].unk8 = D_8009AA38.unk0.unk0[0].unk8;
    obj->unk34.unk0.unk0[1].unk0 = D_8009AA38.unk0.unk0[1].unk0;
    obj->unk34.unk0.unk0[1].unk4 = D_8009AA38.unk0.unk0[1].unk4;
    obj->unk34.unk0.unk0[1].unk8 = D_8009AA38.unk0.unk0[1].unk8;
    obj->unk34.unk0.unk0[2].unk0 = D_8009AA38.unk0.unk0[2].unk0;
    obj->unk34.unk0.unk0[2].unk4 = D_8009AA38.unk0.unk0[2].unk4;
    obj->unk34.unk0.unk0[2].unk8 = D_8009AA38.unk0.unk0[2].unk8;
    obj->unk28.unk0 = 0;
    obj->unk28.unk4 = 0;
    obj->unk28.unk8 = 0;
    obj->unk34.unk24.unk0 = 0;
    obj->unk34.unk24.unk4 = 0;
    obj->unk34.unk24.unk8 = 0;
    obj->unk16 = (u32) (record->unk20 * 75) >> 14;
    obj->unk4 = (u32) (record->unk24 * 75) >> 14;
    obj->unk7 = record->unk28;
    obj->unk24 = NULL;
    obj->unkF = 0;
    obj->unk1A = record->unk32;
    obj->unk10 = 0;
    obj->unk18 = record->unk2C;
    obj->unkE = record->unk1E;
    obj->unk0 = NULL;
    obj->unk1C = NULL;
    if (obj->unk6 != 0 && obj->unk4 < 0) {
        obj->unk4 = 0;
    }
    obj->unk14 = (u32) (record->unk2A * 75) >> 10;
}

u8 func_8003C2A4(UnkStruct_8003C2A4 *record) {
    UnkStruct_800188D0 m;
    UnkStruct_8003D680 *b;

    if (record == NULL || !(record->unk32 & 1)) {
        return 0;
    }
    b = ALLOC(UnkStruct_8003D680, 2);
    b->unk49 = 4;
    func_800188D0(record->unk18, -record->unk1A, 0, &m);
    b->unk10 = record->unk8;
    b->unk10.unk0 += ((m.unk0[2].unk0 >> 4) * record->unk1C) >> 8;
    b->unk10.unk4 = func_80066F78(&record->unk8, 0, 0, 0) + (((m.unk0[2].unk4 >> 4) * record->unk1C) >> 8);
    b->unk10.unk8 += ((m.unk0[2].unk8 >> 4) * record->unk1C) >> 8;
    func_8003FD74(record->unk14, D_8009F310, NULL, b);
    if (D_800A7040[D_8009F310][record->unk14] != NULL && (D_800A7040[D_8009F310][record->unk14]->unk32 & 1)) {
        return 1;
    }
    return 0;
}

void func_8003C404(UnkStruct_8003C2A4 *record) {
    func_8003B3D8(record->unk14, D_8009F310)->unk0.unk0 = 0;
    if (D_800A7040[D_8009F310][record->unk14] != NULL) {
        func_800181D4(D_800A7040[D_8009F310][record->unk14]);
    }
    if (record->unk28 == 1) {
        record->unk2A = 0;
    }
    if (record->unk2A <= 0) {
        record->unk2A = 0;
        record->unk28 = -1;
    }
    D_800A7040[D_8009F310][record->unk14] = record;
}

void func_8003C4C4(u8 index, s32 table, u8 flags) {
    func_8003B3D8(index, table)->unk0.unk0 |= flags;
}

void func_8003C500(u8 index, u8 last, s32 table) {
    UnkStruct_8003C2A4 *record;

    do {
        record = D_800A7040[table][index];
        index = record->unk15;
        func_8003C4C4(index, table, 4);
    } while (record->unk14 != last);
}

/* Whether a record of its kind is flagged when its unk20 is 0 (func_8003C590). */
static inline u8 func_8003C590_kind(UnkStruct_8003C2A4 *record) {
    switch (record->unk4) {
        case 0x5C:
            return ((UnkStruct_8003C590 *) record)->unk48 == 0;
        case 0x57:
        case 0x58:
        case 0x59:
            return 1;
        case 0x5A:
        case 0x5B:
        case 0x5D:
        case 0x5E:
        default:
            return 0;
    }
}

/* Follows each chain of a table's records (unk15: the next) and flags 4
   (func_8003C4C4) those with unk28 0 and unk2A above 0, or of a kind
   func_8003C590_kind takes with unk20 0; a chain that comes back to where
   it started is flagged whole (func_8003C500). */
void func_8003C590(s32 table) {
    s16 seen[0x100];
    s32 i;
    u8 j;
    UnkStruct_8003C2A4 *record;

    for (i = 0xFF; i >= 0; i--) {
        seen[i] = 0;
    }
    for (i = 1; i < 0x100; i++) {
        record = D_800A7040[table][i];
        if (record == NULL || seen[i] != 0) {
            continue;
        }
        j = i;
        if (func_8003B3D8(j, table)->unk0.unk0 & 4) {
            continue;
        }
        while (j != 0) {
            record = D_800A7040[table][j];
            if (record == NULL) {
                break;
            }
            if (seen[j] == 0) {
                seen[j] = i;
            }
            if ((record->unk28 == 0 && record->unk2A > 0)
                || (func_8003C590_kind(record) && record->unk20 == 0)) {
                func_8003C4C4(j, table, 4);
            }
            if (record->unk15 != 0) {
                if (D_800A7040[table][record->unk15] == NULL) {
                    break;
                }
                if (seen[record->unk15] == i) {
                    seen[j] = 0;
                    func_8003C500(i, j, table);
                    break;
                }
            }
            j = record->unk15;
        }
    }
}

/* What every kind's handler calls first: nonzero when the kind has
   nothing more to do with the message (docs/DECOMPILING.md, "The objects
   of the game"). */
s32 func_8003C7B8(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3) {
    switch ((u32) msg) {
        case 0:
            /* the slots left in 4214's buffers, counted twice over */
            if ((u32) (D_8009FA28 - D_8009F9F0) / sizeof(UnkStruct_8009F9F0) - 50 < obj->unkA) {
                return 1;
            }
            if ((u32) (D_8009F9C0 - D_8009FA90) / sizeof(UnkStruct_8009FA90) - 50 < obj->unk8) {
                return 1;
            }
            obj->unk16 = (u32) (obj->unk20->unk20 * 75) >> 14;
            obj->unk4 = (u32) (obj->unk20->unk24 * 75) >> 14;
            obj->unk14 = (u32) (obj->unk20->unk2A * 75) >> 10;
            obj->unkC = obj->unk16;
            obj->unkF = 0;
            break;
        case 1:
            obj->unkF &= 0xB;
            break;
        case 10:
            if (obj->unk1C != NULL) {
                obj->unk1C->unk3A--;
                if (!(obj->unk10 & 4)) {
                    obj->unk1C->unk3E--;
                }
            }
            break;
    }
    return 0;
}

/* The default handler: what every kind's handler passes on. */
s32 func_8003C980(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8002AD58 *p;
    UnkStruct_8003C9FC ev;

    switch ((u32) msg) {
        case 8:
            obj->unkF |= 1;
            break;
        case 7:
            if (obj->unk10 & 4) {
                obj->unkF |= 1;
            }
            return 1;
        case 9:
            p = NULL;
            if (obj->unk1C != NULL && obj->unk1C->unk38 == 0) {
                p = obj->unk1C->unk4.unk1.unk0;
            }
            if (p != NULL && obj->unk20->unk2E != 0) {
                ev.unk4 = obj->unk20->unk2E;
                ev.unk0 = 0;
                ev.unk8 = 0;
                ev.unk6 = 1;
                p->unk4(0xE, p, (uintptr_t) &ev, 0);
            }
            break;
        case 1: /* fake: an empty case below 7 (which isn't known) makes 7 the tree's root */
            break;
    }
    return 0;
}

void func_8003CA80(UnkStruct_8003C14C *obj) {
    obj->unk24(7, obj, 0, 0);
    obj->unk7 = -1;
    obj->unk14 = 0;
    obj->unk6 = 0;
    obj->unk4 = -1;
    obj->unkF |= 2;
}

s32 func_8003CAE4(UnkStruct_8003C14C *obj, s32 dt, u8 *out) {
    s32 ret;

    ret = 0;
    if (!(obj->unk1A & 0x800) && !(obj->unkF & 2) && obj->unk4 >= 0 && (obj->unk4 -= dt) <= 0) {
        if (obj->unk6 != 0 && (obj->unk18 <= 0 || --obj->unk18 > 0)) {
            *out = obj->unk6;
            obj->unk6 = 0;
        }
        obj->unkF |= 2;
    }
    if ((obj->unkF & 4) && *out == 0) {
        if (obj->unk24(1, obj, 0, 0) != 1) {
            ret = 1;
            *out = obj->unk20->unk14;
        }
        obj->unkF &= ~4;
    }
    if (obj->unk14 > 0 && (obj->unk14 -= FRAME_ELAPSED(dt)) <= 0) {
        obj->unk14 = (u32) (obj->unk20->unk2A * 75) >> 10;
        if (obj->unk7 > 0 && --obj->unk7 == 0) {
            obj->unk7 = -1;
            if (obj->unk1A & 0x800) {
                *out = obj->unk6;
                obj->unk6 = 0;
                obj->unk4 = -1;
                obj->unkF |= 2;
            }
        }
        if (obj->unk7 >= 0) {
            obj->unkF |= 4;
        }
    }
    if (obj->unkC > 0 && (obj->unkC -= dt) <= 0) {
        obj->unk24(8, obj, 0, 0);
    }
    if (obj->unk1C != NULL && obj->unk1C->unk34 == NULL && (obj->unk1C->unk39 & 1)) {
        if (obj->unk1A & 0x1000) {
            *out = 0;
            func_8003CA80(obj);
            obj->unkF |= 1;
        } else if (obj->unk10 & 4) {
            *out = 0;
            func_8003CA80(obj);
        }
    }
    return ret;
}

u8 func_8003CDAC(UnkStruct_8003CF6C *arg0, s8 index) {
    UnkStruct_8003CDAC *p;

    p = arg0->unk0;
    if (p == NULL) {
        return 0;
    }
    if ((p->unkC.unk0 >> 25) & 1) {
        if (p->unk38 == NULL || index < 0 || (u32) index >= (u32) p->unk38->unk0) {
            return 0;
        }
    } else {
#ifdef TARGET_PC
        /* (no point, -1, is before the four: a pointer's last byte, 0x80) */
        if ((u32) index < ARRAY_COUNT(p->unk30) && p->unk30[index] == 0xFF) {
#else
        if (p->unk30[index] == 0xFF) {
#endif
            return 0;
        }
    }
    return 1;
}


void func_8003CE30(UnkStruct_8003CF6C *arg0, u32 index, UnkStruct_80044610 *out) {
    UnkStruct_8003CDAC *p;
    SVECTOR *pt;
    u8 k;

    if (index < 4) {
        p = arg0->unk0;
        if ((p->unkC.unk0 >> 25) & 1) {
            if (p->unk38 != NULL && (s32) index >= 0 && (s32) index < p->unk38->unk0) {
                pt = p->unk38->unk4;
                pt += arg0->unk48 * p->unk38->unk0;
                goto found;
            }
        } else {
            k = p->unk30[index];
            pt = &p->unk1C->unk4[arg0->unk48]->unk4[k];
            if (k != 0xFF) {
            found:
                out->unk0 = pt->vx << 4;
                out->unk4 = pt->vy << 4;
                out->unk8 = pt->vz << 4;
                return;
            }
        }
    }
    out->unk0 = 0;
    out->unk4 = 0;
    out->unk8 = 0;
}

void func_8003CF20(UnkStruct_8003C980 *arg0) {
    if (arg0->unk39 & 2) {
        func_800181D4(arg0->unk34);
    }
    func_800181D4(arg0);
}

void func_8003CF6C(UnkStruct_80044610 *pos) {
    UnkStruct_8003C980 *g;
    UnkStruct_80044610 d;
    s32 sp20;

    sp20 = 0;
    for (g = D_8009F320; g != NULL; g = g->unk0) {
        if (g->unk34 != NULL && (g->unk39 & 2)) {
            d.unk0 = g->unk34->unk4.unk24.unk0 - pos->unk0;
            d.unk4 = g->unk34->unk4.unk24.unk4 - pos->unk4;
            d.unk8 = g->unk34->unk4.unk24.unk8 - pos->unk8;
            if (func_8001A100(&d) - g->unk34->unk40 <= 0x1FFFF) {
                if (g->unk40.unk0 != 0) {
                    func_80013AA0(g->unk40.unk1[0], g->unk40.unk1[1]);
                }
                func_80017508(g->unk34, &sp20, g->unk42);
                if (g->unk40.unk0 != 0) {
                    func_80013AA0(0, 0);
                }
                if (g->unk34->unk4A & 0x10) {
                    func_800164F4(g->unk34);
                }
            }
        }
    }
}

void func_8003D0AC(void) {
    UnkStruct_8003C980 *p;
    UnkStruct_8003C980 *next;

    for (p = D_8009F320; p != NULL; p = next) {
        next = p->unk0;
        func_8003CF20(p);
    }
    D_8009F320 = NULL;
}

void func_8003D0F0(UnkStruct_8003CF6C *arg0, s8 index, u8 random, UnkStruct_80044610 *out) {
    UnkStruct_8003CDAC *mesh;
    SVECTOR *pt;
    s32 n;

    mesh = arg0->unk0;
    if (mesh != NULL) {
        if (random && !((mesh->unkC.unk0 >> 25) & 1)) {
            n = mesh->unk1C->unk4[arg0->unk48]->unk0;
            pt = &mesh->unk1C->unk4[arg0->unk48]->unk4[(u32) ((func_800196C4() & 0xFFF) * n) >> 12];
        } else {
            if ((u8) index < 4) {
                func_8003CE30(arg0, index, out);
                return;
            }
            pt = &arg0->unk0->unk34->unk8[arg0->unk48].unk0;
        }
        out->unk0 = pt->vx << 4;
        out->unk4 = pt->vy << 4;
        out->unk8 = pt->vz << 4;
    } else {
        *out = arg0->unk34;
    }
}

/* Each UnkStruct_8003C980 once a frame: one whose actor went keeps its
   place, one nothing uses any more goes. */
void func_8003D240(void) {
    UnkStruct_8003C980 *g;
    UnkStruct_8003C980 *next;
    UnkStruct_8003C980 *prev;
    UnkStruct_8009AA38 t; /* the matrix and place it had */

    prev = NULL;
    for (g = D_8009F320; g != NULL; g = next) {
        next = g->unk0;
        if (g->unk38 == 0 && g->unk4.unk1.unk0 != NULL && g->unk4.unk1.unk0->unk8 != g->unk4.unk1.unk4) {
            if (!(g->unk39 & 4) && (g->unk34 = ALLOC(UnkStruct_8003CF6C, 1)) != NULL) {
                *g->unk34 = g->unk4.unk1.unk0->unk28;
                g->unk39 |= 2;
            } else {
                /* *&: a plain word to the compiler, not a member: the
                   stores around it are scheduled so */
                *&t.unk0.unk0[0].unk0 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[0].unk0;
                t.unk0.unk0[0].unk4 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[0].unk4;
                t.unk0.unk0[0].unk8 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[0].unk8;
                t.unk0.unk0[1].unk0 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[1].unk0;
                t.unk0.unk0[1].unk4 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[1].unk4;
                t.unk0.unk0[1].unk8 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[1].unk8;
                t.unk0.unk0[2].unk0 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[2].unk0;
                t.unk0.unk0[2].unk4 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[2].unk4;
                t.unk0.unk0[2].unk8 = g->unk4.unk1.unk0->unk28.unk4.unk0.unk0[2].unk8;
                t.unk24.unk0 = g->unk4.unk1.unk0->unk28.unk4.unk24.unk0;
                t.unk24.unk4 = g->unk4.unk1.unk0->unk28.unk4.unk24.unk4;
                t.unk24.unk8 = g->unk4.unk1.unk0->unk28.unk4.unk24.unk8;
                func_8003D0F0(&g->unk4.unk1.unk0->unk28, -1, 0, &g->unk4.unk0.unk24);
                g->unk4.unk0.unk0.unk0[0].unk0 = t.unk0.unk0[0].unk0;
                g->unk4.unk0.unk0.unk0[0].unk4 = t.unk0.unk0[0].unk4;
                g->unk4.unk0.unk0.unk0[0].unk8 = t.unk0.unk0[0].unk8;
                g->unk4.unk0.unk0.unk0[1].unk0 = t.unk0.unk0[1].unk0;
                g->unk4.unk0.unk0.unk0[1].unk4 = t.unk0.unk0[1].unk4;
                g->unk4.unk0.unk0.unk0[1].unk8 = t.unk0.unk0[1].unk8;
                g->unk4.unk0.unk0.unk0[2].unk0 = t.unk0.unk0[2].unk0;
                g->unk4.unk0.unk0.unk0[2].unk4 = t.unk0.unk0[2].unk4;
                g->unk4.unk0.unk0.unk0[2].unk8 = t.unk0.unk0[2].unk8;
                g->unk4.unk0.unk24.unk0 += *&t.unk24.unk0;
                g->unk4.unk0.unk24.unk4 += t.unk24.unk4;
                g->unk4.unk0.unk24.unk8 += t.unk24.unk8;
                g->unk34 = NULL;
            }
            g->unk38 = 1;
            g->unk39 |= 1;
        }
        if (g->unk3E == 0) {
            g->unk39 |= 8;
        }
        if (g->unk34 != NULL && (g->unk39 & 2) && (g->unk39 & 8)) {
            g->unk4.unk0.unk0.unk0[0].unk0 = g->unk34->unk4.unk0.unk0[0].unk0;
            g->unk4.unk0.unk0.unk0[0].unk4 = g->unk34->unk4.unk0.unk0[0].unk4;
            g->unk4.unk0.unk0.unk0[0].unk8 = g->unk34->unk4.unk0.unk0[0].unk8;
            g->unk4.unk0.unk0.unk0[1].unk0 = g->unk34->unk4.unk0.unk0[1].unk0;
            g->unk4.unk0.unk0.unk0[1].unk4 = g->unk34->unk4.unk0.unk0[1].unk4;
            g->unk4.unk0.unk0.unk0[1].unk8 = g->unk34->unk4.unk0.unk0[1].unk8;
            g->unk4.unk0.unk0.unk0[2].unk0 = g->unk34->unk4.unk0.unk0[2].unk0;
            g->unk4.unk0.unk0.unk0[2].unk4 = g->unk34->unk4.unk0.unk0[2].unk4;
            g->unk4.unk0.unk0.unk0[2].unk8 = g->unk34->unk4.unk0.unk0[2].unk8;
            g->unk4.unk0.unk24.unk0 = g->unk34->unk4.unk24.unk0;
            g->unk4.unk0.unk24.unk4 = g->unk34->unk4.unk24.unk4;
            g->unk4.unk0.unk24.unk8 = g->unk34->unk4.unk24.unk8;
            func_8003D0F0(g->unk34, -1, 0, &g->unk4.unk0.unk24);
            g->unk4.unk0.unk24.unk0 += g->unk34->unk4.unk24.unk0;
            g->unk4.unk0.unk24.unk4 += g->unk34->unk4.unk24.unk4;
            g->unk4.unk0.unk24.unk8 += g->unk34->unk4.unk24.unk8;
            func_800181D4(g->unk34);
            g->unk34 = NULL;
            g->unk38 = 1;
            g->unk39 = (g->unk39 & ~0xA) | 1;
        }
        if (g->unk3A == 0) {
            if (prev != NULL) {
                prev->unk0 = g->unk0;
            } else {
                D_8009F320 = g->unk0;
            }
            g->unk0 = NULL;
            func_8003CF20(g);
        } else {
            prev = g;
        }
    }
}


UnkStruct_8003C980 *func_8003D680(UnkStruct_8002AD58 *arg0, u8 index, s32 table, UnkStruct_8003D680 *arg3,
                                  UnkStruct_8003F428 *arg4, u8 arg5) {
    UnkStruct_8003C980 *g;
    UnkStruct_8003C2A4 *record;
    UnkStruct_800A6578 *e;
    s16 size;

    g = ALLOC(UnkStruct_8003C980, 1);
    if (g == NULL) {
        return NULL;
    }
    g->unk34 = NULL;
    g->unk44 = NULL;
    g->unk48 = arg4;
    if (arg0 != NULL) {
        g->unk4.unk1.unk0 = arg0;
        g->unk4.unk1.unk4 = arg0->unk8;
        if (arg0->unk8 == 0) {
            g->unk4.unk1.unk4 = -1;
        }
        g->unk38 = 0;
        g->unk34 = &g->unk4.unk1.unk0->unk28;
        g->unk40.unk1[0] = arg0->unk92;
        g->unk40.unk1[1] = arg0->unk93;
        g->unk42 = arg0->unk4(0x10, arg0, 0, 0);
    } else {
        g->unk42 = 1;
        g->unk40.unk1[1] = 0;
        g->unk40.unk1[0] = 0;
        if (arg3 != NULL && (arg3->unk49 & 8)) {
            g->unk4.unk0.unk0.unk0[0].unk0 = arg3->unk1C[0];
            g->unk4.unk0.unk0.unk0[0].unk4 = arg3->unk1C[1];
            g->unk4.unk0.unk0.unk0[0].unk8 = arg3->unk1C[2];
            g->unk4.unk0.unk0.unk0[1].unk0 = arg3->unk1C[3];
            g->unk4.unk0.unk0.unk0[1].unk4 = arg3->unk1C[4];
            g->unk4.unk0.unk0.unk0[1].unk8 = arg3->unk1C[5];
            g->unk4.unk0.unk0.unk0[2].unk0 = arg3->unk1C[6];
            g->unk4.unk0.unk0.unk0[2].unk4 = arg3->unk1C[7];
            g->unk4.unk0.unk0.unk0[2].unk8 = arg3->unk1C[8];
        } else {
            g->unk4.unk0.unk0.unk0[0].unk0 = D_8009AA38.unk0.unk0[0].unk0;
            g->unk4.unk0.unk0.unk0[0].unk4 = D_8009AA38.unk0.unk0[0].unk4;
            g->unk4.unk0.unk0.unk0[0].unk8 = D_8009AA38.unk0.unk0[0].unk8;
            g->unk4.unk0.unk0.unk0[1].unk0 = D_8009AA38.unk0.unk0[1].unk0;
            g->unk4.unk0.unk0.unk0[1].unk4 = D_8009AA38.unk0.unk0[1].unk4;
            g->unk4.unk0.unk0.unk0[1].unk8 = D_8009AA38.unk0.unk0[1].unk8;
            g->unk4.unk0.unk0.unk0[2].unk0 = D_8009AA38.unk0.unk0[2].unk0;
            g->unk4.unk0.unk0.unk0[2].unk4 = D_8009AA38.unk0.unk0[2].unk4;
            g->unk4.unk0.unk0.unk0[2].unk8 = D_8009AA38.unk0.unk0[2].unk8;
        }
        g->unk38 = 1;
    }
    if (arg3 != NULL) {
        if (arg3->unk49 & 0x40) {
            g->unk34 = arg3->unk44;
        }
        if (g->unk38 != 0 && (arg3->unk49 & 4)) {
            g->unk4.unk0.unk24 = arg3->unk10;
        }
    }
    if (g->unk34 == NULL) {
        if (arg3 != NULL && (arg3->unk49 & 1)) {
            if (arg3->unk0 > 0) {
                g->unk3C = arg3->unk0 >> 4;
            } else {
                g->unk3C = 0x100;
            }
        } else {
            g->unk3C = 0x100;
        }
    } else {
        g->unk3C = g->unk34->unk40 >> 4;
    }
    e = func_8003B3D8(index, table);
    record = D_800A7040[table][index];
    g->unk39 = (record != NULL && e != NULL && (arg5 || (record->unk32 & 0x40) || (e->unk0.unk0 & 4))) ? 4 : 0;
    g->unk3A = 0;
    g->unk3E = 0;
    g->unk0 = D_8009F320;
    D_8009F320 = g;
    return g;
}


UnkStruct_8009AA38 *func_8003D9C4(UnkStruct_8003C14C *obj) {
    if (obj->unk1C != NULL) {
        if (obj->unk1C->unk34 != NULL) {
            return &obj->unk1C->unk34->unk4;
        }
        return &obj->unk1C->unk4.unk0;
    }
    return &obj->unk34;
}

/* fake: the place's words through an s32 pointer, pos[0] to pos[2] for
   unk0, unk4, unk8: only stores that aren't struct fields are scheduled as
   the original's (the store of unk0 after the loads of unk8) */
UnkStruct_8009AA38 *func_8003D9F8(UnkStruct_8003CF6C *model, u16 flags, s8 arg2, u8 arg3, UnkStruct_8003C980 *g,
                                  UnkStruct_8009AA38 *m) {
    if (model != NULL) {
        if (flags & 0x100) {
            s32 *pos;

            func_80010820(&model->unk4.unk0);
            pos = &D_800A1090.unk24.unk0;
            func_8001006C(&m->unk24, &D_800A1090.unk24, 1);
            pos[0] = m->unk24.unk0 + model->unk4.unk24.unk0;
            pos[1] = m->unk24.unk4 + model->unk4.unk24.unk4;
            pos[2] = m->unk24.unk8 + model->unk4.unk24.unk8;
            if (arg3) {
                func_80010820(&model->unk4.unk0);
                func_8001006C(m->unk0.unk0, D_800A1090.unk0.unk0, 3);
            }
            return &D_800A1090;
        }
    } else if ((flags & 0x100) && g != NULL) {
        s32 *pos;

        func_80010820(&g->unk4.unk0.unk0);
        pos = &D_800A1090.unk24.unk0;
        func_8001006C(&m->unk24, &D_800A1090.unk24, 1);
        pos[0] = m->unk24.unk0 + g->unk4.unk0.unk24.unk0;
        pos[1] = m->unk24.unk4 + g->unk4.unk0.unk24.unk4;
        pos[2] = m->unk24.unk8 + g->unk4.unk0.unk24.unk8;
        if (arg3) {
            func_80010820(&g->unk4.unk0.unk0);
            func_8001006C(m->unk0.unk0, D_800A1090.unk0.unk0, 3);
        }
        return &D_800A1090;
    }
    return m;
}

/* An object's size by its record's kind (its unk12): func_8003DB70. */
static inline void func_8003DB70_size(UnkStruct_8003C2A4 *record, s16 *out) {
    switch (record->unk4) {
        case 0x5C:
            *out = ((UnkStruct_8003C590 *) record)->unk4C;
            break;
        case 0x5D:
            *out = ((UnkStruct_80040DCC *) record)->unk36;
            break;
        case 0x5E:
            *out = (s8) ((UnkStruct_80044770 *) record)->unk50;
            break;
        case 0x57:
        case 0x58:
        case 0x59:
            *out = ((UnkStruct_800703A8 *) record)->unk34;
            break;
        default:
            *out = 0;
            break;
    }
}

/* How far from its place the record puts it: unk1C along the direction
   unk18 and unk1A give (below 0: a random angle up to minus it). */
static inline u8 func_8003DB70_offset(UnkStruct_8003C2A4 *record, UnkStruct_80044610 *out) {
    UnkStruct_800188D0 m;
    s16 a;
    s16 b;

    if (record->unk1C != 0) {
        if (record->unk18 < 0) {
            a = (u32) func_80019668() % (u32) -record->unk18;
        } else {
            a = record->unk18;
        }
        if (record->unk1A < 0) {
            b = (u32) func_80019668() % (u32) -record->unk1A;
        } else {
            b = record->unk1A;
        }
        func_800188D0(a, -b, 0, &m);
        out->unk0 = ((m.unk0[2].unk0 >> 4) * record->unk1C) >> 8;
        out->unk4 = ((m.unk0[2].unk4 >> 4) * record->unk1C) >> 8;
        out->unk8 = ((m.unk0[2].unk8 >> 4) * record->unk1C) >> 8;
        return 1;
    }
    return 0;
}

/* The way it faces, for the kinds whose records say (0: they don't). */
static inline u8 func_8003DB70_turn(UnkStruct_8003C2A4 *record, UnkStruct_800188D0 *out) {
    s16 a;
    s16 b;

    switch (record->unk4) {
        case 0x5C:
            a = ((UnkStruct_8003C590 *) record)->unk3C;
            b = ((UnkStruct_8003C590 *) record)->unk3E;
            break;
        case 0x5E:
            a = ((UnkStruct_80044770 *) record)->unk48;
            b = ((UnkStruct_80044770 *) record)->unk4A;
            break;
        default:
            return 0;
    }
    if (a < 0) {
        a = (u32) func_80019668() % (u32) -a;
    }
    if (b < 0) {
        b = (u32) func_80019668() % (u32) -b;
    }
    if (a == 0 && b == 0x400) {
        return 0;
    }
    func_800188D0(a, 0x400 - b, 0, out);
    return 1;
}

void func_8003DB70(UnkStruct_8003C2A4 *record, UnkStruct_8003C14C *obj, UnkStruct_8003C980 *g, UnkStruct_8003D680 *arg3,
                   UnkStruct_8009AA38 *m, s16 *radius, s8 *point) {
    UnkStruct_80044610 off;
    if (obj != NULL && (record->unk32 & 8)) {
        m->unk0.unk0[0].unk0 = obj->unk34.unk0.unk0[0].unk0;
        m->unk0.unk0[0].unk4 = obj->unk34.unk0.unk0[0].unk4;
        m->unk0.unk0[0].unk8 = obj->unk34.unk0.unk0[0].unk8;
        m->unk0.unk0[1].unk0 = obj->unk34.unk0.unk0[1].unk0;
        m->unk0.unk0[1].unk4 = obj->unk34.unk0.unk0[1].unk4;
        m->unk0.unk0[1].unk8 = obj->unk34.unk0.unk0[1].unk8;
        m->unk0.unk0[2].unk0 = obj->unk34.unk0.unk0[2].unk0;
        m->unk0.unk0[2].unk4 = obj->unk34.unk0.unk0[2].unk4;
        m->unk0.unk0[2].unk8 = obj->unk34.unk0.unk0[2].unk8;
        m->unk24.unk0 = obj->unk34.unk24.unk0;
        m->unk24.unk4 = obj->unk34.unk24.unk4;
        m->unk24.unk8 = obj->unk34.unk24.unk8;
        *radius = obj->unk12;
        return;
    }
    if (arg3 != NULL) {
        if (arg3->unk49 & 1) {
            *radius = arg3->unk0 >> 4;
        } else {
            func_8003DB70_size(record, radius);
        }
        if (arg3->unk49 & 0x20) {
            *point = arg3->unk48;
        } else if ((s8) record->unk1E != -1) {
            *point = record->unk1E;
        } else if (obj != NULL) {
            *point = obj->unkE;
        } else {
            *point = -1;
        }
    } else {
        func_8003DB70_size(record, radius);
        *point = record->unk1E;
    }
    if (*radius == 0) {
        *radius = g->unk3C;
    } else if (*radius < 0) {
        *radius = g != NULL ? (g->unk3C * -*radius) >> 12 : 0x100;
    }
    if (g != NULL) {
        UnkStruct_800188D0 rot;
        UnkStruct_8003CF6C *model;

        model = g->unk34;
        if (model != NULL) {
            func_8003D0F0(model, *point, (record->unk32 & 0x80) && !((model->unk0->unkC.unk0 >> 25) & 1), &m->unk24);
            if (func_8003DB70_offset(record, &off)) {
                m->unk24.unk0 += off.unk0;
                m->unk24.unk4 += off.unk4;
                m->unk24.unk8 += off.unk8;
            }
            if (!(record->unk32 & 0x100)) {
                if (record->unk32 & 4) {
                    func_80010820(&model->unk4.unk0);
                    func_8001006C(&m->unk24, &m->unk24, 1);
                    m->unk24.unk0 += model->unk4.unk24.unk0;
                    m->unk24.unk4 += model->unk4.unk24.unk4;
                    m->unk24.unk8 += model->unk4.unk24.unk8;
                    if (func_8003DB70_turn(record, &rot)) {
                        func_80010820(&g->unk34->unk4.unk0);
                        func_8001006C(rot.unk0, m->unk0.unk0, 3);
                    } else {
                        m->unk0.unk0[0].unk0 = g->unk34->unk4.unk0.unk0[0].unk0;
                        m->unk0.unk0[0].unk4 = g->unk34->unk4.unk0.unk0[0].unk4;
                        m->unk0.unk0[0].unk8 = g->unk34->unk4.unk0.unk0[0].unk8;
                        m->unk0.unk0[1].unk0 = g->unk34->unk4.unk0.unk0[1].unk0;
                        m->unk0.unk0[1].unk4 = g->unk34->unk4.unk0.unk0[1].unk4;
                        m->unk0.unk0[1].unk8 = g->unk34->unk4.unk0.unk0[1].unk8;
                        m->unk0.unk0[2].unk0 = g->unk34->unk4.unk0.unk0[2].unk0;
                        m->unk0.unk0[2].unk4 = g->unk34->unk4.unk0.unk0[2].unk4;
                        m->unk0.unk0[2].unk8 = g->unk34->unk4.unk0.unk0[2].unk8;
                    }
                    return;
                }
                m->unk24.unk0 += model->unk4.unk24.unk0;
                m->unk24.unk4 += model->unk4.unk24.unk4;
                m->unk24.unk8 += model->unk4.unk24.unk8;
            }
        } else {
            if (record == NULL || !(record->unk32 & 1)) {
                if (record->unk32 & 0x100) {
                    if (func_8003DB70_offset(record, &m->unk24) != 1) {
                        m->unk24.unk0 = 0;
                        m->unk24.unk4 = 0;
                        m->unk24.unk8 = 0;
                    }
                } else if (func_8003DB70_offset(record, &off)) {
                    m->unk24.unk0 = g->unk4.unk0.unk24.unk0 + off.unk0;
                    m->unk24.unk4 = g->unk4.unk0.unk24.unk4 + off.unk4;
                    m->unk24.unk8 = g->unk4.unk0.unk24.unk8 + off.unk8;
                } else {
                    m->unk24 = g->unk4.unk0.unk24;
                }
            } else {
                m->unk24 = g->unk4.unk0.unk24;
            }
            if (record->unk32 & 0x104) {
                if (func_8003DB70_turn(record, &rot)) {
                    func_80010820(&g->unk4.unk0.unk0);
                    func_8001006C(rot.unk0, m->unk0.unk0, 3);
                } else {
                    m->unk0.unk0[0].unk0 = g->unk4.unk0.unk0.unk0[0].unk0;
                    m->unk0.unk0[0].unk4 = g->unk4.unk0.unk0.unk0[0].unk4;
                    m->unk0.unk0[0].unk8 = g->unk4.unk0.unk0.unk0[0].unk8;
                    m->unk0.unk0[1].unk0 = g->unk4.unk0.unk0.unk0[1].unk0;
                    m->unk0.unk0[1].unk4 = g->unk4.unk0.unk0.unk0[1].unk4;
                    m->unk0.unk0[1].unk8 = g->unk4.unk0.unk0.unk0[1].unk8;
                    m->unk0.unk0[2].unk0 = g->unk4.unk0.unk0.unk0[2].unk0;
                    m->unk0.unk0[2].unk4 = g->unk4.unk0.unk0.unk0[2].unk4;
                    m->unk0.unk0[2].unk8 = g->unk4.unk0.unk0.unk0[2].unk8;
                }
                return;
            }
        }
    } else {
        goto place; /* (a goto: the block comes after the end in the original) */
    }
turn:
    if (func_8003DB70_turn(record, &m->unk0) != 1) {
        m->unk0.unk0[0].unk0 = D_8009AA38.unk0.unk0[0].unk0;
        m->unk0.unk0[0].unk4 = D_8009AA38.unk0.unk0[0].unk4;
        m->unk0.unk0[0].unk8 = D_8009AA38.unk0.unk0[0].unk8;
        m->unk0.unk0[1].unk0 = D_8009AA38.unk0.unk0[1].unk0;
        m->unk0.unk0[1].unk4 = D_8009AA38.unk0.unk0[1].unk4;
        m->unk0.unk0[1].unk8 = D_8009AA38.unk0.unk0[1].unk8;
        m->unk0.unk0[2].unk0 = D_8009AA38.unk0.unk0[2].unk0;
        m->unk0.unk0[2].unk4 = D_8009AA38.unk0.unk0[2].unk4;
        m->unk0.unk0[2].unk8 = D_8009AA38.unk0.unk0[2].unk8;
    }
    return;
place:
    if (arg3 != NULL && (arg3->unk49 & 4)) {
        m->unk24 = arg3->unk10;
    } else if (func_8003DB70_offset(record, &m->unk24) != 1) {
        m->unk24.unk0 = 0;
        m->unk24.unk4 = 0;
        m->unk24.unk8 = 0;
    }
    goto turn;
}


UnkStruct_8003C14C *func_8003E984(UnkStruct_8003C980 *g, UnkStruct_8003C14C *obj, u8 index, UnkStruct_8003D680 *arg3,
                                  s32 table) {
    UnkStruct_8009AA38 m;
    struct {
        s16 radius;
        s8 point;
    } at;
    UnkStruct_80044610 d;
    UnkStruct_80044610 eye;
    UnkStruct_80044610 d0;
    UnkStruct_80044610 e0;
    UnkStruct_80044610 e1;
    UnkStruct_8003C2A4 *record;
    UnkStruct_8003CF6C *model;
    UnkStruct_8009AA38 *mat;
    UnkStruct_8003C14C *made;
    u8 near;
    s32 i;
    UnkStruct_8003C14C *kind;
    s32 power;
    s32 l0;
    s32 l1;

    record = D_800A7040[table][index];
    if (record != NULL) {
        model = NULL;
        if (g != NULL) {
            model = g->unk34;
        }
        func_8003DB70(record, obj, g, arg3, &m, &at.radius, &at.point);
        mat = func_8003D9F8(model, record->unk32, record->unk1E, 0, g, &m);
        if (!(func_8003B3D8(index, table)->unk0.unk0 & 5)) {
            near = 0;
            for (i = 0; i < D_8009FA0C; i++) {
                func_80069580(i, &eye);
                d.unk0 = mat->unk24.unk0 - eye.unk0;
                d.unk4 = mat->unk24.unk4 - eye.unk4;
                d.unk8 = mat->unk24.unk8 - eye.unk8;
                if (func_8001A100(&d) <= 0x1FFFF) {
                    near = 1;
                }
            }
            if (!near) {
                return NULL;
            }
        }
        switch (record->unk4) {
            case 0x5D:
                kind = &func_80040E60((UnkStruct_80040DCC *) record)->unk0;
                break;
            case 0x59:
                kind = &func_8007043C((UnkStruct_800703A8 *) record)->unk0;
                break;
            case 0x5C:
                kind = &func_8006EB80((UnkStruct_8003C590 *) record)->unk0;
                break;
            case 0x5E:
                kind = &func_800447F0(record)->unk0;
                break;
            case 0x5A:
                kind = func_8004C920((UnkStruct_8004C920 *) record);
                break;
            case 0x57:
                kind = &func_800762B0((UnkStruct_800767E4 *) record)->unk0;
                break;
            case 0x58:
                kind = &func_80074024((UnkStruct_80073F88 *) record)->unk0;
                break;
            default:
                kind = NULL;
                break;
        }
        made = kind;
        if (made == NULL) {
            return NULL;
        }
        made->unk20 = record;
        func_8003B3F8(made, index, table);
        if (table == 1) {
            made->unk10 |= 2;
        }
        made->unk1C = g;
        if (g != NULL) {
            g->unk3A++;
            if (!(made->unk10 & 4)) {
                g->unk3E++;
            }
        }
        if (model != NULL && !func_8003CDAC(model, at.point)) {
            at.point = -1;
        }
        made->unkE = at.point;
        made->unk34.unk0.unk0[0].unk0 = m.unk0.unk0[0].unk0;
        made->unk34.unk0.unk0[0].unk4 = m.unk0.unk0[0].unk4;
        made->unk34.unk0.unk0[0].unk8 = m.unk0.unk0[0].unk8;
        made->unk34.unk0.unk0[1].unk0 = m.unk0.unk0[1].unk0;
        made->unk34.unk0.unk0[1].unk4 = m.unk0.unk0[1].unk4;
        made->unk34.unk0.unk0[1].unk8 = m.unk0.unk0[1].unk8;
        made->unk34.unk0.unk0[2].unk0 = m.unk0.unk0[2].unk0;
        made->unk34.unk0.unk0[2].unk4 = m.unk0.unk0[2].unk4;
        made->unk34.unk0.unk0[2].unk8 = m.unk0.unk0[2].unk8;
        made->unk34.unk24.unk0 = m.unk24.unk0;
        made->unk34.unk24.unk4 = m.unk24.unk4;
        made->unk34.unk24.unk8 = m.unk24.unk8;
        made->unk12 = *&at.radius; /* fake: *&, it orders the last copy */
        if (made->unk24(0, made, (uintptr_t) arg3, 0) == 0) {
            made->unk24(10, made, 0, 0);
            return NULL;
        }
        if (made->unk1A & 0x2010) {

            power = 300;
            if (made->unk1A & 0x2000) {
                power = 1000;
            }
            d0.unk0 = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0 - mat->unk24.unk0;
            d0.unk4 = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk4 - mat->unk24.unk4;
            d0.unk8 = D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8 - mat->unk24.unk8;
            if (ABS_SHIFT(func_80019F54((VECTOR *) &d0)) <= 0x1FFFF) {
                func_80057358(D_8009FA58[0], power);
            }
            if (D_8009FA0C >= 2) {
                d0.unk0 = D_8009FA58[1]->unk0.unk28.unk4.unk24.unk0 - mat->unk24.unk0;
                d0.unk4 = D_8009FA58[1]->unk0.unk28.unk4.unk24.unk4 - mat->unk24.unk4;
                d0.unk8 = D_8009FA58[1]->unk0.unk28.unk4.unk24.unk8 - mat->unk24.unk8;
                if (ABS_SHIFT(func_80019F54((VECTOR *) &d0)) <= 0x1FFFF) {
                    func_80057358(D_8009FA58[1], power);
                }
            }
        }
        if (made->unk1A & 0x20) {
            func_80025D6C(&mat->unk24);
        }
        if (made->unk20->unk2E != 0) {
            if (made->unk20->unk30 > 0) {
                func_800410BC(&mat->unk24, made->unk20->unk2E, made->unk20->unk30, D_8009F374);
            } else {
                made->unk24(9, made, 0, 0);
            }
        }
        made->unk0 = D_8009F314;
        D_8009F314 = made;
        if (made->unk11 != 0) {
            UnkStruct_8003CF6C *on;

            on = NULL;
            if (made->unk1C != NULL) {
                on = made->unk1C->unk34;
            }
            if ((index >= 0x3D && index <= 0x44) || (index >= 0x64 && index <= 0x76)) {
                if (D_8009FA0C >= 2) {
                    if (on != NULL) {
                        e0.unk0 = on->unk4.unk24.unk0 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0;
                        e0.unk4 = on->unk4.unk24.unk4 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk4;
                        e0.unk8 = on->unk4.unk24.unk8 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8;
                        e1.unk0 = on->unk4.unk24.unk0 - D_8009FA58[1]->unk0.unk28.unk4.unk24.unk0;
                        e1.unk4 = on->unk4.unk24.unk4 - D_8009FA58[1]->unk0.unk28.unk4.unk24.unk4;
                        e1.unk8 = on->unk4.unk24.unk8 - D_8009FA58[1]->unk0.unk28.unk4.unk24.unk8;
                    } else {
                        e0.unk0 = made->unk34.unk24.unk0 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0;
                        e0.unk4 = made->unk34.unk24.unk4 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk4;
                        e0.unk8 = made->unk34.unk24.unk8 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8;
                        e1.unk0 = made->unk34.unk24.unk0 - D_8009FA58[1]->unk0.unk28.unk4.unk24.unk0;
                        e1.unk4 = made->unk34.unk24.unk4 - D_8009FA58[1]->unk0.unk28.unk4.unk24.unk4;
                        e1.unk8 = made->unk34.unk24.unk8 - D_8009FA58[1]->unk0.unk28.unk4.unk24.unk8;
                    }
                    l0 = func_80019F54((VECTOR *) &e0);
                    l1 = func_80019F54((VECTOR *) &e1);
                    if (l0 < l1) {
                        if (l0 <= 0x1FFFF) {
                            func_80046C84(made->unk11, D_8009FA58[0]);
                        } else if (l1 <= 0x1FFFF) {
                            func_80046C84(made->unk11, D_8009FA58[1]);
                        }
                    }
                } else {
                    if (on != NULL) {
                        e0.unk0 = on->unk4.unk24.unk0 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0;
                        e0.unk4 = on->unk4.unk24.unk4 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk4;
                        e0.unk8 = on->unk4.unk24.unk8 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8;
                    } else {
                        e0.unk0 = made->unk34.unk24.unk0 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0;
                        e0.unk4 = made->unk34.unk24.unk4 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk4;
                        e0.unk8 = made->unk34.unk24.unk8 - D_8009FA58[0]->unk0.unk28.unk4.unk24.unk8;
                    }
                    if (func_80019F54((VECTOR *) &e0) <= 0x1FFFF) {
                        func_80046C84(made->unk11, D_8009FA58[0]);
                    }
                }
            } else {
                if (on != NULL) {
                    func_80047284(made->unk11, on->unk4.unk24.unk0, on->unk4.unk24.unk8, -1);
                } else {
                    func_80047284(made->unk11, made->unk34.unk24.unk0, made->unk34.unk24.unk8, -1);
                }
            }
        }
        if (g != NULL && (made->unk1A & 0x40)) {
            g->unk39 |= 8;
        }
        if ((obj == NULL || obj->unk20->unk14 != index || obj->unk6 != 0) && record->unk24 == 0 && record->unk15 != 0) {
            if (!(record->unk32 & 0x800)) {
                func_8003E984(g, made, record->unk15, NULL, table);
                made->unk6 = 0;
                made->unkF |= 2;
            }
        }
        return made;
    }
    return NULL;
}


u8 func_8003F2AC(UnkStruct_8003C14C *obj, s32 dt) {
    u8 out;
    u8 r;
    UnkStruct_8003C14C *n;

    out = 0;
    if (!(obj->unkF & 1)) {
        if ((obj->unkF & 8) && (obj->unk7 == -1 || obj->unk4 <= 0)) {
            obj->unkF |= 1;
        }
        r = func_8003CAE4(obj, dt, &out);
        if (out != 0) {
            n = func_8003E984(obj->unk1C, obj, out, NULL, (obj->unk10 >> 1) & 1);
            if (n != NULL) {
                n->unk18 = obj->unk18;
                if (r) {
                    n->unk7 = -1;
                    n->unk4 = -1;
                    n->unk14 = 0;
                    n->unkF |= 2;
                    n->unk1A &= ~0x800;
                }
            }
        }
    }
    if ((obj->unkF & 1) && (obj->unk7 >= 0 || obj->unk4 > 0)) {
        obj->unkF = (obj->unkF & ~1) | 8;
        if (obj->unk20->unk4 == 0x5D && ((UnkStruct_80040E60 *) obj)->unk6C != NULL) {
            func_800498F0(((UnkStruct_80040E60 *) obj)->unk6C);
            ((UnkStruct_80040E60 *) obj)->unk6C = NULL;
        }
    }
    return obj->unkF & 1;
}

void func_8003F428(UnkStruct_8003C14C *list, s32 arg1) {
    for (; list != NULL; list = list->unk0) {
        if (list->unk1C != NULL && list->unk1C->unk48 != NULL) {
            list->unk1C->unk48->unk4(1, list, arg1, 0);
        }
    }
}

/* Each list of D_800A1070 to its kind's (func_8003B44C). */
void func_8003F4A0(s32 arg0) {
    func_8007364C(arg0);
    func_8006F170(arg0);
    func_8006D770(D_800A1070[2], arg0);
    func_800441DC(D_800A1070[3], arg0);
    func_80040A00(D_800A1070[0], arg0);
    func_80070048(D_800A1070[1], arg0);
    func_8004C228((UnkStruct_8004C324 *) D_800A1070[4], arg0);
    func_80075A84(D_800A1070[5], arg0);
}
