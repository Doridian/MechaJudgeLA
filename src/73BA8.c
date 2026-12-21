#include "common.h"
#include "psyq/libc.h"
#include "73BA8.h"
#include "356F8.h"
#include "4214.h"
#include "48F14.h"
#include "550BC.h"
#include "A16C.h"
#include "text0.h"
#include "game/model.h"

/* The missions in "PA\\": hk, joke, ovmp, slim, conft. */
extern char *D_8009C1CC[5];
/* ("CW\" and "PA\": 670C4's .sdata, $gp-relative here) */
char *D_8009F3D8;
char *D_8009F3E0;

static UnkStruct_8009F930 *D_8009F930;
static UnkStruct_800194DC *D_8009F934; /* a pool of 250 models */
static UnkStruct_8009F938 *D_8009F938; /* the grid: D_8009F93C by D_8009F940 */
static s32 D_8009F93C;
static s32 D_8009F940;
static s32 D_8009F944;

char *func_800833A8(char *name) {
    u32 i;

    for (i = 0; i < 5; i++) {
        if (strcmp(name, D_8009C1CC[i]) == 0) {
            break;
        }
    }
    if (i == 5) {
        return D_8009F3D8;
    }
    return D_8009F3E0;
}

void func_80083428(void) {
    func_80019584(D_8009F934);
    D_8009F934 = NULL;
    if (D_8009F938 != NULL) {
        func_800181D4(D_8009F938);
    }
    D_8009F938 = NULL;
    if (D_8009F930 != NULL) {
        func_800181D4(D_8009F930);
    }
}

void func_8008347C(void) {
    D_8009F944 = 0;
    D_8009F938 = NULL;
    D_8009F934 = func_800194DC(250, sizeof(UnkStruct_8008363C), 2);
    D_8009F930 = func_80017EBC(sizeof(UnkStruct_8009F930), 2);
    D_8009F930->unk0 = -1;
}

void func_800834C4(s32 width, s32 height) {
    UnkStruct_8009F938 *cells;
    s32 count;
    s32 i;

    count = width * height;
    D_8009F940 = height;
    D_8009F93C = width;
    D_8009F938 = cells = func_80017EBC(count * sizeof(UnkStruct_8009F938), 2);
    for (i = count - 1; i >= 0; i--) {
        cells[i].unk0 = NULL;
        cells[i].unk4 = 0;
    }
}

/* The sounds' time: one that has run out goes unless it is still heard. */
void func_8008352C(s32 dt) {
    UnkStruct_8009F930 *slots;
    UnkStruct_8008352C *slot;
    UnkStruct_8008363C *model;
    s32 bit;
    s32 done;
    s32 free;

    bit = 1;
    slots = D_8009F930;
    free = slots->unk0;
    slot = slots->unk4;
    for (done = free; done != -1; done |= bit, bit <<= 1, slot++) {
        slot->unk4 -= dt;
        if (!(done & bit) && slot->unk4 < 0) {
            model = slot->unk0;
            if (func_80045768(model->unk54 | 0x40000000, slot->unk6) != 0) {
                slot->unk4 = 300;
            } else {
                free |= bit;
                model->unk0.unk0.unk4B = -1;
                func_800457B8(model->unk54 | 0x40000000, slot->unk6);
            }
        }
    }
    slots->unk0 = free;
}

#ifdef NON_MATCHING
/* 2 differing words (us 2, eu 2, de 2): where the loop's start clears n */
/* A model that is drawn is heard. */
void func_8008363C(UnkStruct_8008363C *model) {
    UnkStruct_8009F930 *slots;
    UnkStruct_8008352C *slot;
    s32 index;
    s32 n;
    u32 free;
    u32 bits;
    u32 mask;
    s32 half;

    slots = D_8009F930;
    if (model->unk0.unk0.unk4B < 0) {
        free = slots->unk0;
        if (free == 0) {
            return;
        }
        index = func_80045678(model->unk57, model->unk54 | 0x40000000, model->unk0.unk0.unk34.unk0, model->unk0.unk0.unk34.unk8, -1);
        if (index < 0) {
            return;
        }
        half = 16;
        mask = 0xFFFF;
        bits = free;
        n = 0;
        do {
            if (!(bits & mask)) {
                n += half;
                bits >>= half;
            }
            half >>= 1;
            mask >>= half;
        } while (half != 0);
        slot = &slots->unk4[n];
        slots->unk0 = free & ~(1 << n);
        model->unk0.unk0.unk4B = n;
        slot->unk0 = model;
        slot->unk4 = 300;
        slot->unk6 = index;
    } else {
        slot = &slots->unk4[model->unk0.unk0.unk4B];
        slot->unk4 = 900;
        if (model->unk56 != 0) {
            func_8004572C(model->unk54 | 0x40000000, model->unk0.unk0.unk34.unk0, model->unk0.unk0.unk34.unk8, -1, slot->unk6);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/73BA8", func_8008363C);
#endif

u16 func_80083764(s32 z, s32 x, s32 z0, s32 z1, s32 x0, s32 x1) {
    s32 i;
    s32 col;
    s32 row;
    s32 mask;

    if ((z0 >> 17) != (z >> 17)) {
        z0 = 0;
    } else {
        z0 = (z0 >> 15) & 3;
    }
    if ((z1 >> 17) != (z >> 17)) {
        z1 = 3;
    } else {
        z1 = (z1 >> 15) & 3;
    }
    if ((x0 >> 17) != (x >> 17)) {
        x0 = 0;
    } else {
        x0 = (x0 >> 15) & 3;
    }
    if ((x1 >> 17) != (x >> 17)) {
        x1 = 3;
    } else {
        x1 = (x1 >> 15) & 3;
    }
    i = z0 + x0 * 4;
    mask = 0;
    do {
        col = i & 3;
        if (col >= z0 && col <= z1) {
            row = i >> 2;
            if (row >= x0 && row <= x1) {
                mask |= 0x8000 >> i;
            }
        }
        i++;
    } while (i < 16);
    return mask;
}

/* Frees the models whose time is up, or one of a cell only, in the cells
   not drawn since `before`. */
void func_80083834(s32 before, u8 one) {
    UnkStruct_8009F930 *slots;
    UnkStruct_8008363C *model;
    UnkStruct_8008363C *prev;
    UnkStruct_8008363C *gone;
    UnkStruct_8008363C *next;
    UnkStruct_8008352C *slot;
    s32 n;
    s32 i;

    if (D_8009F938 == NULL) {
        return;
    }
    slots = D_8009F930;
    for (i = D_8009F93C * D_8009F940 - 1; i >= 0; i--) {
        if (D_8009F938[i].unk4 > before) {
            continue;
        }
        model = D_8009F938[i].unk0;
        while (model != NULL && !(model->unk4C & 0x80)) {
            if (model->unk50.unk0 < 0) {
                break;
            }
            if (D_8009FAA4 >= model->unk50.unk0) {
                if (model->unk57 != 0) {
                    n = model->unk0.unk0.unk4B;
                    if (n >= 0) {
                        slots->unk0 |= 1 << n;
                        slot = &slots->unk4[n];
                        func_800457B8(model->unk54 | 0x40000000, slot->unk6);
                    }
                }
                gone = D_8009F938[i].unk0;
                if (model == gone) {
                    next = model->unk58;
                    D_8009F938[i].unk0 = next;
                    model = next;
                    func_800195D0(D_8009F934, gone);
                    continue;
                }
                prev = gone;
                while (prev->unk58 != model) {
                    prev = prev->unk58;
                }
                gone = model;
                prev->unk58 = gone->unk58;
                func_800195D0(D_8009F934, gone);
                model = prev;
                if (one) {
                    return;
                }
            }
            model = model->unk58;
        }
    }
}

/* A model in its cell: 0 when there is no room. */
s32 func_80083A10(UnkStruct_80083A10 *record, UnkStruct_8003CDAC *mesh, s32 time, UnkStruct_8009AA38 *m) {
    UnkStruct_8009AA38 in;
    UnkStruct_8009AA38 out;
    UnkStruct_8008363C *model;
    UnkStruct_8008363C *p;
    UnkStruct_800175F8 *frame;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 floor;
    s32 cell;
    s32 x;
    s32 sum;
    s32 scaled;
    s32 rate;
    s32 r;
    s32 i;
    s32 j;
    s32 n;
    s32 x0;
    s32 x1;
    s32 z0;
    s32 z1;

    model = func_800195A4(D_8009F934);
    if (model == NULL) {
        func_80083834(D_8009FAA4 - 1500, 1);
        model = func_800195A4(D_8009F934);
        if (model == NULL) {
            return 0;
        }
    }
    func_80013BD8(&model->unk0.unk0, mesh, 0);
    model->unk0.unk0.unk4B = -1;
    model->unk56 = record->unk22;
    model->unk54 = record->unk0.unk0;
    model->unk4C = record->unk1D;
    if (model->unk4C & 1) {
        model->unk0.unk0.unk4A |= 8;
    }
    if (model->unk4C & 2) {
        model->unk0.unk0.unk4A |= 4;
    }
    if (record->unk1E != 0) {
        rate = record->unk1E;
        if (rate == 1) {
            model->unk4D = 0xFF;
        } else {
            model->unk4D = 300 / rate;
        }
    } else {
        model->unk4D = 0;
    }
    if (time >= 0) {
        time += D_8009FAA4;
        model->unk50.unk0 = time;
    } else {
        model->unk4C |= 0x80;
        model->unk50.unk1.unk0 = record->unk14;
        model->unk50.unk1.unk2 = record->unk23 * 0x1000 / 360;
    }
    if (m != NULL) {
        model->unk0.unk0.unk4.unk0.unk0[0].unk0 = m->unk0.unk0[0].unk0;
        model->unk0.unk0.unk4.unk0.unk0[0].unk4 = m->unk0.unk0[0].unk4;
        model->unk0.unk0.unk4.unk0.unk0[0].unk8 = m->unk0.unk0[0].unk8;
        model->unk0.unk0.unk4.unk0.unk0[1].unk0 = m->unk0.unk0[1].unk0;
        model->unk0.unk0.unk4.unk0.unk0[1].unk4 = m->unk0.unk0[1].unk4;
        model->unk0.unk0.unk4.unk0.unk0[1].unk8 = m->unk0.unk0[1].unk8;
        model->unk0.unk0.unk4.unk0.unk0[2].unk0 = m->unk0.unk0[2].unk0;
        model->unk0.unk0.unk4.unk0.unk0[2].unk4 = m->unk0.unk0[2].unk4;
        model->unk0.unk0.unk4.unk0.unk0[2].unk8 = m->unk0.unk0[2].unk8;
        model->unk0.unk0.unk4.unk24.unk0 = m->unk24.unk0;
        model->unk0.unk0.unk4.unk24.unk4 = m->unk24.unk4;
        model->unk0.unk0.unk4.unk24.unk8 = m->unk24.unk8;
        if (model->unk4C & 0x40) {
            model->unk57 = record->unk16.unk1;
        } else {
            model->unk57 = 0;
        }
    } else {
        model->unk0.unk0.unk4.unk24 = record->unk8;
        if (record->unk1C != -99) {
            if (record->unk1C != 0) {
                if (record->unk1C == 1) {
                    floor = -2;
                } else {
                    floor = record->unk1C - 2;
                }
            } else {
                floor = -1;
            }
            model->unk0.unk0.unk4.unk24.unk4 = func_80067684(&model->unk0.unk0.unk4.unk24, floor) + (record->unk1A << 4);
        }
        rx = record->unk14 < 0 ? func_80019668() & 0xFFF : record->unk14;
        ry = record->unk18 < 0 ? func_80019668() & 0xFFF : record->unk18;
        if (model->unk4C & 0x40) {
            rz = 0;
            model->unk57 = record->unk16.unk1;
        } else {
            rz = record->unk16.unk0;
            if (rz < 0) {
                rz = func_80019668() & 0xFFF;
            }
            model->unk57 = 0;
        }
        func_800188D0(rx, ry, rz, &model->unk0.unk0.unk4.unk0);
        if (record->unk1F[0] != 0x40 || record->unk1F[1] != 0x40 || record->unk1F[2] != 0x40) {
            for (i = 0; i < 3; i++) {
                n = record->unk1F[i];
                if (n < 0) {
                    r = (u32) func_80019668() % (u32) -(n * 2);
                    r += 0x40;
                    n += r;
                }
                for (j = 0; j < 3; j++) {
                    scaled = model->unk0.unk1.unk4[i][j];
                    scaled *= n;
                    model->unk0.unk1.unk4[i][j] = scaled >> 6;
                }
            }
        }
    }
    if (model->unk56 != 0) {
        model->unk0.unk0.unk4.unk0.unk0[1].unk4 = 0x10000;
        model->unk0.unk0.unk4.unk0.unk0[2].unk4 = 0;
        model->unk0.unk0.unk4.unk0.unk0[1].unk8 = 0;
        model->unk0.unk0.unk4.unk0.unk0[1].unk0 = 0;
        model->unk0.unk0.unk4.unk0.unk0[0].unk4 = 0;
    }
    frame = model->unk0.unk0.unk0->unk34->unk8;
    in.unk24.unk0 = frame->unk0.vx << 4;
    in.unk24.unk4 = frame->unk0.vy << 4;
    in.unk24.unk8 = frame->unk0.vz << 4;
    in.unk0.unk0[0].unk0 = frame->unk0.pad << 4;
    in.unk0.unk0[0].unk4 = 0;
    in.unk0.unk0[0].unk8 = 0;
    in.unk0.unk0[1].unk0 = 0;
    in.unk0.unk0[1].unk4 = (s16) frame->unk8 << 4;
    in.unk0.unk0[1].unk8 = 0;
    in.unk0.unk0[2].unk0 = 0;
    in.unk0.unk0[2].unk4 = 0;
    in.unk0.unk0[2].unk8 = frame->unkA << 4;
    func_80010820(&model->unk0.unk0.unk4.unk0);
    func_8001006C(in.unk0.unk0, out.unk0.unk0, 4);
    x = model->unk0.unk0.unk4.unk24.unk0;
    out.unk24.unk4 += model->unk0.unk0.unk4.unk24.unk4;
    out.unk24.unk8 += model->unk0.unk0.unk4.unk24.unk8;
    model->unk0.unk0.unk34 = out.unk24;
    sum = out.unk24.unk0;
    sum += x;
    out.unk24.unk0 = sum;
    x1 = in.unk0.unk0[0].unk0;
    x0 = x1;
    if (x1 > 0) {
        x0 = -x1;
    } else {
        x1 = -x1;
    }
    if (in.unk0.unk0[1].unk0 > 0) {
        x0 -= in.unk0.unk0[1].unk0;
        x1 += in.unk0.unk0[1].unk0;
    } else {
        x0 += in.unk0.unk0[1].unk0;
        x1 -= in.unk0.unk0[1].unk0;
    }
    if (in.unk0.unk0[2].unk0 > 0) {
        x0 -= in.unk0.unk0[2].unk0;
        x1 += in.unk0.unk0[2].unk0;
    } else {
        x0 += in.unk0.unk0[2].unk0;
        x1 -= in.unk0.unk0[2].unk0;
    }
    z1 = in.unk0.unk0[0].unk8;
    z0 = z1;
    if (z1 > 0) {
        z0 = -z1;
    } else {
        z1 = -z1;
    }
    if (in.unk0.unk0[1].unk8 > 0) {
        z0 -= in.unk0.unk0[1].unk8;
        z1 += in.unk0.unk0[1].unk8;
    } else {
        z0 += in.unk0.unk0[1].unk8;
        z1 -= in.unk0.unk0[1].unk8;
    }
    if (in.unk0.unk0[2].unk8 > 0) {
        z0 -= in.unk0.unk0[2].unk8;
        z1 += in.unk0.unk0[2].unk8;
    } else {
        z0 += in.unk0.unk0[2].unk8;
        z1 -= in.unk0.unk0[2].unk8;
    }
    model->unk4E = func_80083764(out.unk24.unk8, out.unk24.unk0, out.unk24.unk8 + z0, out.unk24.unk8 + z1,
                                 out.unk24.unk0 + x0, out.unk24.unk0 + x1);
    cell = (out.unk24.unk8 >> 17) + D_8009F93C * (out.unk24.unk0 >> 17);
    if (time >= 0 || D_8009F938[cell].unk0 == NULL) {
        model->unk58 = D_8009F938[cell].unk0;
        D_8009F938[cell].unk0 = model;
    } else {
        for (p = D_8009F938[cell].unk0; p->unk58 != NULL; p = p->unk58) {
        }
        p->unk58 = model;
        model->unk58 = NULL;
    }
    D_8009F938[cell].unk4 = D_8009FAA4;
    if (model->unk57 != 0) {
        func_80010750(&model->unk0.unk0.unk4);
        func_80010234(&model->unk0.unk0.unk0->unk34->unk8[model->unk0.unk0.unk48].unk0, &model->unk0.unk0.unk34, 1);
    }
    return 1;
}

void func_80084110(UnkStruct_80019C38 *entry) {
    UnkStruct_80019CA0 *chunk;
    UnkStruct_80060F34 *list;
    UnkStruct_80019C38 *found;

    chunk = func_80019CA0(entry->unk0, entry->unk20, 0x6152534C, entry->unk1C);
    chunk->unk8 = (u32) (chunk->unk4 - sizeof(UnkStruct_80019CA0)) / sizeof(UnkStruct_80060FAC);
    list = (UnkStruct_80060F34 *) &chunk->unk8;
    found = func_80019BF0(list->unk4[0].unk0, list->unk4[0].unk4.unk0);
    list->unk4[0].unk4.unk1 = found;
    func_80083A10((UnkStruct_80083A10 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4),
                  (UnkStruct_8003CDAC *) found->unk0, -1, NULL);
    func_800181D4(entry);
}

/* Messages 0x19 to 0x1B to the model `id`. */
void func_800841C4(s32 key, s32 msg, s32 arg) {
    UnkStruct_8008363C *model;
    UnkStruct_8008363C *prev;
    s32 time;
    s32 i;

    for (i = D_8009F93C * D_8009F940 - 1; i >= 0; i--) {
        prev = NULL;
        for (model = D_8009F938[i].unk0; model != NULL; prev = model, model = model->unk58) {
            if (model->unk54 != key) {
                continue;
            }
            switch (msg) {
                case 0x19:
                    if (arg == 0) {
                        if (prev == NULL) {
                            D_8009F938[i].unk0 = model->unk58;
                        } else {
                            prev->unk58 = model->unk58;
                        }
                        func_800195D0(D_8009F934, model);
                    } else {
                        time = -1;
                        /* fake: the do-while, which only gives `time` the original's register */
                        do {
                            if (arg >= 0) {
                                time = D_8009FAA4 + arg * 300;
                            }
                            model->unk50.unk0 = time;
                        } while (0);
                        model->unk4C &= ~0x80;
                    }
                    break;
                case 0x1A:
                    if (arg == 0) {
                        model->unk4C |= 8;
                    } else {
                        model->unk4C &= ~8;
                        model->unk4D = 300 / arg;
                    }
                    break;
                case 0x1B:
                    if (arg == 0) {
                        model->unk4C |= 0x10;
                    } else {
                        model->unk4C &= ~0x10;
                    }
                    break;
            }
            return;
        }
    }
}

/* Draws the models of 5 by 5 cells from (z, x) on, those in the sixteenths
   of masks. */
void func_80084398(s32 z, s32 x, UnkStruct_80064460 *masks) {
    UnkStruct_80064460 *cells;
    s32 sin;
    s32 cos;
    u32 flags;
    s32 s;
    s32 c;
    UnkStruct_8008363C *model;
    s32 mask;
    s32 cell;
    s32 frame;
    s32 frames;
    s32 n;
    s32 angle;
    s32 half;
    s32 i;
    s32 j;

    if (D_8009F938 == NULL) {
        return;
    }
    cells = masks;
    flags = 0;
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 5; i++) {
            mask = cells->unk0;
            cells++;
            if (mask == 0) {
                continue;
            }
            cell = z + i + D_8009F93C * (x + j);
            for (model = D_8009F938[cell].unk0; model != NULL; model = model->unk58) {
                if (model->unk4C & 0x10) {
                    continue;
                }
                D_8009F938[cell].unk4 = D_8009FAA4;
                if (!(mask & model->unk4E)) {
                    continue;
                }
                if (!(model->unk4C & 8) && model->unk4D != 0) {
                    if (model->unk4C & 0x20) {
                        frame = model->unk0.unk0.unk48;
                        model->unk4D -= D_8009FAA4 & 7;
                        if (model->unk4D == 0 || model->unk4D > 0xF0) {
                            if (frame == 1) {
                                frame = 0;
                                model->unk4D = (func_800196C4() & 0x7F) + 1;
                            } else {
                                frame = 1;
                                model->unk4D = (func_800196C4() & 0xF) + 1;
                            }
                        }
                    } else if (model->unk4C & 4) {
                        frames = model->unk0.unk0.unk0->unkC.unk1.unk0;
                        frame = D_8009FAA4 % ((model->unk4D << 1) * (frames - 1)) / model->unk4D;
                        if (frame >= frames) {
                            n = frames - 2;
                            frame = n - (frame - frames);
                        }
                    } else {
                        frame = (u32) D_8009FAA4 % (u32) (model->unk4D * model->unk0.unk0.unk0->unkC.unk1.unk0) / model->unk4D;
                    }
                    if (frame != model->unk0.unk0.unk48) {
                        func_800175F8(&model->unk0.unk0, frame);
                    }
                }
                if (model->unk56 != 0) {
                    if (model->unk56 >= 0) {
                        angle = ((D_8009FAA4 & 0xFFF) * model->unk56) & 0xFFF;
                    } else {
                        angle = ~((D_8009FAA4 & 0xFFF) * -model->unk56) & 0xFFF;
                    }
                    if ((model->unk4C & 0x80) && model->unk50.unk1.unk2 != 0) {
                        half = model->unk50.unk1.unk2;
                        angle = half * (angle << 1) / 4096;
                        if (angle > half) {
                            angle -= half;
                            if (angle > half >> 1) {
                                angle = half - angle;
                            }
                            angle = angle * 2;
                        } else {
                            if (angle > half >> 1) {
                                angle = half - angle;
                            }
                            angle = -(angle * 2);
                        }
                        angle += model->unk50.unk1.unk0;
                    }
                    if (angle != 0) {
                        func_8001846C(angle, &sin, &cos);
                        model->unk0.unk0.unk4.unk0.unk0[2].unk0 = sin;
                        s = -sin;
                        c = cos;
                    } else {
                        c = 0x10000;
                        model->unk0.unk0.unk4.unk0.unk0[2].unk0 = 0;
                        s = 0;
                    }
                    model->unk0.unk0.unk4.unk0.unk0[2].unk8 = c;
                    model->unk0.unk0.unk4.unk0.unk0[0].unk0 = c;
                    model->unk0.unk0.unk4.unk0.unk0[0].unk8 = s;
                    if (model->unk57 != 0) {
                        func_80010750(&model->unk0.unk0.unk4);
                        func_80010234(&model->unk0.unk0.unk0->unk34->unk8[model->unk0.unk0.unk48].unk0, &model->unk0.unk0.unk34, 1);
                    }
                }
                func_80017508(&model->unk0.unk0, &flags, 1);
                if (model->unk57 != 0) {
                    func_8008363C(model);
                }
            }
        }
    }
}
