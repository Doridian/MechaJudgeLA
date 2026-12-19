#include "common.h"
#include "39C00.h"
#include "4214.h"
#include "5A31C.h"
#include "A16C.h"

/* Commons (every object reads them with lui/lw): their owners aren't known. */
extern s32 D_8009FAA4; /* a time: what UnkStruct_800498F0's unk4 is compared with */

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

#ifdef NON_MATCHING
void func_80049420(UnkStruct_80019C38 *entry) {
    UnkStruct_80019CA0 *chunk;
    u8 *text;
    UnkStruct_80049420 *fun;
    s32 i;

    func_80019A74(entry);
    chunk = func_80019CA0(entry->unk0, entry->unk20, 0x7446554E, entry->unk1C);
    text = func_80019C38(entry->unk0, entry->unk20, 0x74455854, entry->unk1C);
    D_8009F770 = (UnkStruct_80049420 *) (chunk + 1);
    D_8009F774 = i = (chunk->unk4 - sizeof(UnkStruct_80019CA0)) / sizeof(UnkStruct_80049420);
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
#else
INCLUDE_ASM("asm/nonmatchings/39C00", func_80049420);
#endif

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

#ifdef NON_MATCHING
void func_800497A8(void) {
    s32 i;
    UnkStruct_800498F0 *obj;
    UnkStruct_800498F0 *prev;

    if (D_8009F780 == NULL) {
        return;
    }
    for (i = D_8009F78C * D_8009F790 - 1; i >= 0; i--) {
        obj = D_8009F780[i];
        while (obj != NULL && obj->unk4 >= 0 && !(obj->unk8 & 0x40)) {
            if (obj->unk4 <= D_8009FAA4) {
                prev = D_8009F780[i];
                if (obj == prev) {
                    obj = obj->unk40;
                    D_8009F780[i] = obj;
                    func_800195D0(D_8009F784, prev);
                    continue;
                }
                while (prev->unk40 != obj) {
                    prev = prev->unk40;
                }
                prev->unk40 = obj->unk40;
                func_800195D0(D_8009F784, obj);
                obj = prev;
            }
            obj = obj->unk40;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/39C00", func_800497A8);
#endif

#ifdef NON_MATCHING
void func_800498F0(UnkStruct_800498F0 *obj) {
    UnkStruct_800498F0 *node;
    UnkStruct_800498F0 **cell;

    if (obj->unk2 >= 0) {
        cell = &D_8009F780[obj->unk2];
        node = *cell;
        if (node == obj) {
            *cell = obj->unk40;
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
#else
INCLUDE_ASM("asm/nonmatchings/39C00", func_800498F0);
#endif

INCLUDE_ASM("asm/nonmatchings/39C00", func_80049980);

INCLUDE_ASM("asm/nonmatchings/39C00", func_80049C38);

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

INCLUDE_ASM("asm/nonmatchings/39C00", func_80049F4C);

INCLUDE_ASM("asm/nonmatchings/39C00", func_8004A048);

INCLUDE_ASM("asm/nonmatchings/39C00", func_8004A924);
