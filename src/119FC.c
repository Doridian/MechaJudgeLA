#include "common.h"
#include "119FC.h"
#include "psyq/libsnd.h"
#include "4214.h"
#include "EB18.h"
#include "190BC.h"

void (*D_8009F9AC)(void); /* LIBSPU's transfer callback before func_800211FC */
s32 D_8009FA14; /* LIBSPU's transfer mode before func_800211FC */
s32 D_8009FA80; /* D_800A8EA8's first */
s32 D_8009F998; /* D_800A8EA8's end */
s32 D_8009FA34; /* 1 while a transfer is under way */
s32 D_8009FAD0; /* 1 while func_8002139C runs */
s32 D_8009F9C8; /* 1 once func_800211FC has run */
volatile s32 D_8009F628; /* 1 once func_80021898's transfer is done */

u16 D_8009F268 = 0;
extern s32 D_8009F278;
extern s32 D_8009F27C; /* defined below, after func_80022BEC as in the original (it isn't $gp-relative there) */
s32 D_8009F630;
void (*D_8009F634)(s32);
s32 D_8009F638;
s32 D_8009F63C;

extern UnkStruct_800A07A8 D_800A07A8;
extern UnkStruct_800A0968 D_800A0968;
extern UnkStruct_80021CB0 *D_800A8E48[8]; /* the banks (func_8002333C) */
extern UnkStruct_800A07B4 D_800AB0E8[24]; /* the voices */
extern UnkStruct_800A0A00 D_800A0A00[8];
extern UnkStruct_800A0A80 D_800A0A80;
UnkStruct_80023528 **D_8009F640[2];
s32 D_8009F648;
s32 D_8009F64C;
s32 D_8009F650;
extern UnkStruct_800A8EA8 D_800A8EA8[9];
extern char D_800A085C[]; /* SpuInitMalloc's table */

void func_8002129C(void);
void func_8002139C(void);
void func_80021490(UnkStruct_800A8EA8 *transfer);
void func_800216D8(void);
s32 func_80021740(UnkStruct_80021740 *list, s32 key, s32 *value, s32 *index);
void func_800217A8(void);
void func_80021DAC(s32 index);
void func_80021888(s32 arg0);
s32 func_80021554(UnkStruct_80021740 *args);
UnkStruct_800219EC *func_80021800(UnkStruct_80021CB0 *bank, s32 index);
void func_80021824(void);
void func_800212F8(UnkStruct_800A8EA8 *transfer);
void func_80021508(void);
void func_80021998(s32 index);
void func_800219EC(UnkStruct_80021CB0 *bank, u32 addr);
void func_80021A70(u32 voices);
void func_80021A8C(u32 voices);
void func_80021AB4(u32 voices);
void func_80021AD0(UnkStruct_800A07B4 *voice, s32 pitch, s32 left, s32 right);
void func_80021C80(void);
void func_80021E1C(void);
void func_80021F3C(void);
void func_8002238C(s32 index);
void func_800223B0(UnkStruct_80021AD0 *inst, s32 volume, s32 pan, s32 *left, s32 *right);
void func_80022CA8(void);
void func_800226D8(void);
s32 func_80022A64(void);
s32 func_80022B84(UnkStruct_80021740 *list, s32 key, u32 *value, s32 *index);
s32 func_80022BEC(void);
s32 func_80022C68(void);
void func_80022D84(void);
void func_80022F44(void);
void func_80022F7C(void);
void func_80022FA8(void);
void func_80022D1C(u8 *data, u32 mode, s32 size);
void func_80023204(s32 serial);
void func_800246A8(void);
s32 func_80022B74(void);
void func_80022654(void);
void func_80023478(void);
void func_80023BF8(void);
void func_80021B50(void);
void func_800211FC(void);
void func_80021250(void);
s32 func_80021C20(s32 first, ...);
void func_800227BC(s32 index, s32 volume, s32 side);
s32 func_800220C4(s32 arg0, s32 index, UnkStruct_80021F98 *req, u32 addr);
void func_800221E4(s32 count, s32 *voices);
void func_80022240(s32 index);
void func_800222CC(s32 index, UnkStruct_80021F98 *req);
void func_80097A28(void);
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
#if VERSION_US
    if (D_8009F998 == D_8009FA80) {
        func_80021490(transfer);
    }
    D_8009F998++;
    if (D_8009F998 >= 9) {
        D_8009F998 = 0;
    }
#else
    /* eu, de: the end moves on before the transfer starts */
    if (D_8009F998 == D_8009FA80) {
        D_8009F998++;
        if (D_8009F998 >= 9) {
            D_8009F998 = 0;
        }
        func_80021490(transfer);
    } else {
        D_8009F998++;
        if (D_8009F998 >= 9) {
            D_8009F998 = 0;
        }
    }
#endif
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

/* Sends a bank's samples to the SPU's memory: where, or -1 if there is no
   room, or 0 if the transfer took too long (with no callback, it is waited
   for). */
s32 func_80021898(UnkStruct_80021CB0 *bank, u8 *data, void (*callback)(s32), s32 arg) {
    UnkStruct_800A8EA8 transfer;
    s32 result;
    s32 size;
    s32 addr;
    s32 timeout;

    result = 0;
    size = bank->unkC;
    timeout = 0xFFFFF;
    addr = SpuMalloc(((size + 0x3F) >> 6) << 6);
    if (addr < 0) {
        result = -1;
    } else {
        transfer.unk0 = addr;
        transfer.unk4 = size;
        transfer.unk8 = data;
        transfer.unk14 = 1;
        if (callback != NULL) {
            transfer.unkC = callback;
            transfer.unk10 = arg;
        } else {
            transfer.unkC = func_80021888;
            D_8009F628 = 0;
        }
        func_800212F8(&transfer);
        if (callback == NULL) {
            while (D_8009F628 == 0) {
                if (timeout-- <= 0) {
                    goto end;
                }
            }
        }
        result = addr;
    }
end:
    return result;
}

void func_80021998(s32 index) {
    UnkStruct_80021CB0 *bank = D_800A07A8.unk4[index];

    if (bank != NULL) {
        SpuFree(bank->unk8);
        bank->unk8 = -1;
    }
}

#ifdef NON_MATCHING
/* 25 differing words (us 25, eu 25, de 25): the original keeps the bank in two registers and steps pointers */
void func_800219EC(UnkStruct_80021CB0 *bank, u32 addr) {
    s32 i;
    s32 j;
    s32 *offset;
    UnkStruct_800219EC *group;
    UnkStruct_80021AD0 *in;
    UnkStruct_80021CB0 *b = bank;

    offset = b->unk10;
    for (i = 0; i < b->unk4; i++, offset++) {
        if (*offset != 0) {
            group = (UnkStruct_800219EC *) ((u8 *) bank + *offset);
            in = group->unk4;
            for (j = 0; j < group->unk0; j++, in++) {
                in->unk10 += addr;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/119FC", func_800219EC);
#endif

void func_80021A70(u32 voices) {
    D_800A07A8.unk14 |= voices;
}

void func_80021A8C(u32 voices) {
    D_800A07A8.unk14 &= ~voices;
    D_800A07A8.unk18 |= voices;
}

void func_80021AB4(u32 voices) {
    D_800A07A8.unk18 |= voices;
}

void func_80021AD0(UnkStruct_800A07B4 *voice, s32 pitch, s32 left, s32 right) {
    SpuVoiceAttr attr;
    UnkStruct_80021AD0 *inst = voice->unk0;

    attr.voice = 1 << voice->unkC;
    attr.mask = 0x70093;
    attr.volume.left = left;
    attr.volume.right = right;
    attr.pitch = pitch;
    attr.addr = inst->unk10;
    attr.adsr1 = inst->unkA;
    attr.adsr2 = inst->unkC;
    attr.loop_addr = inst->unk10;
    SpuNSetVoiceAttr(voice->unkC, &attr);
}

void func_80021B50(void) {
    func_80097A28();
    SpuStart();
    SpuInitMalloc(0x20, D_800A085C);
    func_80021824();
}

void func_80021B90(void) {
    SpuVoiceAttr attr;

    attr.voice = 0xFFFFFF;
    attr.mask = 0x13;
    attr.pitch = 0;
    attr.volume.left = 0;
    attr.volume.right = 0;
    SpuSetVoiceAttr(&attr);
}

void func_80021BD0(s32 arg0) {
    SpuVoiceAttr attr;

    attr.voice = ~(1 << arg0) & 0xFFFFFF;
    attr.mask = 0x13;
    attr.pitch = 0;
    attr.volume.left = 0;
    attr.volume.right = 0;
    SpuSetVoiceAttr(&attr);
}

/* Its arguments are a list of keys and values (UnkStruct_80021740). */
s32 func_80021C20(s32 first, ...) {
    s32 result;

    func_80021508();
    func_80022CA8();
    result = func_80021554((UnkStruct_80021740 *) &first);
    if (result != 0) {
        func_80021C80();
    }
    return result;
}

void func_80021C80(void) {
    func_80021F3C();
    SpuQuit();
    func_800216D8();
}

s32 func_80021CB0(UnkStruct_80021CB0 *bank, u8 *data, s32 index, void (*callback)(s32), s32 arg) {
    UnkStruct_80021CB0 **p = D_800A07A8.unk4;
    s32 i = 0;
    s32 result;
    s32 addr;

    if (index < 0) {
        while (*p++ != NULL) {
            i++;
            if (i > D_800A07A8.unk0) {
                result = -1;
                goto end;
            }
        }
    } else {
        i = index;
    }
    result = -2;
    if (D_800A07A8.unk4[i] == NULL) {
        addr = func_80021898(bank, data, callback, arg);
        if (addr <= 0) {
            result = -3;
        } else {
            bank->unk8 = addr;
            func_800219EC(bank, addr);
            result = i;
            D_800A07A8.unk4[i] = bank;
        }
    }
end:
    return result;
}

void func_80021DAC(s32 index) {
    if (index <= D_800A07A8.unk0 && index >= 0 && D_800A07A8.unk4 != NULL) {
        func_80021998(index);
        D_800A07A8.unk4[index] = NULL;
    }
}

/* Keys off, then sets and keys on, the voices asked for. */
void func_80021E1C(void) {
    UnkStruct_800A07B4 *voice;
    s32 n;

    if (D_800A07A8.unk10 == 0) {
        D_800A07A8.unk10 = 1;
        if (D_800A07A8.unk18 != 0) {
            SpuSetKey(0, D_800A07A8.unk18);
            D_800A07A8.unk18 = 0;
        }
        if (D_800A07A8.unk14 != 0) {
            voice = D_800A07A8.unkC;
            n = D_800A07A8.unk8;
            while (--n != -1) {
                if ((1 << voice->unkC) & D_800A07A8.unk14) {
                    func_80021AD0(voice, voice->unk10, voice->unk14, voice->unk18);
                }
                voice->unk8 = 2;
                voice++;
            }
            if (D_800A07A8.unk14 != 0) {
                SpuSetKey(1, D_800A07A8.unk14);
            }
        }
        D_800A07A8.unk14 = 0;
        D_800A07A8.unk10 = 0;
    }
}

void func_80021F3C(void) {
    s32 n = D_800A07A8.unk8;
    UnkStruct_800A07B4 *voice = D_800A07A8.unkC;
    u32 voices = 0;

    while (n != 0) {
        voices |= 1 << voice->unkC;
        voice++;
        n--;
    }
    func_80021AB4(voices);
    func_80021E1C();
}

s32 func_80021F98(s32 bank, s32 group, s32 inst, s32 arg3, s32 index, UnkStruct_80021F98 *req) {
    s32 left;
    s32 right;
    s32 result;
    UnkStruct_800219EC *g;
    UnkStruct_80021AD0 *in;
    UnkStruct_800A07B4 *voice;

    result = 0;
    left = 0;
    right = 0;
    if (bank <= D_800A07A8.unk0 && bank >= 0 && D_800A07A8.unk4[bank] != NULL) {
        g = func_80021800(D_800A07A8.unk4[bank], group);
        if (g != NULL) {
            in = &g->unk4[inst];
            func_800223B0(in, req->unk4, req->unk8, &left, &right);
            voice = &D_800A07A8.unkC[index];
            voice->unk0 = in;
            if (req->unk0 == -1) {
                voice->unk10 = in->unkE;
            } else {
                voice->unk10 = req->unk0;
            }
            voice->unk14 = left;
            voice->unk18 = right;
            func_80021A70(1 << index);
            result = 1;
        }
    }
    return result;
}

/* Sets voice `index` to play the sample at `addr` in the SPU's memory: -1
   if the three such instruments are taken. */
s32 func_800220C4(s32 arg0, s32 index, UnkStruct_80021F98 *req, u32 addr) {
    s32 left;
    s32 right;
    s32 i;
    s32 result;
    UnkStruct_800A07B4 *voice;

    result = -1;
    left = 0;
    right = 0;
    func_800223B0(NULL, req->unk4, req->unk8, &left, &right);
    voice = &D_800A07A8.unkC[index];
    voice->unk0 = NULL;
    for (i = 0; i < 3; i++) {
        if (D_800A07A8.unk1C[i].unk0 == 0) {
            D_800A07A8.unk1C[i].unk0 = 1;
            D_800A07A8.unk1C[i].unk18 = index;
            D_800A07A8.unk1C[i].unk4.unk1 = 0x7F;
            D_800A07A8.unk1C[i].unk4.unk2 = 0x7F;
            D_800A07A8.unk1C[i].unk4.unk10 = addr;
            D_800A07A8.unk1C[i].unk4.unkA = 0x80FF;
            D_800A07A8.unk1C[i].unk4.unkC = 0x5FCE;
            voice->unk0 = &D_800A07A8.unk1C[i].unk4;
            break;
        }
    }
    if (voice->unk0 != NULL) {
        voice->unk10 = req->unk0;
        voice->unk14 = left;
        voice->unk18 = right;
        result = index;
    }
    return result;
}

void func_800221E4(s32 count, s32 *voices) {
    s32 i;
    u32 bits = 0;

    for (i = 0; i < count; i++) {
        if (voices[i] != -1) {
            bits |= 1 << voices[i];
        }
    }
    func_80021A70(bits);
}

void func_80022240(s32 index) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800A07A8.unk1C[i].unk0 != 0 && D_800A07A8.unk1C[i].unk18 == index) {
            func_8002238C(index);
            D_800A07A8.unk1C[i].unk0 = 0;
            D_800A07A8.unk1C[i].unk18 = -1;
        }
    }
}

void func_800222CC(s32 index, UnkStruct_80021F98 *req) {
    s32 vol[2];
    SpuVoiceAttr attr;
    s32 pitch;
    s32 left;
    s32 right;
    UnkStruct_800A07B4 *voice = &D_800A07A8.unkC[index];

    func_800223B0(voice->unk0, req->unk4, req->unk8, &vol[0], &vol[1]);
    pitch = req->unk0;
    left = vol[0];
    right = vol[1];
    attr.voice = 1 << voice->unkC;
    attr.mask = 0;
    if (pitch >= 0) {
        attr.mask = 0x10;
        attr.pitch = pitch;
    }
    if (left >= 0 || right >= 0) {
        attr.volume.left = left;
        attr.volume.right = right;
        attr.mask |= 3;
    }
    SpuNSetVoiceAttr(voice->unkC, &attr);
}

void func_8002238C(s32 index) {
    func_80021A8C(1 << index);
}

/* The left and right volumes of `volume` at side `pan`. */
void func_800223B0(UnkStruct_80021AD0 *inst, s32 volume, s32 pan, s32 *left, s32 *right) {
    s32 vol[2];
    s32 d = (((pan & 0x7F) - 0x40) * volume) >> 6;

    vol[0] = volume - (d & (-d >> 31)); /* less the side's excess, if right */
    vol[1] = volume + (d & (d >> 31)); /* if left */
    if (pan & 0x80) {
        vol[0] = -vol[0];
    }
    if (inst != NULL) {
        vol[0] = (vol[0] * inst->unk1) >> 7;
        vol[1] = (vol[1] * inst->unk2) >> 7;
    }
    *left = vol[0] * D_800A07A8.unk70;
    *right = vol[1] * D_800A07A8.unk70;
}

/* Sets the stream up. Its arguments are a list of keys and values
   (UnkStruct_80021740). */
s32 func_80022484(s32 first, ...) {
    u32 channels;
    u32 size;
    u32 rate;
    u32 buffers;
    u32 callback;
    s32 result;
    u32 i;

    buffers = 5;
    rate = 44100;
    size = 0x400;
    callback = 0;
    channels = 0;
    func_8001E4C0(&D_800A0968, 0, sizeof(UnkStruct_800A0968));
    D_8009F630 = 0;
    D_8009F638 = 0;
    D_8009F63C = 0;
    func_80022B84((UnkStruct_80021740 *) &first, 6, &callback, NULL);
    func_80022B84((UnkStruct_80021740 *) &first, 3, &buffers, NULL);
    func_80022B84((UnkStruct_80021740 *) &first, 1, &rate, NULL);
    func_80022B84((UnkStruct_80021740 *) &first, 2, &size, NULL);
    func_80022B84((UnkStruct_80021740 *) &first, 10, &channels, NULL);
    D_800A0968.unk90 = 0;
    D_800A0968.unk94 = 0;
    D_800A0968.unk1C = rate;
    D_800A0968.unk6C = size;
    D_8009F634 = (void (*)(s32)) callback;
    D_800A0968.unk14 = channels;
    D_800A0968.unk70 = buffers;
    D_800A0968.unk18 = (rate << 12) / 44100;
    D_800A0968.unk8C = ((size * 3 + (size >> 1)) * 300 / rate + 10) * 3;
    result = func_80022BEC();
    func_80022CA8();
    for (i = 0; i < D_800A0968.unk14; i++) {
        D_800A0968.unk24[i].unk18 = 0;
        D_800A0968.unk24[i].unk1C = -1;
        D_800A0968.unk24[i].unk10 = 0;
    }
    D_800A0968.unk0 = 1;
    return result;
}

void func_80022654(void) {
    if (D_800A0968.unk4 != 0) {
        if (D_800A0968.unkC != 0) {
            func_800226D8();
        } else if (D_800A0968.unk88 < D_8009FA2C) {
            D_800A0968.unk88 = -1;
            func_8002A23C(&D_800A0968);
        }
    }
}

u8 func_800226C8(void) {
    return D_800A0968.unk0;
}

void func_800226D8(void) {
    func_80022A64();
    func_80022C68();
}

void func_80022700(void) {
    D_800A0968.unkC = 1;
}

s32 func_80022710(void) {
    s32 timeout = 0xFFFF;

    func_80022CA8();
    D_800A0968.unk0 = 1;
    if (++D_8009F268 == 0) {
        D_8009F268 = 1;
    }
    D_800A0968.unk10 = D_8009F268;
    func_80022D84();
    while (D_800A0968.unk80 == 0 && timeout--) {
    }
    if (timeout != 0) {
        D_800A0968.unk8 = 1;
    }
    return D_800A0968.unk8;
}

void func_800227BC(s32 index, s32 volume, s32 side) {
    s32 v;
    s32 w;

    if (volume >= 0) {
        v = 0x7F;
        if (volume < 0x80) {
            v = volume;
        }
    } else {
        v = 0;
    }
    volume = v;
    if (side >= 0) {
        v = 0x7F;
        if (side < 0x80) {
            v = side;
        }
    } else {
        v = 0;
    }
    side = v;
    if (index >= 0) {
        w = 2;
        if (index < 3) {
            w = index;
        }
    } else {
        w = 0;
    }
    index = w;
    D_800A0968.unk24[index].unk8 = volume;
    D_800A0968.unk24[index].unkC = side;
}

void func_8002283C(s32 index, s32 volume, s32 side) {
    UnkStruct_80021F98 req;
    UnkStruct_800AACC8 *voice;
    s32 v;

    if (index >= 0) {
        v = 2;
        if (index < 3) {
            v = index;
        }
    } else {
        v = 0;
    }
    index = v;
    func_800227BC(index, volume, side);
    if (D_800A0968.unk4 != 0) {
        voice = D_800A0968.unk24[index].unk4;
        if (voice != NULL) {
            func_800477D8(voice, D_800A0968.unk24[index].unkC, D_800A0968.unk24[index].unk8, -1);
            req.unk4 = voice->unk4;
            req.unk8 = voice->unk6;
            req.unk0 = -1;
            func_800222CC(voice->unkD, &req);
        }
    }
}

/* Starts the stream: 0, or -1 if it isn't ready. */
s32 func_800228F4(void) {
    UnkStruct_80021F98 req;
    s32 voices[2];
    u32 i;
    s32 result;
    UnkStruct_800AACC8 *voice;

    result = 0;
    if (D_800A0968.unk8 != 0) {
        D_800A0968.unk4 = 1;
        D_800A0968.unk7C = D_800A0968.unk6C;
        SpuSetIRQCallback(func_80022FA8);
        func_80022F44();
        req.unk0 = D_800A0968.unk18;
        for (i = 0; i < D_800A0968.unk14; i++) {
            req.unk4 = D_800A0968.unk24[i].unk8;
            req.unk8 = D_800A0968.unk24[i].unkC;
            voice = func_80046B04(D_800A0968.unk24[i].unk8, 10, 0, 0xFF);
            D_800A0968.unk24[i].unk4 = voice;
            if (voice != NULL) {
                func_800477D8(voice, req.unk8, req.unk4, -1);
                req.unk4 = voice->unk4;
                req.unk8 = voice->unk6;
                voices[i] = D_800A0968.unk24[i].unk0 = func_800220C4(100, voice->unkD, &req, D_800A0968.unk24[i].unk20);
            } else {
                voices[i] = -1;
            }
        }
        func_800221E4(D_800A0968.unk14, voices);
        D_800A0968.unk88 = D_8009FA2C + D_800A0968.unk8C;
    } else {
        result = -1;
    }
    return result;
}

s32 func_80022A64(void) {
    u32 i;

    if (D_800A0968.unk4 != 0) {
        D_800A0968.unk10 = 0;
        func_80022F7C();
        SpuSetIRQCallback(NULL);
        D_800A0968.unk0 = 0;
        D_800A0968.unk4 = 0;
        D_800A0968.unk8 = 0;
        func_8002129C();
        for (i = 0; i < D_800A0968.unk14; i++) {
            if (D_800A0968.unk24[i].unk0 != -1) {
                func_80022240(D_800A0968.unk24[i].unk0);
                func_80046A34(D_800A0968.unk24[i].unk4);
            }
        }
    }
    return 0;
}

void func_80022B28(u8 *data, u32 size, s32 index, u8 last) {
    if (last) {
        D_800A0968.unk24[index].unk18 = 1;
    }
    D_800A0968.unk24[index].unk14 = size;
    D_800A0968.unk24[index].unk10 = data;
}

s32 func_80022B74(void) {
    return D_800A0968.unk74;
}

/* func_80021740 again. */
s32 func_80022B84(UnkStruct_80021740 *list, s32 key, u32 *value, s32 *index) {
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

#ifdef NON_MATCHING
/* 9 differing words (us 9, eu 9, de 9): D_8009F27C is defined after it, so one-pass ASPSX made its load absolute; maspsx sees the whole file and makes it $gp-relative, and the registers follow */
s32 func_80022BEC(void) {
    s32 offset;
    u32 i;
    s32 result;
    s32 addr;

    result = i = offset = 0;
    for (; i < D_800A0968.unk14; i++) {
        addr = -1;
        if (D_8009F27C != 0) {
            addr = D_8009F27C + offset;
            offset += D_800A0968.unk6C * D_800A0968.unk70;
        }
        if (addr < 0) {
            return addr;
        }
        D_800A0968.unk24[i].unk20 = addr;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/119FC", func_80022BEC);
#endif

s32 func_80022C68(void) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < D_800A0968.unk14; i++) {
        D_800A0968.unk24[i].unk20 = 0;
    }
    return result;
}

void func_80022CA8(void) {
    u32 i;

    D_800A0968.unk0 = 0;
    D_800A0968.unk4 = 0;
    D_800A0968.unk88 = 0;
    D_800A0968.unk8 = 0;
    D_800A0968.unkC = 0;
    D_800A0968.unk20 = 0;
    D_800A0968.unk10 = 0;
    D_800A0968.unk84 = 0;
    D_800A0968.unk78 = 0;
    D_800A0968.unk7C = 0;
    D_800A0968.unk80 = 1;
    D_800A0968.unk74 = D_800A0968.unk70;
    for (i = 0; i < 2; i++) {
        D_800A0968.unk24[i].unk8 = 0;
        D_800A0968.unk24[i].unkC = 0x40;
        D_800A0968.unk24[i].unk0 = -1;
    }
}

#ifdef NON_MATCHING
/* 3 differing words (us 3, eu 3, de 3): the buffer's size is loaded into another register */
void func_80022D1C(u8 *data, u32 mode, s32 size) {
    switch (mode) {
    case 0:
        data[1] |= 4;
        break;
    case 1:
        {
            u8 *p = data + (D_800A0968.unk6C - 0xF);
            *p |= 1;
        }
        break;
    case 3:
        data[size - 0xF] = 1;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/119FC", func_80022D1C);
#endif

/* Sends the next channel's data to its buffer. */
void func_80022D84(void) {
    UnkStruct_800A8EA8 transfer;
    s32 mode;
    s32 i;

    i = D_800A0968.unk20;
    if (i != 0 || (D_800A0968.unk24[0].unk10 != NULL && D_800A0968.unk74 != 0)) {
        if (D_800A0968.unk8 != 0 && i == 0 && D_800A0968.unk74 == D_800A0968.unk70) {
            D_800A0968.unk78 = D_800A0968.unk7C + D_800A0968.unk6C;
            if (D_800A0968.unk78 == D_800A0968.unk74 * D_800A0968.unk6C) {
                D_800A0968.unk78 = 0;
            }
            D_800A0968.unk74--;
        }
        D_800A0968.unk80 = 0;
        if (i == 0) {
            D_800A0968.unk74--;
        }
        mode = 3;
        if (D_800A0968.unk24[i].unk18 == 0) {
            mode = 0;
            if (D_800A0968.unk78 != 0) {
                mode = 2;
                if (D_800A0968.unk78 == (D_800A0968.unk70 - 1) * D_800A0968.unk6C) {
                    mode = 1;
                }
            }
        }
        func_80022D1C(D_800A0968.unk24[i].unk10, mode, D_800A0968.unk24[i].unk14);
        transfer.unk0 = D_800A0968.unk24[i].unk20 + D_800A0968.unk78;
        transfer.unk4 = D_800A0968.unk24[i].unk14;
        transfer.unk8 = D_800A0968.unk24[i].unk10;
        transfer.unkC = func_80023204;
        transfer.unk10 = D_800A0968.unk10;
        if (mode == 3) {
            transfer.unk10 |= 0x80000000;
        }
        transfer.unk14 = 1;
        func_800212F8(&transfer);
    }
}

void func_80022F44(void) {
    SpuSetIRQAddr(D_800A0968.unk24[0].unk20 + D_800A0968.unk7C);
    SpuSetIRQ(1);
}

void func_80022F7C(void) {
    D_800A0968.unk88 = -1;
    SpuSetIRQ(0);
}

/* The SPU's interrupt (func_800228F4): a buffer has been played. */
void func_80022FA8(void) {
    func_80022F7C();
    if (D_800A0968.unk90 == 0) {
        D_800A0968.unk90 = 1;
        if (D_800A0968.unk4 != 0) {
            if (D_800A0968.unk84 != 0) {
                if (D_8009F634 != NULL) {
                    D_8009F634(6);
                }
            } else {
                if (D_800A0968.unk74 < D_800A0968.unk70) {
                    D_800A0968.unk74++;
                }
                if (D_800A0968.unk80 != 0) {
                    if (D_800A0968.unk24[0].unk10 == NULL) {
                        if (D_8009F634 != NULL) {
                            D_8009F634(3);
                        }
                        if (D_800A0968.unk24[0].unk10 == NULL && D_800A0968.unk74 == D_800A0968.unk70 - 1) {
                            if (D_8009F634 != NULL) {
                                D_8009F634(4);
                            }
                        }
                    }
                    if (D_800A0968.unk24[0].unk10 != NULL) {
                        D_800A0968.unk20 = 0;
                        func_80022D84();
                    }
                }
                if (D_800A0968.unk24[0].unk18 != 0 && D_800A0968.unk24[0].unk1C == D_800A0968.unk7C) {
                    D_800A0968.unk84 = 1;
                    D_800A0968.unk7C = D_800A0968.unk24[0].unk1C + (D_800A0968.unk24[0].unk14 - 0x10);
                    D_800A0968.unk88 = D_8009FA2C + ((D_800A0968.unk24[0].unk14 * 3 + (D_800A0968.unk24[0].unk14 >> 1)) * 300 / D_800A0968.unk1C + 10) * 3;
                } else {
                    D_800A0968.unk7C += D_800A0968.unk6C;
                    if (D_800A0968.unk7C >= D_800A0968.unk70 * D_800A0968.unk6C) {
                        D_800A0968.unk7C = 0;
                    }
                    D_800A0968.unk88 = D_8009FA2C + D_800A0968.unk8C;
                }
                if (D_800A0968.unk88 < 0x14) {
                    D_800A0968.unk88 = 0x14;
                }
                SpuSetIRQAddr(D_800A0968.unk24[0].unk20 + D_800A0968.unk7C);
                SpuSetIRQ(1);
            }
        }
        D_800A0968.unk90 = 0;
    }
}

/* A transfer of the stream is done (func_80022D84): `serial` is its unk10,
   negative for the last. */
void func_80023204(s32 serial) {
    u32 i;

    if ((serial & 0xFFFF) == D_800A0968.unk10) {
        if (++D_800A0968.unk20 >= D_800A0968.unk14) {
            D_800A0968.unk80 = 1;
            D_800A0968.unk20 = 0;
            for (i = 0; i < D_800A0968.unk14; i++) {
                D_800A0968.unk24[i].unk10 = NULL;
            }
            if (D_8009F634 != NULL) {
                D_8009F634(3);
            }
            if (serial < 0) {
                D_800A0968.unk24[0].unk1C = D_800A0968.unk78;
            }
            D_800A0968.unk78 += D_800A0968.unk6C;
            if (D_800A0968.unk78 == D_800A0968.unk70 * D_800A0968.unk6C) {
                D_800A0968.unk78 = 0;
            }
            if (D_800A0968.unk24[0].unk10 != NULL && D_800A0968.unk74 != 0) {
                func_80022D84();
            }
        } else {
            func_80022D84();
        }
    }
}

/* Only [0] is used: an array, as it is word-aligned after the u16 D_8009F268. */
u8 D_8009F26C[4] = { 0 };
void *D_8009F270 = NULL;
void *D_8009F274 = NULL;
s32 D_8009F278 = 0;
s32 D_8009F27C = 0;
s32 D_8009F280 = 0;

/* Called each vertical blank (EB18's func_8001F0FC). */
void func_80023314(void) {
    if (D_8009F26C[0] != 0) {
        func_80021E1C();
    }
}

u8 func_8002333C(void) {
    s32 result;
    u32 i;

    func_80023478();
    func_80021B50();
    result = func_80021C20(1, 0x01002001, 4, 8, 5, 0x18, 8, D_800A8E48, 9, D_800AB0E8, 0);
    func_800211FC();
    func_8001F0FC(func_80023314);
    for (i = 0; i < 8; i++) {
        D_800A0A00[i].unk0 = -1;
        D_800A0A00[i].unk1 = -1;
        D_800A0A00[i].unk4 = 0;
        D_800A0A00[i].unk8 = 0;
        D_800A0A00[i].unk2 = 0;
    }
    for (i = 0; i < 2; i++) {
        D_8009F640[i] = NULL;
    }
    if (result == 0) {
        D_8009F27C = SpuMallocWithStartAddr(0x1010, 0x11E80);
        D_8009F278 = SpuMalloc(0xC000);
        D_8009F26C[0] = 1;
    }
    D_800A0A80.unk8 = 0;
    D_800A0A80.unk0.unk0 = NULL;
    D_800A0A80.unk0.unk4 = 0;
    D_8009F648 = 0;
    func_80044F8C();
    return D_8009F26C[0];
}

void func_80023478(void) {
    if (D_8009F26C[0] != 0) {
        if (D_8009F27C != 0) {
            SpuFree(D_8009F27C);
            D_8009F27C = 0;
        }
        if (D_8009F278 != 0) {
            SpuFree(D_8009F278);
            D_8009F278 = 0;
        }
        func_8001F12C(func_80023314);
        func_80021250();
        func_80023BF8();
        func_80021C80();
        func_80044FEC();
        D_8009F26C[0] = 0;
    }
}

void func_80023500(u32 index) {
    if (index < 8) {
        D_800A0A00[index].unk2 = 2;
    }
}

/* The table of D_8009F640's with `id`, its index in *index; NULL if none. */
UnkStruct_80023528 *func_80023528(s32 id, s32 *index) {
    s32 i;
    UnkStruct_80023528 *table;
    s32 t;

    i = 0;
    table = NULL;
    for (t = 0; t < 2; t++) {
        if (D_8009F640[t] != NULL) {
            table = *D_8009F640[t];
            for (i = 0; i < table->unk2; i++) {
                if (id == table->unk4[i].unk0) {
                    break;
                }
            }
            if (i < table->unk2) {
                break;
            }
        }
    }
    if (t < 2) {
        if (index != NULL) {
            *index = i;
        }
    } else {
        table = NULL;
    }
    return table;
}

INCLUDE_ASM("asm/nonmatchings/119FC", func_800235D4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800236FC);

INCLUDE_ASM("asm/nonmatchings/119FC", func_8002385C);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023930);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023A24);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023AB4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023BF8);

void func_80023C94(void) {
    D_8009F650 = 1;
}

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023CA4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023D78);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023E84);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80023F08);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024064);

u8 func_80024170(void) {
    return D_800A0A80.unk8 == 1;
}

UnkStruct_800AACC8 *func_80024188(void) {
    UnkStruct_800AACC8 *voice;

    if (func_800474C4(&D_800A0A80.unk0) == 1) {
        voice = D_800A0A80.unk0.unk0;
    } else {
        voice = NULL;
    }
    return voice;
}

INCLUDE_ASM("asm/nonmatchings/119FC", func_800241D0);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800242B4);

#ifdef NON_MATCHING
/* 9 differing words (us 9, eu 9, de 9): the original keeps the outcome in v1 and fills the branch's delay slot otherwise */
u8 func_80024358(UnkStruct_800A7938 *bank, UnkStruct_800AACC8 *voice, s32 arg2, s32 arg3, s32 arg4) {
    UnkStruct_80021F98 req;
    UnkStruct_80024358 *e;

    req.unk4 = arg3;
    req.unk8 = arg2;
    req.unk0 = -1;
    e = voice->unk14;
    if (e->unk1 == -1 || func_80021F98(e->unk1, e->unk0, 0, bank->unk13, voice->unkD, &req) == 0) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/119FC", func_80024358);
#endif

void func_800243C4(UnkStruct_800AACC8 *voice, s32 arg1, s32 arg2, s32 arg3) {
    UnkStruct_80021F98 req;

    req.unk4 = arg2;
    req.unk8 = arg1;
    req.unk0 = -1;
    func_800222CC(voice->unkD, &req);
}

void func_800243F8(UnkStruct_800AACC8 *voice) {
    func_8002238C(voice->unkD);
}

void func_8002441C(void) {
    func_80022654();
}

s32 func_8002443C(void) {
    return D_8009F64C * (3 - func_80022B74());
}

void func_80024470(s32 arg0) {
    if (arg0 < 5) {
        if (arg0 >= 3) {
            func_800246A8();
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/119FC", func_800244A4);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024630);

INCLUDE_ASM("asm/nonmatchings/119FC", func_800246A8);

INCLUDE_ASM("asm/nonmatchings/119FC", func_80024730);
