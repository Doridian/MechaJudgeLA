#include "common.h"
#include "119FC.h"
#include "psyq/libsnd.h"

void (*D_8009F9AC)(void); /* LIBSPU's transfer callback before func_800211FC */
s32 D_8009FA14; /* LIBSPU's transfer mode before func_800211FC */
s32 D_8009FA80; /* D_800A8EA8's first */
s32 D_8009F998; /* D_800A8EA8's end */
s32 D_8009FA34; /* 1 while a transfer is under way */
s32 D_8009FAD0; /* 1 while func_8002139C runs */
s32 D_8009F9C8; /* 1 once func_800211FC has run */
volatile s32 D_8009F628; /* 1 once func_80021898's transfer is done */

extern UnkStruct_800A07A8 D_800A07A8;
extern UnkStruct_800A8EA8 D_800A8EA8[9];
extern char D_800A085C[]; /* SpuInitMalloc's table */

void func_8002129C(void);
void func_8002139C(void);
void func_80021490(UnkStruct_800A8EA8 *transfer);
void func_800216D8(void);
s32 func_80021740(UnkStruct_80021740 *list, s32 key, s32 *value, s32 *index);
void func_800217A8(void);
void func_80021DAC(s32 index);
void func_80098E28(u8 *addr, s32 size);
void func_80098E88(u8 *addr, s32 size);

void func_800211FC(void) {
    D_8009F9AC = SpuSetTransferCallback(func_8002139C);
    D_8009FA14 = SpuGetTransferMode();
    SpuSetTransferMode(0);
    D_8009FA80 = 0;
    D_8009F998 = 0;
    D_8009FA34 = 0;
    D_8009FAD0 = 0;
    D_8009F9C8 = 1;
}

void func_80021250(void) {
    if (D_8009F9C8 != 0) {
        func_8002129C();
        SpuSetTransferMode(D_8009FA14);
        SpuSetTransferCallback(D_8009F9AC);
    }
    D_8009FA34 = 0;
    D_8009FAD0 = 0;
    D_8009F9C8 = 0;
}

/* Empties the queue, waiting (a while at most) for the transfer under way. */
void func_8002129C(void) {
    s32 timeout = 0xFFFF;

    if (D_8009F9C8 != 0) {
        D_8009F998 = D_8009FA80;
        D_800A8EA8[D_8009FA80].unkC = NULL;
        while (D_8009FA34 != 0 && timeout--) {
        }
    }
}

void func_800212F8(UnkStruct_800A8EA8 *transfer) {
    D_800A8EA8[D_8009F998].unk0 = transfer->unk0;
    D_800A8EA8[D_8009F998].unk4 = transfer->unk4;
    D_800A8EA8[D_8009F998].unk8 = transfer->unk8;
    D_800A8EA8[D_8009F998].unkC = transfer->unkC;
    D_800A8EA8[D_8009F998].unk10 = transfer->unk10;
    D_800A8EA8[D_8009F998].unk14 = transfer->unk14;
    if (D_8009F998 == D_8009FA80) {
        func_80021490(transfer);
    }
    D_8009F998++;
    if (D_8009F998 >= 9) {
        D_8009F998 = 0;
    }
}

/* LIBSPU's transfer callback (func_800211FC). */
void func_8002139C(void) {
    UnkStruct_800A8EA8 done;

    if (D_8009FAD0 == 0 && D_8009FA80 != D_8009F998) {
        done = D_800A8EA8[D_8009FA80];
        D_8009FAD0 = 1;
        if (done.unkC != NULL) {
            done.unkC(done.unk10);
        }
        D_8009FA80++;
        if (D_8009FA80 >= 9) {
            D_8009FA80 = 0;
        }
        if (D_8009F998 != D_8009FA80) {
            func_80021490(&D_800A8EA8[D_8009FA80]);
        } else {
            D_8009FA34 = 0;
        }
        D_8009FAD0 = 0;
    }
}

void func_80021490(UnkStruct_800A8EA8 *transfer) {
    D_8009FA34 = 1;
    SpuSetTransferStartAddr(transfer->unk0);
    if (transfer->unk14 == 1) {
        func_80098E88(transfer->unk8, transfer->unk4);
    } else {
        func_80098E28(transfer->unk8, transfer->unk4);
    }
}

void func_80021508(void) {
    s32 i;

    D_800A07A8.unk0 = 0;
    D_800A07A8.unk4 = NULL;
    D_800A07A8.unk8 = 0;
    D_800A07A8.unkC = NULL;
    D_800A07A8.unk10 = 0;
    D_800A07A8.unk14 = 0;
    D_800A07A8.unk18 = 0;
    for (i = 2; i >= 0; i--) {
        D_800A07A8.unk1C[i].unk0 = 0;
    }
    D_800A07A8.unk70 = 0x7F;
}

/* Takes the banks and the voices from the list (func_80021C20). */
s32 func_80021554(UnkStruct_80021740 *args) {
    s32 value;
    s32 banks;
    s32 voices;
    s32 result;
    u8 *p;
    s32 n;

    banks = 1;
    result = 0;
    if (func_80021740(args, 4, &value, NULL)) {
        banks = value;
        D_800A07A8.unk0 = banks;
    }
    voices = 0x18;
    if (func_80021740(args, 5, &value, NULL)) {
        voices = value;
        D_800A07A8.unk8 = voices;
    }
    value = 0;
    if (func_80021740(args, 8, &value, NULL)) {
        D_800A07A8.unk4 = (UnkStruct_80021CB0 **) value;
    }
    p = (u8 *) D_800A07A8.unk4;
    n = banks * 4;
    while (n--) {
        *p++ = 0;
    }
    value = 0;
    if (func_80021740(args, 9, &value, NULL)) {
        D_800A07A8.unkC = (UnkStruct_800A07B4 *) value;
    }
    p = (u8 *) D_800A07A8.unkC;
    n = voices * sizeof(UnkStruct_800A07B4);
    while (n--) {
        *p++ = 0;
    }
    for (n = 0; n < voices; n++) {
        D_800A07A8.unkC[n].unkC = n;
    }
    if (result) {
        func_800216D8();
    }
    return result;
}

void func_800216D8(void) {
    if (D_800A07A8.unk4 != NULL) {
        func_800217A8();
        D_800A07A8.unk4 = NULL;
        D_800A07A8.unk0 = 0;
    }
    if (D_800A07A8.unkC != NULL) {
        D_800A07A8.unkC = NULL;
        D_800A07A8.unk8 = 0;
    }
}

s32 func_80021740(UnkStruct_80021740 *list, s32 key, s32 *value, s32 *index) {
    s32 found;
    s32 i;

    found = 0;
    if (list != NULL) {
        for (i = 0; list->unk0 != 0; list++, i++) {
            if (list->unk0 == key) {
                found = 1;
                if (value != NULL) {
                    *value = list->unk4;
                }
                if (index != NULL) {
                    *index = i;
                }
                break;
            }
        }
    }
    return found;
}

void func_800217A8(void) {
    s32 i;

    for (i = 0; i < D_800A07A8.unk0; i++) {
        func_80021DAC(i);
    }
}

UnkStruct_800219EC *func_80021800(UnkStruct_80021CB0 *bank, s32 index) {
    s32 offset = bank->unk10[index];

    if (offset == 0) {
        return NULL;
    }
    return (UnkStruct_800219EC *) ((u8 *) bank + offset);
}

void func_80021824(void) {
    SpuCommonAttr attr;

    attr.mask = 0x3FC3;
    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.mvolmode.left = 0;
    attr.mvolmode.right = 0;
    attr.mvolx.left = 0;
    attr.mvolx.right = 0;
    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.cd.reverb = 0;
    attr.cd.mix = 0;
    attr.ext.volume.left = 0;
    attr.ext.volume.right = 0;
    attr.ext.reverb = 0;
    attr.ext.mix = 0;
    SpuSetCommonAttr(&attr);
}

void func_80021888(s32 arg0) {
    D_8009F628 = 1;
}

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021898);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021998);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800219EC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021A70);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021A8C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021AB4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021AD0);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021B50);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021B90);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021BD0);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021C20);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021C80);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021CB0);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021DAC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021E1C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021F3C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80021F98);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800220C4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800221E4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022240);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800222CC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002238C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800223B0);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022484);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022654);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800226C8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800226D8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022700);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022710);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800227BC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002283C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800228F4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022A64);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022B28);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022B74);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022B84);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022BEC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022C68);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022CA8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022D1C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022D84);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022F44);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022F7C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80022FA8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023204);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023314);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002333C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023478);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023500);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023528);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800235D4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800236FC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002385C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023930);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023A24);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023AB4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023BF8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023C94);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023CA4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023D78);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023E84);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023F08);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024064);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024170);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024188);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800241D0);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800242B4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024358);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800243C4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800243F8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002441C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002443C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024470);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800244A4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024630);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800246A8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024730);
