#include "common.h"
#include "game/object.h"
#include "psyq/libc.h"
#include "3B290.h"
#include "4214.h"

/* A common (gp-relative in 3B290, its only user): how many pieces are out. */
s32 D_8009F9DC;

/* The pool's free pieces, and the pool. */
static UnkStruct_8004AAD4 *D_8009F798;
static UnkStruct_8004AAD4 *D_8009F79C;

/* A piece from the pool: NULL when only the last is left. */
UnkStruct_8004AAD4 *func_8004AA90(void) {
    UnkStruct_8004AAD4 *piece;

    piece = D_8009F798;
    if (piece->unk48 == NULL) {
        return NULL;
    }
    D_8009F798 = piece->unk48;
    return piece;
}

void func_8004AAC0(UnkStruct_8004C324 *obj, UnkStruct_8004AAD4 *piece) {
    piece->unk48 = obj->unk84;
    obj->unk84 = piece;
}

/* piece (after prev, NULL: the first) out of obj's list, back to the pool;
   obj's list after. */
UnkStruct_8004AAD4 *func_8004AAD4(UnkStruct_8004C324 *obj, UnkStruct_8004AAD4 *prev, UnkStruct_8004AAD4 *piece) {
    if (prev != NULL) {
        prev->unk48 = piece->unk48;
    } else {
        obj->unk84 = piece->unk48;
    }
    piece->unk48 = D_8009F798;
    D_8009F798 = piece;
    if (piece->unk28 & 0x80) {
        piece->unk4C.ptr->unk3A--;
        piece->unk4C.ptr->unk39 |= 1;
    }
    return obj->unk84;
}

void func_8004AB4C(void) {
    s32 i;

    D_8009F9DC = 0;
    D_8009F79C = D_8009F798 = func_80017EBC(200 * sizeof(UnkStruct_8004AAD4), 2);
    if (D_8009F798 != NULL) {
        memset(D_8009F798, 0, 200 * sizeof(UnkStruct_8004AAD4));
        for (i = 0; i < 199; i++) {
            D_8009F798[i].unk48 = &D_8009F798[i + 1];
        }
    }
}

void func_8004ABBC(void) {
    func_800181D4(D_8009F79C);
    D_8009F79C = NULL;
}

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004ABE4);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004AFC0);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004B180);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004B244);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004B310);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004B5F8);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004BEE8);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004C0C0);

void func_8004C228(UnkStruct_8004C324 *obj, s32 arg1) {
    for (; obj != NULL; obj = (UnkStruct_8004C324 *) obj->unk0.unk0) {
        if (!(obj->unk0.unkF & 8)) {
            if (obj->unk7B & 8) {
                func_8004AFC0(obj, arg1);
            } else if (!(obj->unk7B & 0x10)) {
                func_8004BEE8(obj, arg1);
            }
        }
    }
}

void func_8004C2B8(UnkStruct_8004C324 *obj) {
    for (; obj != NULL; obj = (UnkStruct_8004C324 *) obj->unk0.unk0) {
        if (obj->unk7B & 8) {
            func_8004B180(obj);
        } else if (!(obj->unk7B & 0x10)) {
            func_8004C0C0(obj);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004C324);

INCLUDE_ASM("asm/nonmatchings/3B290", func_8004C5C8);
