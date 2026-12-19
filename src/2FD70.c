#include "common.h"
#include "game/object.h"
#include "2FD70.h"
#include "2B10C.h"
#include "4214.h"

/* 2B10C's .sdata, still in the asm (14FA8's piece): commons, reached
   through $gp as the original does. */
UnkStruct_8003FD74 *D_8009F30C;
u8 D_8009F31C;

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003F570);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003F6E4);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003F79C);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003F854);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003FA34);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003FAD4);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003FB90);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003FD10);

void func_8003FD6C(void) {
}

UnkStruct_8003FD74 *func_8003FD74(u8 index, s32 table, UnkStruct_8003BA50 *arg2, UnkStruct_8003D680 *arg3) {
    UnkStruct_8003FD74 *p;

    p = func_80017EBC(sizeof(UnkStruct_8003FD74), 1);
    if (p == NULL) {
        return NULL;
    }
    p->unk0 = NULL;
    p->unk1C = 0;
    p->unk4 = index;
    p->unk8 = table;
    p->unk10 = arg2;
    if (arg2 != NULL) {
        p->unk14 = arg2->unk8;
    }
    p->unk18 = arg3;
    p->unk0 = D_8009F30C;
    D_8009F30C = p;
    return p;
}

void func_8003FE0C(UnkStruct_8003FD74 *p) {
    UnkStruct_8003C980 *g;

    g = func_8003D680(p->unk10, p->unk4, p->unk8, p->unk18, NULL, 1);
    if (g != NULL) {
        g->unk44 = p;
        if (func_8003E984(g, NULL, p->unk4, p->unk18, p->unk8) != NULL) {
            p->unk1C |= 1;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003FE90);

INCLUDE_ASM("asm/nonmatchings/2FD70", func_8003FF7C);

UnkStruct_8003C14C *func_800402DC(UnkStruct_8003BA50 *arg0, u8 index, UnkStruct_8003D680 *arg2, s32 table, UnkStruct_8003F428 *arg4) {
    if (D_800A7040[table][index] == NULL) {
        return NULL;
    }
    if ((func_8003B3D8(index, table)->unk0.unk1 & 5) == 4) {
        if (arg0 == NULL) {
            return NULL;
        }
        if (arg0->unk8 != 0) {
            func_8003FD74(index, table, arg0, NULL);
        }
        return NULL;
    }
    return func_8003E984(func_8003D680(arg0, index, table, arg2, arg4, D_8009F31C), NULL, index, arg2, table);
}
