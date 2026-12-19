#include "common.h"
#include "psyq/libgte.h"
#include "game/fixed.h"
#include "39C00.h"
#include "4214.h"
#include "550BC.h"
#include "5A31C.h"
#include "73BA8.h"
#include "A874.h"
#include "A16C.h"

/* Commons (every object reads them with lui/lw): their owners aren't known. */
extern s32 D_8009FAA4;
extern s32 D_8009FA0C; /* 1: the screen is 640 wide (A16C's func_80019D90) */ /* a time: what UnkStruct_800498F0's unk4 is compared with */

/* func_80049420's: the tFUN chunk's entries and how many. */
static UnkStruct_80049420 *D_8009F770;
static s32 D_8009F774;
/* func_80049734's table */
static UnkStruct_80049734 *D_8009F778;
static UnkStruct_8009F77C *D_8009F77C;
/* the grid: D_8009F78C by D_8009F790 cells, each a list */
static UnkStruct_800498F0 **D_8009F780;
static UnkStruct_800194DC *D_8009F784;
static s32 D_8009F788;
static s32 D_8009F78C;
static s32 D_8009F790;
static s32 D_8009F794;

void func_80049400(void) {
    D_8009F770 = NULL;
    D_8009F774 = 0;
}

void func_80049410(void) {
    D_8009F770 = NULL;
    D_8009F774 = 0;
}

void func_80049420(UnkStruct_80019C38 *entry) {
    UnkStruct_80019CA0 *chunk;
    u8 *text;
    UnkStruct_80049420 *fun;
    s32 i;

    func_80019A74(entry);
    chunk = func_80019CA0(entry->unk0, entry->unk20, 0x7446554E, entry->unk1C);
    text = func_80019C38(entry->unk0, entry->unk20, 0x74455854, entry->unk1C);
    D_8009F770 = (UnkStruct_80049420 *) (chunk + 1);
    D_8009F774 = (chunk->unk4 - sizeof(UnkStruct_80019CA0)) / sizeof(UnkStruct_80049420);
    i = D_8009F774;
    for (fun = D_8009F770; i > 0; i--, fun++) {
        fun->unk4 *= 5;
        if (fun->unk4 < 0) {
            fun->unk4 = -fun->unk4;
            fun->unk8 = fun->unk4;
        } else {
            fun->unk8 = func_80019668() % (u32) fun->unk4;
        }
        /* offsets into the tEXT chunk, made pointers */
        fun->unkC = text + (s32) fun->unkC;
        fun->unk10 = text + (s32) fun->unk10;
    }
}

void func_8004953C(s32 index, s32 arg1, s32 arg2) {
    UnkStruct_80049420 *fun;

    fun = D_8009F770;
    if (arg1 == 0x7E) {
        fun[index].unk0 = arg2;
    }
}

void func_80049564(s32 arg0) {
    UnkStruct_80049420 *fun;
    s32 i;

    fun = D_8009F770;
    for (i = 0; i < D_8009F774; fun++, i++) {
        if (fun->unk0 == 0) {
            continue;
        }
        fun->unk8 -= arg0;
        if (fun->unk8 >= 0) {
            continue;
        }
        fun->unk8 += fun->unk4;
        if (func_80069D68(fun->unkC, 0, -1, 0) != 0) {
            func_80069D68(fun->unk10, 0, -1, 0);
            if (fun->unk0 > 0) {
                fun->unk0--;
            }
        }
    }
}

void func_8004963C(void) {
    if (D_8009F77C != NULL) {
        func_800181D4(D_8009F77C);
    }
    D_8009F77C = NULL;
    func_80019584(D_8009F784);
    D_8009F784 = NULL;
    if (D_8009F780 != NULL) {
        func_800181D4(D_8009F780);
    }
    D_8009F780 = NULL;
}

void func_80049690(void) {
    D_8009F794 = 0;
    D_8009F788 = 0;
    D_8009F778 = NULL;
    D_8009F780 = NULL;
    D_8009F784 = func_800194DC(0x180, sizeof(UnkStruct_800498F0), 2);
    D_8009F77C = NULL;
}

void func_800496D0(s32 width, s32 height) {
    UnkStruct_800498F0 **cells;
    s32 count;
    s32 i;

    count = width * height;
    D_8009F790 = height;
    D_8009F78C = width;
    D_8009F780 = cells = func_80017EBC(count * sizeof(UnkStruct_800498F0 *), 2);
    for (i = count - 1; i >= 0; i--) {
        cells[i] = NULL;
    }
}

void func_80049734(UnkStruct_80019C38 *entry) {
    if (func_80019AA8(entry) == 0) {
        entry->unk8 = NULL;
        func_80019A74(entry);
        /* the table starts at the chunk's third word */
        D_8009F778 = (UnkStruct_80049734 *) &entry->unk0->unk8;
        D_8009F788 = entry->unk0->unk8;
    } else {
        func_80019D00(entry);
    }
}

void func_8004979C(UnkStruct_8009F77C *arg0) {
    D_8009F77C = arg0;
}

void func_800497A8(void) {
    s32 i;
    UnkStruct_800498F0 *obj;
    UnkStruct_800498F0 *head;
    UnkStruct_800498F0 *prev;

    if (D_8009F780 == NULL) {
        return;
    }
    for (i = D_8009F78C * D_8009F790 - 1; i >= 0; i--) {
        obj = D_8009F780[i];
        while (obj != NULL && obj->unk4 >= 0 && !(obj->unk8 & 0x40)) {
            if (obj->unk4 <= D_8009FAA4) {
                head = D_8009F780[i];
                if (obj == head) {
                    D_8009F780[i] = obj->unk40;
                    obj = D_8009F780[i];
                    func_800195D0(D_8009F784, head);
                    continue;
                } else {
                    prev = head;
                    while (prev->unk40 != obj) {
                        prev = prev->unk40;
                    }
                    prev->unk40 = obj->unk40;
                    func_800195D0(D_8009F784, obj);
                    obj = prev;
                }
            }
            obj = obj->unk40;
        }
    }
}

void func_800498F0(UnkStruct_800498F0 *obj) {
    UnkStruct_800498F0 *node;

    if (obj->unk2 >= 0) {
        node = D_8009F780[obj->unk2];
        if (node == obj) {
            D_8009F780[obj->unk2] = obj->unk40;
        } else {
            while (node != NULL) {
                if (node->unk40 == obj) {
                    node->unk40 = obj->unk40;
                    break;
                }
                node = node->unk40;
            }
        }
    }
    func_800195D0(D_8009F784, obj);
}

/* Puts obj in the grid's cell of (x, z) (each cell 0x20000 square), and
   sets its corners: a rectangle w by h turned by (rx, ry, rz). */
void func_80049980(UnkStruct_800498F0 *obj, s32 x, s32 z, s32 y, s32 w, s32 h, s32 rx, s32 ry, s32 rz) {
    UnkStruct_8009AA38 m;
    SVECTOR v[5];
    s32 cell;
    UnkStruct_800498F0 *node;
    s32 d;

    cell = (z >> 17) + D_8009F78C * (x >> 17);
    if (cell != obj->unk2) {
        if (obj->unk2 >= 0) {
            node = D_8009F780[obj->unk2];
            if (node == obj) {
                D_8009F780[obj->unk2] = obj->unk40;
            } else {
                while (node != NULL) {
                    if (node->unk40 == obj) {
                        node->unk40 = obj->unk40;
                        break;
                    }
                    node = node->unk40;
                }
            }
        }
        obj->unk2 = cell;
        if (obj->unk4 >= 0 || D_8009F780[cell] == NULL) {
            obj->unk40 = D_8009F780[cell];
            D_8009F780[cell] = obj;
        } else {
            node = D_8009F780[cell];
            while (node->unk40 != NULL) {
                node = node->unk40;
            }
            node->unk40 = obj;
            obj->unk40 = NULL;
        }
    }
    /* the larger of w and h */
    d = h - w;
    obj->unk14 = h - ((d >> 31) & d);
    if (obj->unk8 & 4) {
        obj->unk18[0].vx = (x & 0x1FFFF) >> 4;
        obj->unk18[0].vz = (z & 0x1FFFF) >> 4;
        obj->unk18[0].vy = y >> 4;
        obj->unk18[1].vx = w >> 4;
        obj->unk18[1].vy = h >> 4;
        if (rx != 0) {
            obj->unk18[1].vz = rx;
            obj->unk8 |= 8;
        } else {
            obj->unk8 &= ~8;
        }
    } else {
        m.unk24.unk4 = y;
        m.unk24.unk0 = x & 0x1FFFF;
        m.unk24.unk8 = z & 0x1FFFF;
        func_800188D0(rx, ry, rz, &m.unk0);
        v[2].vz = v[1].vz = (w / 2) >> 4;
        v[3].vz = v[4].vz = -v[1].vz;
        v[3].vx = v[2].vx = (h / 2) >> 4;
        v[1].vx = v[4].vx = -v[2].vx;
        v[1].vy = v[2].vy = v[3].vy = v[4].vy = 0;
        v[0].vx = v[0].vy = v[0].vz = 0;
        func_8001AF84(&m, v, obj->unk18, 5);
    }
    obj->unk12 = func_80083764(z, x, z - w / 2, z + w / 2, x - h / 2, x + h / 2);
}

#ifdef NON_MATCHING
/* 4 differing words (us 4, eu 4, de 4): the record's unk15 goes to s1 directly, not through v1 */
UnkStruct_800498F0 *func_80049C38(UnkStruct_80049C38 *record, s32 arg1) {
    UnkStruct_800498F0 *obj;
    s32 index;
    s32 i;
    s32 height;
    s32 n;
    s32 a;
    s32 b;
    s32 c;

    if (record->unk18 < 0x40 && record->unk1A < 0x40) {
        return NULL;
    }
    if (D_8009F780 == NULL) {
        return NULL;
    }
    index = record->unk15;
    if (record->unk15 >= 0) {
        for (i = 0; i < D_8009F778->unk0; i++) {
            if (D_8009F778->unk4[i].unk7 == record->unk15) {
                break;
            }
        }
        index = i;
    }
    obj = func_800195A4(D_8009F784);
    if (obj == NULL) {
        func_800497A8();
        obj = func_800195A4(D_8009F784);
        if (obj == NULL) {
            return NULL;
        }
    }
    obj->unk0 = index;
    if (index < 0) {
        obj->unkC = D_8009FAA4;
        obj->unk10 = record->unk28;
    }
    obj->unk9 = record->unk23;
    obj->unkA = record->unk24;
    obj->unkB = record->unk25;
    obj->unk8 = record->unk14;
    if (arg1 >= 0) {
        arg1 += D_8009FAA4;
    }
    obj->unk4 = arg1;
    height = 0;
    if (record->unk22 != -3) {
        if (record->unk22 != 0) {
            if (record->unk22 == 1) {
                n = -2;
            } else {
                n = record->unk22 - 2;
            }
        } else {
            n = -1;
        }
        height = func_80067684(&record->unk8, n);
    }
    obj->unk2 = -1;
    a = record->unk1C;
    if (a < 0) {
        a = func_80019668() & 0xFFF;
    }
    b = record->unk1E;
    if (b < 0) {
        b = func_80019668() & 0xFFF;
    }
    c = record->unk20;
    if (c < 0) {
        c = func_80019668() & 0xFFF;
    }
    func_80049980(obj, record->unk8.unk0, record->unk8.unk8, height + (record->unk16 << 4), record->unk18 << 4,
                  record->unk1A << 4, a, b, c);
    return obj;
}
#else
INCLUDE_ASM("asm/nonmatchings/39C00", func_80049C38);
#endif

s32 func_80049E88(UnkStruct_80049C38 *record, s32 arg1) {
    return func_80049C38(record, arg1) != NULL;
}

void func_80049EA8(UnkStruct_80019C38 *entry) {
    /* the chunk's data starts 4 bytes into the record */
    func_80049E88((UnkStruct_80049C38 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4), -1);
    func_800181D4(entry);
}

/* Two halfwords to a word (x low, y high): which side of the line from
   arg0 to arg1 arg2 is on. */
s32 func_80049EF8(s32 arg0, s32 arg1, s32 arg2) {
    return ((s16) arg1 - (s16) arg0) * ((arg2 >> 16) - (arg0 >> 16)) -
               ((s16) arg2 - (s16) arg0) * ((arg1 >> 16) - (arg0 >> 16)) >=
           0;
}

#ifdef NON_MATCHING
/* 57 differing words (us 57, eu 57, de 57): the original loads D_8009FA0C and both products' operands before the first MUL_FIXED16 */
/* v[0] from the GTE's screen space to the screen (v[0].vz the depth: 1
   if it is too near), v[1] (a size) scaled by the same depth. */
s32 func_80049F4C(SVECTOR *v) {
    s32 scale;
    s32 x;
    s32 y;
    s32 offset;
    s32 ret;

    ret = 1;
    if (v[0].vz > 0x40) {
        offset = 0x500000;
        scale = 0x10000000U / v[0].vz;
        ret = 0;
        x = v[0].vx << 13;
        y = v[0].vy << 13;
        x = MUL_FIXED16(x, scale);
        y = MUL_FIXED16(y, scale);
        if (D_8009FA0C == 1) {
            offset = 0xA00000;
        }
        v[0].vx = (x + offset) >> 15;
        v[0].vy = (0x780000 - y) >> 15;
        x = v[1].vx << 13;
        y = v[1].vy << 13;
        x = MUL_FIXED16(x, scale);
        y = MUL_FIXED16(y, scale);
        v[1].vx = x >> 15;
        v[1].vy = y >> 15;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/39C00", func_80049F4C);
#endif

INCLUDE_ASM("asm/nonmatchings/39C00", func_8004A048);

/* The objects of the 5 by 5 cells from (x, z) whose unk12 has a bit of
   their cell's mask: func_8004A048 for each.  Every 1200 of D_8009FAA4 the
   grid is cleared of the objects whose time is up first. */
void func_8004A924(s32 x, s32 z, UnkStruct_8004A924 *masks) {
    s32 i;
    s32 j;
    s32 mask;
    UnkStruct_800498F0 *obj;
    UnkStruct_8004A924 *p;

    if (D_8009F780 == NULL) {
        return;
    }
    if (D_8009F794 + 1200 < D_8009FAA4) {
        func_800497A8();
        D_8009F794 = D_8009FAA4;
    }
    p = masks;
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 5; i++) {
            mask = p->unk0;
            p++;
            if (mask == 0) {
                continue;
            }
            for (obj = D_8009F780[x + i + D_8009F78C * (z + j)]; obj != NULL; obj = obj->unk40) {
                if (obj->unk4 < 0 || D_8009FAA4 < obj->unk4) {
                    if (mask & obj->unk12) {
                        func_8004A048(obj, x + i, z + j);
                    }
                }
            }
        }
    }
}
