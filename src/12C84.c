#include "common.h"
#include "12C84.h"
#include "psyq/libsnd.h"
#include "4214.h"
#include "EB18.h"
#include "119FC.h"
#include "13B14.h"
#include "190BC.h"

static u16 D_8009F268 = 0;

static s32 D_8009F630;
static void (*D_8009F634)(s32);
static s32 D_8009F638;
static s32 D_8009F63C;

static UnkStruct_800A0968 D_800A0968;

s32 func_80022A64(void);
s32 func_80022B84(UnkStruct_80021740 *list, s32 key, uintptr_t *value, s32 *index);
s32 func_80022BEC(void);
s32 func_80022C68(void);
void func_80022D84(void);
void func_80022F44(void);
void func_80022F7C(void);
void func_80022FA8(void);
void func_80022D1C(u8 *data, u32 mode, s32 size);
void func_80023204(s32 serial);

/* Sets the stream up. Its arguments are a list of keys and values
   (UnkStruct_80021740). */
s32 func_80022484(s32 first, ...) {
    uintptr_t channels;
    uintptr_t size;
    uintptr_t rate;
    uintptr_t buffers;
    uintptr_t callback;
    s32 result;
    u32 i;
    KEY_LIST_DECL

    KEY_LIST_START(first, 1 << 6)
    buffers = 5;
    rate = 44100;
    size = 0x400;
    callback = 0;
    channels = 0;
    func_8001E4C0(&D_800A0968, 0, sizeof(UnkStruct_800A0968));
    D_8009F630 = 0;
    D_8009F638 = 0;
    D_8009F63C = 0;
    func_80022B84(KEY_LIST(first), 6, &callback, NULL);
    func_80022B84(KEY_LIST(first), 3, &buffers, NULL);
    func_80022B84(KEY_LIST(first), 1, &rate, NULL);
    func_80022B84(KEY_LIST(first), 2, &size, NULL);
    func_80022B84(KEY_LIST(first), 10, &channels, NULL);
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
        port_idle();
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
                port_ear_kind(voice->unkD, PORT_MUSIC);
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
s32 func_80022B84(UnkStruct_80021740 *list, s32 key, uintptr_t *value, s32 *index) {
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

s32 func_80022BEC(void) {
    s32 offset;
    u32 i;
    s32 result;
    s32 addr;
    s32 start = D_8009F27C;

    result = i = offset = 0;
    for (; i < D_800A0968.unk14; i++) {
        addr = -1;
        if (start != 0) {
            addr = start + offset;
            offset += D_800A0968.unk6C * D_800A0968.unk70;
        }
        if (addr < 0) {
            return addr;
        }
        D_800A0968.unk24[i].unk20 = addr;
    }
    return result;
}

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

void func_80022D1C(u8 *data, u32 mode, s32 size) {
    s32 n;

    switch (mode) {
    case 0:
        data[1] |= 4;
        break;
    case 1:
        n = D_800A0968.unk6C - 0xF;
        data[n] |= 1;
        break;
    case 3:
        n = size - 0xF;
        data[n] = 1;
        break;
    }
}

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
#ifdef TARGET_PC
        /* (the second channel's turn can come with nothing there any more: the
           original sets the bit in the kernel's memory and sends that, 0 on,
           to be played; here it is silence) */
        if (D_800A0968.unk24[i].unk10 == NULL) {
            D_800A0968.unk24[i].unk10 = port_silence(D_800A0968.unk24[i].unk14);
        }
#endif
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
