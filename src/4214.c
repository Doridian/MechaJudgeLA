#include "common.h"
#include "psyq/libgte.h"
#include "psyq/gte.h"
#include "4214.h"
#include "game/model.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"
#include "CA7C.h"
#include "EB18.h"

/* Commons (gp-relative here, defined by whichever object). */
s32 *D_8009FA9C;
s32 D_8009F9E8;
UnkStruct_800194DC *D_8009F9D0;
UnkStruct_800194DC *D_8009FA4C;
UnkStruct_800194DC *D_8009FAAC;

/* A matrix copied a word at a time from an array of words (func_80013BD8,
   func_80017994; a struct copy is a loop here, and reading the source as
   words, not fields, keeps its first word in a register for the next
   copy as the original does). */
#define COPY_ROTATION(dst, src)                                                \
    {                                                                          \
        (dst)[0].unk0 = (src)[0];                                              \
        (dst)[0].unk4 = (src)[1];                                              \
        (dst)[0].unk8 = (src)[2];                                              \
        (dst)[1].unk0 = (src)[3];                                              \
        (dst)[1].unk4 = (src)[4];                                              \
        (dst)[1].unk8 = (src)[5];                                              \
        (dst)[2].unk0 = (src)[6];                                              \
        (dst)[2].unk4 = (src)[7];                                              \
        (dst)[2].unk8 = (src)[8];                                              \
    }
#define COPY_MATRIX(dst, src)                                                  \
    {                                                                          \
        COPY_ROTATION((dst)->unk0, (src));                                     \
        (dst)->unk24.unk0 = (src)[9];                                          \
        (dst)->unk24.unk4 = (src)[10];                                         \
        (dst)->unk24.unk8 = (src)[11];                                         \
    }

/* A model's normals turned (func_8001010C) and the vertices drawn from
   (func_80013F08). */
SVECTOR *D_8009F570;
SVECTOR *D_8009F574;
/* Three blocks func_80013A14 allocates: 0x400 bytes, and where the
   vertices go on the screen (0x100 of them) and their flags. */
u8 *D_8009FA1C;
UnkStruct_8001047C *D_8009F578;
u8 *D_8009F57C;
/* Two bytes (func_80013AA0). */
s16 D_8009F580;

/* The matrices of a model's parts (func_80013CB8). */
extern UnkStruct_800188D0 D_800A0300[8];
/* A model's normals, turned. */
extern SVECTOR D_8009FAE0[0x100];
/* A direction (func_80013C80 turns D_8009A228 to it) and where
   func_80013F08 puts it for func_80013ECC. */
extern UnkStruct_80044610 D_800A02E0;
extern UnkStruct_80044610 D_800A02F0;

/* The list of func_80017994's (its first) and the next one's number. */
UnkStruct_80017994 *D_8009F588;
s32 D_8009F58C;

/* The identity (D_8009AA38's first 0x24 bytes set objects' rotations). */
extern UnkStruct_800188D0 D_8009AA38;
/* A direction, and where func_80013C80 turns it to (the current view's
   rotation). */
extern UnkStruct_80044610 D_8009A228;

/* A quarter of a sine wave (0x401 values to 0x8000: 1.0 is 0x10000 once
   doubled), func_8001846C's and func_80018534's. */
extern u16 D_8009A234[];

/* The allocator's (func_80017EBC): the boundaries of the free ranges in
   D_8009FA9C's block, the ranges being [D_8009F590[i], D_8009F590[i + 1])
   for odd i; how many boundaries there are, where the last search
   ended, room for how many, and how many make it full. */
s32 *D_8009F590;
s32 D_8009F594;
s32 D_8009F598;
s32 D_8009F59C;
s32 D_8009F5A0;

/* Two tables of 20 values from func_80019720, func_80019668's and
   func_800196C4's, and where each is. */
s32 D_8009F5A8;
s32 D_8009F5AC;
extern s32 D_800A0480[20];
extern s32 D_800A04D0[20];

/* func_80019828's table of 0x400 halfwords (A104's func_80019904 reads
   it). */
u16 *D_8009F5B0;

/* A874's (its .sdata): the state of func_80019720. */
s32 D_8009F214;

void func_80013A14(void) {
    MATRIX m;

    SetBackColor(0x40, 0x40, 0x40);
    m.m[0][0] = m.m[1][0] = m.m[2][0] = 0x1000;
    m.m[0][1] = m.m[0][2] = m.m[1][1] = m.m[1][2] = m.m[2][1] = m.m[2][2] = 0;
    SetColorMatrix(&m);
    D_8009FA1C = func_80017EBC(0x400, 2);
    D_8009F578 = func_80017EBC(0x800, 2);
    D_8009F57C = func_80017EBC(0x100, 2);
    D_8009F580 = 0;
}

void func_80013AA0(s32 arg0, s32 arg1) {
    D_8009F580 = (arg1 << 8) | arg0;
}

void func_80013AB4(void) {
    func_800181D4(D_8009FA1C);
    func_800181D4(D_8009F578);
    func_800181D4(D_8009F57C);
}

void func_80013AF0(UnkStruct_80013AF0 *inst, UnkStruct_80017668 *model, s32 flags) {
    inst->unk0 = model;
    if (model == NULL) {
        inst->unk40 = 0;
        inst->unk44 = 0;
        inst->unk46 = 0;
    } else {
        inst->unk40 = model->unk34->unk8[0].unkC << 4;
        inst->unk44 = inst->unk0->unk34->unk8[0].unk8;
        inst->unk46 = inst->unk0->unk34->unk8[0].unkE;
    }
    inst->unk48 = 0;
    inst->unk4A = 0;
    if (flags & 0x80000) {
        inst->unk4A = 0x10;
    }
    if (flags & 0x8000) {
        inst->unk4A |= 8;
    }
    if (flags & 0x10000) {
        inst->unk4A |= 4;
    }
    if (model != NULL && (model->unkC >> 30) & 1) {
        inst->unk4A |= 0x40;
    }
}

void func_80013BD8(UnkStruct_80013AF0 *inst, UnkStruct_80017668 *model, s32 flags) {
    func_80013AF0(inst, model, flags);
    if (model != NULL) {
        COPY_ROTATION(inst->unk4.unk0, (s32 *) &D_8009AA38);
    }
}

void func_80013C80(void) {
    func_8001A81C(&D_8009F9E4->unk28, &D_8009A228, &D_800A02E0);
}

void func_80013CB8(s32 i, UnkStruct_80013CB8 *part, s16 *values, s32 frame) {
    UnkStruct_800188D0 m;
    u8 flags;
    UnkStruct_800188D0 *out;
    UnkStruct_800188D0 *parent;

    flags = part->unk7;
    func_80018DC0((flags & 4) ? part->unkE : values[frame + (u16) part->unkE],
                  (flags & 2) ? part->unk10 : values[frame + (u16) part->unk10],
                  (flags & 1) ? part->unk12 : values[frame + (u16) part->unk12], &m);
    m.unk24.unk0 = ((flags & 0x20) ? part->unk8 : values[frame + (u16) part->unk8]) << 4;
    m.unk24.unk4 = ((flags & 0x10) ? part->unkA : values[frame + (u16) part->unkA]) << 4;
    m.unk24.unk8 = ((flags & 8) ? part->unkC : values[frame + (u16) part->unkC]) << 4;
    out = &D_800A0300[i];
    parent = &D_800A0300[i - 1];
    func_80010820(parent);
    func_8001006C(m.unk0, out->unk0, 4);
    out->unk24.unk0 += parent->unk24.unk0;
    out->unk24.unk4 += parent->unk24.unk4;
    out->unk24.unk8 += parent->unk24.unk8;
}

INCLUDE_ASM("asm/nonmatchings/4214", func_80013ECC);

#ifdef NON_MATCHING
/* TODO */
s32 func_80013F08(UnkStruct_80013AF0 *inst) {
    SVECTOR p;
    SVECTOR *v;
    s32 frame;
    UnkStruct_80017668 *model;
    UnkStruct_80013CB8 *part;
    UnkStruct_8001047C *screen;
    u8 *clip;
    UnkStruct_8001428C *verts;
    s32 i;

    model = inst->unk0;
    frame = 0;
    if (!((model->unkC >> 25) & 1)) {
        frame = inst->unk48;
    }
    func_800178DC(&inst->unk4, D_800A0300);
    func_80010750(D_800A0300);
    func_800101D4(&inst->unk0->unk34->unk8[frame].unk0, &p, 1);
    if ((u8) func_80019E70(&p, inst->unk40) != 2) {
        return 0;
    }
    clip = D_8009F57C;
    screen = D_8009F578;
    if ((model->unkC >> 25) & 1) {
        part = model->unk14;
        D_8009F570 = D_8009FAE0;
        v = model->unk1C->unk4[0]->unk4;
        D_800A02F0 = D_800A02E0;
        D_8009F574 = v;
        func_80013ECC(&D_800A02F0);
        for (;;) {
            i = part->unk0;
            func_80013CB8(i, part, model->unk18, inst->unk48);
            func_80010750(&D_800A0300[i]);
            func_8001010C(&model->unk20->unk4[0]->unk4[part->unk1], &D_8009FAE0[part->unk1], part->unk2);
            func_8001047C(&model->unk1C->unk4[0]->unk4[part->unk3], &screen[part->unk3], &clip[part->unk3],
                          part->unk4);
            if (part->unk7 & 0x80) {
                break;
            }
            part++;
        }
    } else {
        func_8001AE14(D_800A0300, &D_800A02E0, &D_800A02F0);
        func_80013ECC(&D_800A02F0);
        verts = model->unk1C->unk4[frame];
        D_8009F574 = v = verts->unk4;
        D_8009F570 = model->unk20->unk4[frame]->unk4;
        func_8001047C(v, screen, clip, verts->unk0);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/4214", func_80013F08);
#endif

void func_80014164(UnkStruct_80014164 *where, UnkStruct_800188D0 *in, UnkStruct_800188D0 *out,
                   UnkStruct_800188D0 *view) {
    UnkStruct_800188D0 m;
    UnkStruct_800188D0 t;

    func_80018DC0(where->unkC, where->unkE, 0, &m);
    m.unk24.unk0 = where->unk0 << 4;
    m.unk24.unk4 = where->unk2 << 4;
    m.unk24.unk8 = where->unk4 << 4;
    func_80010820(&m);
    func_8001006C(in->unk0, t.unk0, 4);
    t.unk24.unk0 += m.unk24.unk0;
    t.unk24.unk4 += m.unk24.unk4;
    t.unk24.unk8 += m.unk24.unk8;
    func_80010820(view);
    func_8001006C(t.unk0, out->unk0, 4);
    out->unk24.unk0 += view->unk24.unk0;
    out->unk24.unk4 += view->unk24.unk4;
    out->unk24.unk8 += view->unk24.unk8;
}

#ifdef NON_MATCHING
/* TODO */
void func_8001428C(UnkStruct_80013AF0 *inst, UnkStruct_80014164 *where) {
    UnkStruct_800188D0 m;
    UnkStruct_800188D0 view;
    UnkStruct_80017668 *model;
    UnkStruct_80013CB8 *part;
    UnkStruct_8001047C *screen;
    u8 *clip;
    s32 i;

    model = inst->unk0;
    func_800178DC(&inst->unk4, &view);
    clip = D_8009F57C;
    screen = D_8009F578;
    COPY_MATRIX(&D_800A0300[0], (s32 *) &D_8009AA38);
    part = model->unk14;
    D_8009F570 = D_8009FAE0;
    D_800A02F0 = D_800A02E0;
    D_8009F574 = model->unk1C->unk4[0]->unk4;
    func_80013ECC(&D_800A02F0);
    for (;;) {
        i = part->unk0;
        func_80013CB8(i, part, model->unk18, inst->unk48);
        func_80014164(where, &D_800A0300[i], &m, &view);
        func_80010750(&m);
        func_8001010C(&model->unk20->unk4[0]->unk4[part->unk1], &D_8009FAE0[part->unk1], part->unk2);
        func_8001047C(&model->unk1C->unk4[0]->unk4[part->unk3], &screen[part->unk3], &clip[part->unk3],
                      part->unk4);
        if (part->unk7 & 0x80) {
            break;
        }
        part++;
        where++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/4214", func_8001428C);
#endif

INCLUDE_ASM("asm/nonmatchings/4214", func_80014490);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001484C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80014C64);

INCLUDE_ASM("asm/nonmatchings/4214", func_80015830);

/* Three points on the screen (each x | y << 16, as the GTE gives them):
   1 when they turn clockwise, else 0 and the three into out. */
s32 func_80015AF4(s32 a, s32 b, s32 c, s32 *out) {
    if (((s16) b - (s16) a) * ((c >> 16) - (a >> 16)) - ((s16) c - (s16) a) * ((b >> 16) - (a >> 16)) < 0) {
        return 1;
    }
    out[0] = a;
    out[1] = b;
    out[2] = c;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/4214", func_80015B68);

void func_80015F14(SVECTOR *n, CVECTOR *c, CVECTOR *out) {
    gte_ldv0(n);
    gte_ldrgb(c);
    gte_nccs();
    gte_strgb(out);
}

INCLUDE_ASM("asm/nonmatchings/4214", func_80015F38);

INCLUDE_ASM("asm/nonmatchings/4214", func_800164F4);

INCLUDE_ASM("asm/nonmatchings/4214", func_80016A64);

INCLUDE_ASM("asm/nonmatchings/4214", func_80016C88);

INCLUDE_ASM("asm/nonmatchings/4214", func_80016E6C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017058);

INCLUDE_ASM("asm/nonmatchings/4214", func_800172A8);

u8 func_80017508(UnkStruct_80013AF0 *inst, u32 *flags, s32 arg2) {
    u8 shown;

    if (inst->unk0 == NULL || (*flags & 0x20)) {
        return 0;
    }
    shown = func_80013F08(inst);
    if (shown) {
        func_80016A64(inst, (*flags >> 25) & 1, arg2);
    }
    return shown;
}

s32 func_800175A0(UnkStruct_80013AF0 *inst, s32 arg1, UnkStruct_80014164 *where, s32 arg3) {
    func_8001428C(inst, where);
    func_80017058(inst, arg3, arg1);
    return 1;
}

void func_800175F8(UnkStruct_80013AF0 *inst, s32 frame) {
    if (inst->unk48 == frame) {
        return;
    }
    inst->unk48 = frame;
    inst->unk40 = inst->unk0->unk34->unk8[frame].unkC << 4;
    inst->unk44 = inst->unk0->unk34->unk8[frame].unk8;
    inst->unk46 = inst->unk0->unk34->unk8[frame].unkE;
}

void func_80017668(UnkStruct_80013AF0 *inst, s32 i, UnkStruct_80044610 *out) {
    UnkStruct_80017668 *model;
    UnkStruct_8001428C *verts;
    SVECTOR *v;
    u8 j;

    model = inst->unk0;
    if ((model->unkC >> 25) & 1) {
        verts = model->unk38;
        v = verts->unk4;
        v += inst->unk48 * verts->unk0;
        func_80010750(&inst->unk4);
        func_80010234(&v[i], out, 1);
    } else {
        j = model->unk30[i];
        func_80010750(&inst->unk4);
        func_80010234(&model->unk1C->unk4[inst->unk48]->unk4[j], out, 1);
    }
}

void func_8001774C(void) {
    D_8009F9E4 = NULL;
    D_8009F588 = NULL;
    D_8009F58C = 0;
}

void func_80017764(void) {
    UnkStruct_80017994 *node;
    UnkStruct_80017994 *next;

    next = D_8009F588;
    while (next != NULL) {
        node = next;
        next = next->unk8C;
        func_800181D4(node);
    }
    D_8009F588 = NULL;
}

void func_800177AC(UnkStruct_80044610 *pos) {
    UnkStruct_80044610 v;

    D_8009F9E4->unk0 = *pos;
    D_8009F9E4->unk58.unk24 = *pos;
    func_8001A81C(&D_8009F9E4->unk28, pos, &v);
    v.unk0 = -v.unk0;
    v.unk4 = -v.unk4;
    v.unk8 = -v.unk8;
    D_8009F9E4->unk28.unk24 = v;
}

void func_80017860(s32 rx, s32 ry, s32 rz) {
    func_800188D0(rx, ry, rz, &D_8009F9E4->unk58);
    func_80018860(&D_8009F9E4->unk58, &D_8009F9E4->unk28);
    D_8009F9E4->unk18 = rz;
    D_8009F9E4->unk1C = ry;
    D_8009F9E4->unk20 = rx;
}

void func_800178DC(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out) {
    UnkStruct_80044610 saved;
    UnkStruct_80017994 *view;

    saved = m->unk24;
    view = D_8009F9E4;
    m->unk24.unk0 -= view->unk58.unk24.unk0;
    m->unk24.unk4 -= view->unk58.unk24.unk4;
    m->unk24.unk8 -= view->unk58.unk24.unk8;
    func_80010820(&view->unk28);
    /* the rotation's three rows and the translation */
    func_8001006C(m->unk0, out->unk0, 4);
    m->unk24 = saved;
}

s32 func_80017994(void) {
    UnkStruct_80017994 *node;
    UnkStruct_80017994 *tail;

    node = func_80017EBC(sizeof(UnkStruct_80017994), 2);
    COPY_MATRIX(&node->unk28, (s32 *) &D_8009AA38);
    COPY_MATRIX(&node->unk58, (s32 *) &D_8009AA38);
    node->unk88 = D_8009F58C++;
    node->unk8C = NULL;
    node->unk90 = NULL;
    tail = D_8009F588;
    if (tail != NULL) {
        while (tail->unk8C != NULL) {
            tail = tail->unk8C;
        }
        tail->unk8C = node;
        node->unk90 = tail;
    } else {
        D_8009F588 = node;
    }
    return node->unk88;
}

UnkStruct_80017994 *func_80017B28(s32 id) {
    UnkStruct_80017994 *node;

    for (node = D_8009F588; node != NULL; node = node->unk8C) {
        if (id == node->unk88) {
            return node;
        }
    }
    return NULL;
}

void func_80017B60(s32 id) {
    D_8009F9E4 = func_80017B28(id);
}

s32 func_80017B88(void) {
    return D_8009F594 >= D_8009F5A0;
}

void func_80017BA0(void) {
    if (D_8009FA9C != NULL) {
        func_8001E2C0(D_8009FA9C);
    }
    if (D_8009F590 != NULL) {
        func_8001E2C0(D_8009F590);
    }
    D_8009FA9C = NULL;
    D_8009F590 = NULL;
}

void func_80017BE8(void) {
    D_8009F59C = 0x203;
    D_8009FA9C = NULL;
    D_8009F590 = NULL;
    D_8009F5A0 = 0x182;
    D_8009F590 = func_8001E240(0x810, 3);
    D_8009F9E8 = 0x15A000;
    for (D_8009FA9C = func_8001E240(D_8009F9E8, 3); D_8009FA9C == NULL; D_8009FA9C = func_8001E240(D_8009F9E8, 3)) {
        D_8009F9E8 -= 0x1000;
    }
}

void func_80017C68(s32 size0, s32 count0, s32 size1, s32 count1, s32 size2, s32 count2) {
    s32 *ranges;
    s32 base;
    s32 size;

    size = D_8009F9E8;
    ranges = D_8009F590;
    D_8009F594 = 3;
    base = (s32) D_8009FA9C;
    D_8009F598 = 1;
    ranges[0] = base;
    ranges[1] = base;
    ranges[2] = base + size;
    ranges[3] = base + size;
    D_8009F9D0 = func_800194DC(count0, size0, 2);
    D_8009FA4C = func_800194DC(count2, size2, 2);
    D_8009FAAC = func_800194DC(count1, size1, 2);
}

void func_80017D20(void) {
    func_800181D4(D_8009FA4C);
    func_800181D4(D_8009FAAC);
    func_800181D4(D_8009F9D0);
}

s32 func_80017D5C(s32 size) {
    s32 i;
    s32 *range;

    range = &D_8009F590[D_8009F598];
    for (i = D_8009F598; i < D_8009F594; i += 2, range += 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    range = &D_8009F590[1];
    for (i = 1; i < D_8009F598; i += 2, range += 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    return -1;
}

s32 func_80017E0C(s32 size) {
    s32 i;
    s32 *range;

    range = &D_8009F590[D_8009F598 - 2];
    for (i = D_8009F598 - 2; i > 0; i -= 2, range -= 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    range = &D_8009F590[D_8009F594 - 2];
    for (i = D_8009F594 - 2; i >= D_8009F598; i -= 2, range -= 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    return -1;
}

void *func_80017EBC(s32 size, s32 kind) {
    s32 *block;
    s32 retry;
    s32 i;
    UnkStruct_800194DC *pool;

    if (size == 0) {
        return NULL;
    }
    block = NULL;
    retry = 1;
    for (;;) {
        switch (kind) {
            case 0:
                block = func_8001E240(size, 0);
                if (block != NULL || !retry) {
                    return block;
                }
                kind = 2;
                retry = 0;
                continue;
            case 2:
                size += 7;
                size &= ~3;
                i = func_80017D5C(size);
                if (i < 0) {
                    goto fail;
                }
                block = (s32 *) D_8009F590[i];
                D_8009F598 = i;
                *block++ = size;
                if ((D_8009F590[i] += size) == D_8009F590[i + 1]) {
                    if (D_8009F594 >= 4) {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * 4);
                        D_8009F594 -= 2;
                    }
                }
                return block;
            case 1:
                size += 7;
                size &= ~3;
                i = func_80017E0C(size);
                if (i < 0) {
                fail:
                    size -= 4;
                    kind = 0;
                    retry = 0;
                    continue;
                }
                block = (s32 *) (D_8009F590[i + 1] -= size);
                *block++ = size;
                if (D_8009F590[i] == D_8009F590[i + 1]) {
                    if (D_8009F594 >= 4) {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * 4);
                        D_8009F594 -= 2;
                        if (D_8009F598 >= i + 2) {
                            D_8009F598 -= 2;
                        }
                    }
                }
                return block;
            case 3:
                if (D_8009FA4C->unk0 >= size && D_8009FA4C->unkC > 0) {
                    pool = D_8009FA4C;
                } else if (D_8009FAAC->unk0 >= size && D_8009FAAC->unkC > 0) {
                    pool = D_8009FAAC;
                } else if (D_8009F9D0->unkC > 0) {
                    pool = D_8009F9D0;
                } else {
                    kind = 1;
                    continue;
                }
                block = func_800195A4(pool);
                break;
        }
        return block;
    }
}

s32 func_8001814C(s32 addr) {
    s32 lo;
    s32 hi;
    s32 mid;
    s32 *ranges;

    hi = D_8009F594 - 1;
    ranges = D_8009F590;
    lo = 0;
    while (hi - lo >= 2) {
        mid = (lo + hi) / 2;
        if (addr < ranges[mid]) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    if (addr >= ranges[hi]) {
        return hi;
    }
    return lo;
}

void func_800181D4(void *block) {
    s32 *start;
    s32 end;
    s32 i;
    s32 old;
    s32 count;

    if (((s32) block >= (s32) D_8009FA4C && (s32) block < (s32) D_8009FA4C->unk4)) {
        func_800195D0(D_8009FA4C, block);
    } else if (((s32) block >= (s32) D_8009F9D0 && (s32) block < (s32) D_8009F9D0->unk4)) {
        func_800195D0(D_8009F9D0, block);
    } else if (((s32) block >= (s32) D_8009FAAC && (s32) block < (s32) D_8009FAAC->unk4)) {
        func_800195D0(D_8009FAAC, block);
    } else if ((s32) block >= D_8009F590[0] && (s32) block < D_8009F590[D_8009F594]) {
        block = (s32 *) block - 1;
        start = block;
        i = func_8001814C((s32) start);
        end = (s32) start + *start;
        if ((s32) start == D_8009F590[i]) {
            if (end == D_8009F590[i + 1]) {
                if (i != 0) {
                    if (i == D_8009F594 - 1) {
                        D_8009F590[i] = end;
                    } else {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * 4);
                        D_8009F594 -= 2;
                        if (D_8009F598 >= i) {
                            D_8009F598 -= 2;
                        }
                    }
                } else {
                    D_8009F590[1] = (s32) start;
                }
            } else if (i > 0) {
                D_8009F590[i] = end;
            } else {
                func_8001E44C(D_8009F590 + 3, D_8009F590 + 1, D_8009F594 * 4);
                D_8009F590[1] = (s32) start;
                D_8009F590[2] = end;
                D_8009F594 += 2;
                D_8009F598 += 2;
            }
        } else if (end == D_8009F590[i + 1]) {
            count = D_8009F594;
            if (i + 1 < count) {
                D_8009F590[i + 1] = (s32) start;
            } else {
                old = D_8009F590[count];
                D_8009F590[count] = (s32) start;
                D_8009F590[count + 1] = end;
                D_8009F594 = count + 2;
                D_8009F590[count + 2] = old;
            }
        } else {
            func_8001E44C(D_8009F590 + i + 3, D_8009F590 + i + 1, (D_8009F594 - i) * 4);
            D_8009F594 += 2;
            if (i < D_8009F598) {
                D_8009F598 += 2;
            }
            D_8009F590[i + 1] = (s32) start;
            D_8009F590[i + 2] = end;
        }
    } else {
        func_8001E2C0(block);
    }
}

s32 func_80018460(s32 *block) {
    return block[-1];
}

void func_8001846C(s32 angle, s32 *arg1, s32 *arg2) {
    s32 i;
    s32 a;
    s32 b;

    angle &= 0xFFF;
    i = angle & 0x3FF;
    a = D_8009A234[i] << 1;
    b = D_8009A234[0x400 - i] << 1;
    switch (angle >> 10) {
        case 0:
            *arg1 = a;
            *arg2 = b;
            break;
        case 1:
            *arg1 = b;
            *arg2 = -a;
            break;
        case 2:
            *arg1 = -a;
            *arg2 = -b;
            break;
        case 3:
            *arg1 = -b;
            *arg2 = a;
            break;
    }
}

s32 func_80018534(s32 angle) {
    s32 i;
    s32 a;

    angle &= 0xFFF;
    i = angle & 0x3FF;
    if (angle & 0x400) {
        i = 0x400 - i;
    }
    a = D_8009A234[i] << 1;
    if (angle & 0x800) {
        a = -a;
    }
    return a;
}

s32 func_80018580(s32 x, s32 y) {
    u8 octant;
    s32 ax;
    s32 ay;

    if (x == 0 && y == 0) {
        return 0;
    }
    octant = (u32) x >> 31;
    ax = ((x >> 31) + x) ^ (x >> 31);
    ay = ((y >> 31) + y) ^ (y >> 31);
    if (y < 0) {
        octant = ((u32) x >> 31) | 2;
    }
    if (ax < ay) {
        octant |= 4;
    }
    switch (octant) {
        case 7:
            return -0x40 - ax * 32 / ay;
        case 6:
            return ax * 32 / ay - 0x40;
        case 5:
            return ax * 32 / ay + 0x40;
        case 4:
            return 0x40 - ax * 32 / ay;
        case 3:
            return ay * 32 / ax - 0x80;
        case 2:
            return -(ay * 32 / ax);
        case 1:
            return 0x80 - ay * 32 / ax;
        case 0:
            return ay * 32 / ax;
    }
    return 0;
}

u32 func_800187C8(u32 value) {
    u32 root;
    u32 rem;
    u32 trial;
    s32 i;

    root = 0;
    rem = root;
    i = 23;
    do {
        rem = (rem << 2) | (value >> 30);
        root <<= 1;
        trial = (root << 1) + 1;
        value <<= 2;
        if (rem >= trial) {
            rem -= trial;
            root++;
        }
    } while (--i != -1);
    return root;
}

u32 func_80018818(u32 divisor) {
    u32 rem;
    u32 quot;
    u32 carry;
    s32 i;

    rem = 2;
    quot = 0;
    carry = quot;
    for (i = 32; i > 0; i--) {
        quot <<= 1;
        if (carry != 0 || divisor < rem) {
            rem -= divisor;
            quot |= 1;
        }
        carry = rem & 0x80000000;
        rem <<= 1;
    }
    return quot;
}

void func_80018860(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out) {
    UnkStruct_80044610 *t;

    func_80019470(m, out);
    t = &out->unk24;
    func_8001A81C(out, &m->unk24, t);
    t->unk0 = -t->unk0;
    t->unk4 = -t->unk4;
    t->unk8 = -t->unk8;
}

#ifdef NON_MATCHING
/* TODO */
void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m) {
    s32 sy;
    s32 cy;
    s32 sx;
    s32 cx;
    s32 sz;
    s32 cz;
    s32 sxsy;
    s32 sxcy;

    rz &= 0xFFF;
    ry &= 0xFFF;
    rx &= 0xFFF;

    if (rz == 0) {
        if (ry == 0) {
            m->unk0[1].unk4 = 0x10000;
            m->unk0[2].unk4 = 0;
            m->unk0[1].unk8 = 0;
            m->unk0[1].unk0 = 0;
            m->unk0[0].unk4 = 0;
            if (rx != 0) {
                func_8001846C(rx, &sy, &cy);
                sxcy = cy;
                m->unk0[0].unk0 = sxcy;
                m->unk0[2].unk8 = sxcy;
                m->unk0[2].unk0 = sy;
                m->unk0[0].unk8 = -sy;
            } else {
                m->unk0[2].unk8 = 0x10000;
                m->unk0[0].unk0 = 0x10000;
                m->unk0[2].unk0 = 0;
                m->unk0[0].unk8 = 0;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                m->unk0[0].unk0 = 0x10000;
                m->unk0[2].unk0 = 0;
                m->unk0[1].unk0 = 0;
                m->unk0[0].unk8 = 0;
                m->unk0[0].unk4 = 0;
                m->unk0[1].unk8 = sx;
                m->unk0[1].unk4 = cx;
                m->unk0[2].unk8 = cx;
                m->unk0[2].unk4 = -sx;
            } else {
                func_8001846C(rx, &sy, &cy);
                m->unk0[0].unk0 = cy;
                m->unk0[0].unk4 = 0;
                m->unk0[0].unk8 = -sy;
                m->unk0[1].unk4 = cx;
                m->unk0[2].unk4 = -sx;
                sx >>= 2;
                cx >>= 2;
                sy >>= 2;
                cy >>= 2;
                m->unk0[1].unk0 = (sx * sy) >> 12;
                m->unk0[1].unk8 = (sx * cy) >> 12;
                m->unk0[2].unk0 = (cx * sy) >> 12;
                m->unk0[2].unk8 = (cx * cy) >> 12;
            }
        }
    } else {
        func_8001846C(rz, &sz, &cz);
        if (ry == 0) {
            if (rx == 0) {
                m->unk0[2].unk0 = 0;
                m->unk0[0].unk0 = cz;
                m->unk0[2].unk8 = 0x10000;
                m->unk0[2].unk4 = 0;
                m->unk0[1].unk8 = 0;
                m->unk0[0].unk8 = 0;
                m->unk0[1].unk4 = cz;
                m->unk0[0].unk4 = sz;
                m->unk0[1].unk0 = -sz;
            } else {
                func_8001846C(rx, &sy, &cy);
                m->unk0[2].unk0 = sy;
                m->unk0[0].unk4 = sz;
                m->unk0[1].unk4 = cz;
                m->unk0[2].unk4 = 0;
                m->unk0[2].unk8 = cy;
                sz >>= 2;
                cz >>= 2;
                sy >>= 2;
                cy >>= 2;
                m->unk0[0].unk0 = (cz * cy) >> 12;
                m->unk0[0].unk8 = -(cz * sy) >> 12;
                m->unk0[1].unk0 = -(sz * cy) >> 12;
                m->unk0[1].unk8 = (sz * sy) >> 12;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                m->unk0[0].unk0 = cz;
                m->unk0[1].unk0 = -sz;
                m->unk0[2].unk0 = 0;
                m->unk0[2].unk4 = -sx;
                m->unk0[2].unk8 = cx;
                sz >>= 2;
                cz >>= 2;
                sx >>= 2;
                cx >>= 2;
                m->unk0[0].unk4 = (sz * cx) >> 12;
                m->unk0[0].unk8 = (sz * sx) >> 12;
                m->unk0[1].unk4 = (cz * cx) >> 12;
                m->unk0[1].unk8 = (cz * sx) >> 12;
            } else {
                func_8001846C(rx, &sy, &cy);
                m->unk0[2].unk4 = -sx;
                sz >>= 2;
                sx >>= 2;
                sxsy = (sz * sx) >> 14;
                cz >>= 2;
                cy >>= 2;
                sy >>= 2;
                cx >>= 2;
                sxcy = (sx * cz) >> 14;
                m->unk0[0].unk0 = (cz * cy + sxsy * sy) >> 12;
                m->unk0[0].unk4 = (sz * cx) >> 12;
                m->unk0[0].unk8 = (sxsy * cy - cz * sy) >> 12;
                m->unk0[1].unk4 = (cz * cx) >> 12;
                m->unk0[2].unk0 = (cx * sy) >> 12;
                m->unk0[2].unk8 = (cx * cy) >> 12;
                m->unk0[1].unk0 = (sxcy * sy - sz * cy) >> 12;
                m->unk0[1].unk8 = (sz * sy + sxcy * cy) >> 12;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/4214", func_800188D0);
#endif

#ifdef NON_MATCHING
/* TODO */
void func_80018DC0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m) {
    s32 sy;
    s32 cy;
    s32 sx;
    s32 cx;
    s32 sz;
    s32 cz;
    s32 sxsy;
    s32 sxcy;

    rz &= 0xFFF;
    ry &= 0xFFF;
    rx &= 0xFFF;

    if (rz == 0) {
        if (ry == 0) {
            m->unk0[1].unk4 = 0x10000;
            m->unk0[2].unk4 = 0;
            m->unk0[1].unk8 = 0;
            m->unk0[1].unk0 = 0;
            m->unk0[0].unk4 = 0;
            if (rx != 0) {
                func_8001846C(rx, &sy, &cy);
                sxcy = cy;
                m->unk0[0].unk0 = sxcy;
                m->unk0[2].unk8 = sxcy;
                m->unk0[2].unk0 = sy;
                m->unk0[0].unk8 = -sy;
            } else {
                m->unk0[2].unk8 = 0x10000;
                m->unk0[0].unk0 = 0x10000;
                m->unk0[2].unk0 = 0;
                m->unk0[0].unk8 = 0;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                m->unk0[0].unk0 = 0x10000;
                m->unk0[2].unk0 = 0;
                m->unk0[1].unk0 = 0;
                m->unk0[0].unk8 = 0;
                m->unk0[0].unk4 = 0;
                m->unk0[1].unk8 = sx;
                m->unk0[1].unk4 = cx;
                m->unk0[2].unk8 = cx;
            } else {
                func_8001846C(rx, &sy, &cy);
                m->unk0[0].unk0 = cy;
                m->unk0[0].unk4 = 0;
                m->unk0[0].unk8 = -sy;
                m->unk0[1].unk4 = cx;
                m->unk0[2].unk4 = -sx;
                sx >>= 2;
                cx >>= 2;
                sy >>= 2;
                cy >>= 2;
                m->unk0[1].unk0 = (sx * sy) >> 12;
                m->unk0[1].unk8 = (sx * cy) >> 12;
                m->unk0[2].unk0 = (cx * sy) >> 12;
                m->unk0[2].unk8 = (cx * cy) >> 12;
            }
        }
    } else {
        func_8001846C(rz, &sz, &cz);
        if (ry == 0) {
            if (rx == 0) {
                m->unk0[2].unk0 = 0;
                m->unk0[0].unk0 = cz;
                m->unk0[2].unk8 = 0x10000;
                m->unk0[2].unk4 = 0;
                m->unk0[1].unk8 = 0;
                m->unk0[0].unk8 = 0;
                m->unk0[1].unk4 = cz;
                m->unk0[0].unk4 = sz;
                m->unk0[1].unk0 = -sz;
            } else {
                func_8001846C(rx, &sy, &cy);
                m->unk0[0].unk8 = -sy;
                m->unk0[1].unk0 = -sz;
                m->unk0[1].unk4 = cz;
                m->unk0[1].unk8 = 0;
                m->unk0[2].unk8 = cy;
                sz >>= 2;
                cz >>= 2;
                sy >>= 2;
                cy >>= 2;
                m->unk0[0].unk0 = (cz * cy) >> 12;
                m->unk0[0].unk4 = (sz * cy) >> 12;
                m->unk0[2].unk0 = (cz * sy) >> 12;
                m->unk0[2].unk4 = (sz * sy) >> 12;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                m->unk0[0].unk0 = cz;
                m->unk0[0].unk4 = sz;
                m->unk0[0].unk8 = 0;
                m->unk0[1].unk8 = sx;
                m->unk0[2].unk8 = cx;
                sz >>= 2;
                cz >>= 2;
                sx >>= 2;
                cx >>= 2;
                m->unk0[1].unk0 = -(sz * cx) >> 12;
                m->unk0[1].unk4 = (cz * cx) >> 12;
                m->unk0[2].unk0 = (sz * sx) >> 12;
                m->unk0[2].unk4 = -(cz * sx) >> 12;
            } else {
                func_8001846C(rx, &sy, &cy);
                m->unk0[0].unk8 = -sy;
                sz >>= 2;
                sx >>= 2;
                cz >>= 2;
                cy >>= 2;
                sy >>= 2;
                cx >>= 2;
                sxsy = (sx * sy) >> 14;
                sxcy = (cx * sy) >> 14;
                m->unk0[0].unk0 = (cz * cy) >> 12;
                m->unk0[0].unk4 = (sz * cy) >> 12;
                m->unk0[1].unk0 = (cz * sxsy - sz * cx) >> 12;
                m->unk0[1].unk4 = (sz * sxsy + cz * cx) >> 12;
                m->unk0[1].unk8 = (sx * cy) >> 12;
                m->unk0[2].unk0 = (sz * sx + cz * sxcy) >> 12;
                m->unk0[2].unk4 = (sz * sxcy - cz * sx) >> 12;
                m->unk0[2].unk8 = (cx * cy) >> 12;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/4214", func_80018DC0);
#endif

void func_800192AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m) {
    func_80010974(a, b, &m->unk0[0]);
    func_8001A180(&m->unk0[0]);
    func_80010974(&m->unk0[0], a, &m->unk0[2]);
    m->unk0[1] = *a;
}

void func_80019310(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m) {
    func_80010974(b, a, &m->unk0[0]);
    func_8001A180(&m->unk0[0]);
    func_80010974(a, &m->unk0[0], &m->unk0[1]);
    m->unk0[2] = *a;
}

void func_8001937C(UnkStruct_80044610 *a, UnkStruct_800188D0 *m) {
    m->unk0[0].unk0 = 0;
    m->unk0[0].unk4 = -a->unk8;
    m->unk0[0].unk8 = a->unk0;
    func_8001A180(&m->unk0[0]);
    func_80010974(a, &m->unk0[0], &m->unk0[1]);
    m->unk0[2] = *a;
}

void func_800193F8(UnkStruct_80044610 *a, UnkStruct_800188D0 *m) {
    m->unk0[0].unk0 = a->unk8;
    m->unk0[0].unk4 = 0;
    m->unk0[0].unk8 = -a->unk0;
    func_8001A180(&m->unk0[0]);
    func_80010974(a, &m->unk0[0], &m->unk0[1]);
    m->unk0[2] = *a;
}

void func_80019470(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out) {
    out->unk0[0].unk0 = m->unk0[0].unk0;
    out->unk0[0].unk4 = m->unk0[1].unk0;
    out->unk0[0].unk8 = m->unk0[2].unk0;
    out->unk0[1].unk0 = m->unk0[0].unk4;
    out->unk0[1].unk4 = m->unk0[1].unk4;
    out->unk0[1].unk8 = m->unk0[2].unk4;
    out->unk0[2].unk0 = m->unk0[0].unk8;
    out->unk0[2].unk4 = m->unk0[1].unk8;
    out->unk0[2].unk8 = m->unk0[2].unk8;
}

UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2) {
    UnkStruct_800194DC *pool;
    void **block;
    void *prev;
    s32 total;

    size = (size + 3) & ~3;
    total = count * size + sizeof(UnkStruct_800194DC);
    pool = func_80017EBC(total, arg2);
    if (pool != NULL) {
        prev = NULL;
        block = (void **) (pool + 1);
        pool->unk8 = count;
        pool->unkC = count;
        pool->unk0 = size;
        pool->unk4 = (u8 *) (total + (uintptr_t) pool);
        while (count-- > 0) {
            *block = prev;
            prev = block;
            block = (void **) ((u8 *) prev + size);
        }
        pool->unk10 = prev;
    }
    return pool;
}

void func_80019584(UnkStruct_800194DC *pool) {
    func_800181D4(pool);
}

void *func_800195A4(UnkStruct_800194DC *pool) {
    void **block;

    block = pool->unk10;
    if (block != NULL) {
        pool->unk10 = *block;
        pool->unkC--;
    }
    return block;
}

void func_800195D0(UnkStruct_800194DC *pool, void *block) {
    *(void **) block = pool->unk10;
    pool->unk10 = block;
    pool->unkC++;
}

s32 func_800195F0(u32 value) {
    s32 count;

    count = 32;
    if ((value << 16) != 0) {
        value <<= 16;
        count = 16;
    }
    if ((value << 8) != 0) {
        value <<= 8;
        count -= 8;
    }
    if ((value << 4) != 0) {
        value <<= 4;
        count -= 4;
    }
    if ((value << 2) != 0) {
        value <<= 2;
        count -= 2;
    }
    if ((value << 1) != 0) {
        value <<= 1;
        count -= 1;
    }
    if (value != 0) {
        count -= 1;
    }
    return count;
}

s32 func_80019668(void) {
    s32 i;
    s32 j;

    i = D_8009F5A8 - 1;
    j = D_8009F5A8 + 2;
    if (i < 0) {
        i = 19;
    } else if (j >= 20) {
        j = D_8009F5A8 - 18;
    }
    D_8009F5A8 = i;
    return D_800A0480[i] += D_800A0480[j];
}

s32 func_800196C4(void) {
    s32 i;
    s32 j;

    i = D_8009F5AC - 1;
    j = D_8009F5AC + 2;
    if (i < 0) {
        i = 19;
    } else if (j >= 20) {
        j = D_8009F5AC - 18;
    }
    D_8009F5AC = i;
    return D_800A04D0[i] += D_800A04D0[j];
}

s32 func_80019720(void) {
    u32 hi;
    u32 lo;

    hi = ((u32) D_8009F214 >> 16) * 16807;
    lo = (D_8009F214 & 0xFFFF) * 16807;
    D_8009F214 = lo + ((hi & 0x7FFF) << 16) + (hi >> 15);
    if (D_8009F214 < 0) {
        D_8009F214 -= 0x7FFFFFFF;
    }
    return D_8009F214;
}

void func_800197A8(s32 seed) {
    s32 i;

    D_8009F214 = seed;
    D_8009F5A8 = 20;
    D_8009F5AC = 20;
    for (i = 0; i < 20; i++) {
        D_800A0480[i] = func_80019720();
    }
    for (i = 0; i < 20; i++) {
        D_800A04D0[i] = func_80019720();
    }
}

void func_80019828(void) {
    s32 i;
    s32 j;
    u32 x;
    s32 shift;

    D_8009F5B0 = func_80017EBC(0x400 * sizeof(u16), 2);
    for (i = 0, j = 0; j < 0x400; i++, j++) {
        x = func_800187C8(func_80018818(i));
        shift = 21;
        if (x != 0) {
            shift -= Lzc(x);
        }
        if (shift > 0) {
            x >>= shift;
        }
        x <<= 5;
        x |= shift;
        D_8009F5B0[j] = x;
    }
    func_800197A8(0x457);
}

void func_800198DC(void) {
    if (D_8009F5B0 != NULL) {
        func_800181D4(D_8009F5B0);
    }
}
