#include "common.h"
#include "13B14.h"
#include "psyq/libsnd.h"
#include "4214.h"
#include "EB18.h"
#include "119FC.h"
#include "12C84.h"
#include "190BC.h"
#include "A16C.h"

s32 D_8009F9BC; /* where func_80023CA4 sends the next */
UnkStruct_80021CB0 *D_800A8E48[8]; /* the banks (func_8002333C) */
UnkStruct_800A07B4 D_800AB0E8[24]; /* the voices */

static u8 D_8009F26C = 0; /* 1 once func_8002333C has set the sound up */
static UnkStruct_80019C38 *D_8009F270 = NULL; /* a bank to load: the entry with its header ... */
static UnkStruct_80019C38 *D_8009F274 = NULL; /* and the one with its samples (func_80023930) */
s32 D_8009F278 = 0;
s32 D_8009F27C = 0; /* (12C84 uses it too) */
static UnkStruct_80029650 *D_8009F280 = NULL; /* the stream's data under way (190BC's func_8002A398) */

static UnkStruct_80019C38 *D_8009F640[2];
static s32 D_8009F648;
static s32 D_8009F64C;
static volatile s32 D_8009F650; /* 1 once func_80023CA4's transfer is done */

static UnkStruct_800A0A00 D_800A0A00[8];
static UnkStruct_800A0A80 D_800A0A80;

UnkStruct_80029650 *func_800246A8(s32 arg0);
u8 func_800241D0(u16 key, u8 group, s8 id, s8 bank, UnkStruct_80047344 *def);
u8 func_800242B4(s32 index, u8 group);
void func_80023478(void);

/* For the port's --view: the voice's sound is where who speaks is. */
#ifdef TARGET_PC
#define EAR_AT_SPEAKER(voice) ear_at_speaker(voice)
static void ear_at_speaker(UnkStruct_800AACC8 *voice) {
    UnkStruct_8002AD58 *who = D_800A0A80.unk18 != 0 ? func_80045164(D_800A0A80.unkC) : NULL;

    if (who != NULL) {
        port_ear_at(voice, who->unk28.unk4.unk24.unk0, who->unk28.unk4.unk24.unk8, NULL);
    }
}
#else
#define EAR_AT_SPEAKER(voice)
#endif

/* Called each vertical blank (EB18's func_8001F0FC). */
void func_80023314(void) {
    if (D_8009F26C != 0) {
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
        D_8009F26C = 1;
    }
    D_800A0A80.unk8 = 0;
    D_800A0A80.unk0.unk0 = NULL;
    D_800A0A80.unk0.unk4 = 0;
    D_8009F648 = 0;
    func_80044F8C();
    return D_8009F26C;
}

void func_80023478(void) {
    if (D_8009F26C != 0) {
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
        D_8009F26C = 0;
    }
}

void func_80023500(s32 index) {
    if ((u32) index < 8) {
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
            table = (UnkStruct_80023528 *) D_8009F640[t]->unk0;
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

/* Adds a bank's sounds to the game's (its table's, by `id`): 1 once done. */
u8 func_800235D4(s32 id) {
    s32 index;
    u8 result;
    s32 i;
    s32 j;
    s8 bank;
    UnkStruct_80023528 *table;
    UnkStruct_80047344 *e;

    result = 0;
    table = func_80023528(id, &index);
    if (table != NULL) {
        bank = -1;
        for (i = 0; i < 8; i++) {
            if (D_800A0A00[i].unk1 == id) {
                bank = D_800A0A00[i].unk0;
                break;
            }
        }
        if (bank != -1) {
            e = (UnkStruct_80047344 *) ((u8 *) table + table->unk4[index].unk4);
            for (j = 0; j < table->unk4[index].unk2; e++, j++) {
                func_800241D0(e->unk0, e->unk2, id, bank, e);
            }
            result = 1;
        }
    }
    return result;
}

/* Loads the bank D_8009F270 and D_8009F274 have, once both are there. */
void func_800236FC(void) {
    u16 i = 0;
    u8 drop = 0;
    s32 bank;

    if (D_8009F270 != NULL && D_8009F274 != NULL) {
        if (D_8009F270->unk1C == D_8009F274->unk1C && func_80023528(D_8009F270->unk1C, NULL) != NULL) {
            for (i = 0; i < 8; i++) {
                if (D_800A0A00[i].unk0 == -1) {
                    break;
                }
            }
            if (i >= 8) {
                drop = 1;
            }
        } else {
            drop = 1;
        }
        if (drop) {
            func_800181D4(D_8009F270);
            func_800181D4(D_8009F274);
        } else {
            bank = func_80021CB0((UnkStruct_80021CB0 *) D_8009F270->unk0, (u8 *) D_8009F274->unk0, -1, func_80023500, i);
            if (bank >= 0) {
                D_800A0A00[i].unk2 = 1;
                D_800A0A00[i].unkC = D_8009FA2C + 1500;
                D_800A0A00[i].unk0 = bank;
                D_800A0A00[i].unk1 = D_8009F270->unk1C;
                D_800A0A00[i].unk4 = D_8009F270;
                D_800A0A00[i].unk8 = D_8009F274;
            }
        }
        D_8009F274 = NULL;
        D_8009F270 = NULL;
    }
}

/* Whether the banks are all loaded; it adds the sounds of those that are
   now, and gives sound up when one takes too long. */
u8 func_8002385C(void) {
    s32 done = 1;
    u32 i;

    if (D_8009F26C != 0) {
        for (i = 0; i < 8; i++) {
            if (D_800A0A00[i].unk2 == 2) {
                if (D_800A0A00[i].unk8 != NULL) {
                    func_800181D4(D_800A0A00[i].unk8);
                    D_800A0A00[i].unk8 = NULL;
                }
                D_800A0A00[i].unk2 = 0;
                func_800235D4(D_800A0A00[i].unk1);
            } else if (D_800A0A00[i].unk2 == 1) {
                done = 0;
                if (D_800A0A00[i].unkC < D_8009FA2C) {
                    func_80023478();
                    done = 1;
                    break;
                }
            }
        }
    }
    return done;
}

/* The loader of a mission file's sounds: a bank's header and its samples
   (func_800236FC loads the two), or a table of ids (D_8009F640). */
void func_80023930(UnkStruct_80019C38 *entry) {
    s32 i;

    if (D_8009F26C != 0) {
        switch ((u32) entry->unk18) {
        case TAG_CVKH:
            D_8009F270 = entry;
            break;
        case TAG_CVKB:
            D_8009F274 = entry;
            break;
        case TAG_CSHD:
            if (((UnkStruct_80023528 *) entry->unk0)->unk0 != 4) {
                func_800181D4(entry);
                break;
            }
            for (i = 0; i < 2; i++) {
                if (D_8009F640[i] == NULL) {
                    D_8009F640[i] = entry;
                    break;
                }
            }
            if (i == 2) {
                func_800181D4(entry);
            }
            break;
        default:
            func_800181D4(entry);
            break;
        }
        func_800236FC();
    } else {
        func_800181D4(entry);
    }
}

/* Empties every bank of the game's. */
void func_80023A24(void) {
    s32 i;
    s32 j;
    s32 count;

    for (i = 0; i < 0x6E; i++) {
        count = D_800A7938[i].unk10;
        for (j = 0; j < count; j++) {
            func_800242B4(i, D_800A7938[i].unk0[0].unk0);
        }
    }
}

/* Frees the bank with `id`, and takes its sounds out of the game's. */
void func_80023AB4(s32 id) {
    u32 i;
    u32 j;
    s32 k;
    UnkStruct_800A7938 *bank;

    if (id >= 0) {
        for (i = 0; i < 8; i++) {
            if (D_800A0A00[i].unk1 == id) {
                bank = D_800A7938;
                for (j = 0; j < 0x6E; j++, bank++) {
                    for (k = bank->unk10 - 1; k >= 0; k--) {
                        if (bank->unk0[k].unk2 == id) {
                            func_800242B4(j, bank->unk0[k].unk0);
                        }
                    }
                }
                if (D_800A0A00[i].unk0 != -1) {
                    func_80021DAC(D_800A0A00[i].unk0);
                    D_800A0A00[i].unk0 = -1;
                }
                if (D_800A0A00[i].unk4 != NULL) {
                    func_800181D4(D_800A0A00[i].unk4);
                    D_800A0A00[i].unk4 = NULL;
                }
                if (D_800A0A00[i].unk8 != NULL) {
                    func_800181D4(D_800A0A00[i].unk8);
                    D_800A0A00[i].unk8 = NULL;
                }
                D_800A0A00[i].unk1 = -1;
                D_800A0A00[i].unk2 = 0;
                break;
            }
        }
    }
}

void func_80023BF8(void) {
    u32 i;

    if (D_8009F26C != 0) {
        for (i = 0; i < 8; i++) {
            func_80023AB4(D_800A0A00[i].unk1);
        }
        func_80023A24();
        for (i = 0; i < 2; i++) {
            if (D_8009F640[i] != NULL) {
                func_800181D4(D_8009F640[i]);
                D_8009F640[i] = NULL;
            }
        }
        func_80044EF8();
    }
}

void func_80023C94(s32 arg0) {
    D_8009F650 = 1;
}

/* Sends `size` bytes to the SPU's memory after what it sent last (first 1:
   to the start), and waits for them: 1, or 0 if it took too long. */
u8 func_80023CA4(u8 *data, u32 size, s32 first) {
    UnkStruct_800A8EA8 transfer;
    s32 timeout;
    s32 result;

    result = 0;
    timeout = 0xFFFFF;
    if (D_8009F278 != 0) {
        if (first == 1) {
            D_8009F9BC = D_8009F278;
        }
        size = ((size + 0x3F) >> 6) << 6;
        transfer.unk14 = 1;
        transfer.unk0 = D_8009F9BC;
        transfer.unk4 = size;
        transfer.unk8 = data;
        transfer.unkC = func_80023C94;
#ifdef TARGET_PC
        transfer.unk10 = 0; /* (never set, never used) */
#endif
        D_8009F650 = 0;
        func_800212F8(&transfer);
        /* (us: an interrupt of the stream's (12C84) between func_800212F8's
           start of the transfer and its queue's next place puts its own
           transfer in the same place, and this one's end is never told: the
           wait is then the whole of it, 22 vertical blanks) */
        while (D_8009F650 == 0 && timeout-- > 0) {
            port_idle_until(timeout, 0xFFFFF / 22);
        }
        if (timeout > 0) {
            result = 1;
            D_8009F9BC += size;
        }
    }
    return result;
}

/* Once a frame: ends the voice of D_800A0A80 when its time is up, and
   keeps it where it comes from. */
void func_80023D78(void) {
    UnkStruct_800458E8 place;

    if (D_800A0A80.unk10 != 0) {
        if (D_8009FA2C + 3000 < D_800A0A80.unk10 || D_800A0A80.unk10 < D_8009FA2C) {
            D_800A0A80.unk10 = 0;
            func_80023E84();
        }
    } else if (D_800A0A80.unk8 != 0) {
        D_800A0A80.unk10 = 0;
        func_80023E84();
    }
    if (D_8009F26C != 0 && D_800A0A80.unk8 != 0 && D_800A0A80.unk18 != 0) {
        if (func_800450A4(D_800A0A80.unkC, &place) && func_800474C4(&D_800A0A80.unk0) == 1) {
            EAR_AT_SPEAKER(D_800A0A80.unk0.unk0);
            func_80047800(D_800A0A80.unk0.unk0, place.unk1, place.unk0, -1);
        } else {
            func_80023E84();
        }
    }
}

/* Stops D_800A0A80's voice. */
void func_80023E84(void) {
    if (D_800A0A80.unk8 == 1) {
        if (D_800A0A80.unk0.unk0 != NULL) {
            func_80022240(D_800A0A80.unk0.unk0->unkD);
        }
        D_800A0A80.unk8 = 0;
        if (D_800A0A80.unk18 == 0) {
            func_80045370();
        }
    }
    func_800474F0(&D_800A0A80.unk0);
    D_800A0A80.unk10 = 0;
    func_80029720();
}

/* Starts D_800A0A80's voice, with what func_80023CA4 has sent: whether it
   plays. */
u8 func_80023F08(void) {
    UnkStruct_800458E8 place;
    UnkStruct_80021F98 req;
    s32 index;
    UnkStruct_800AACC8 *voice;

    if (D_8009F278 == 0) {
        func_80023E84();
    }
    if (func_800474C4(&D_800A0A80.unk0) == 1) {
        voice = D_800A0A80.unk0.unk0;
        if (D_800A0A80.unk18 != 0) {
            if (!func_800450A4(D_800A0A80.unkC, &place)) {
                func_80023E84();
                voice = NULL;
            }
        } else {
            place.unk0 = func_80045050();
            place.unk1 = 0x40;
        }
        if (voice != NULL) {
            EAR_AT_SPEAKER(voice);
            port_ear_kind(voice->unkD, PORT_VOICES);
            req.unk0 = 0x400;
            req.unk4 = place.unk0;
            req.unk8 = place.unk1;
            if (func_800220C4(100, voice->unkD, &req, D_8009F278) == -1) {
                func_800474F0(&D_800A0A80.unk0);
            } else {
                if (D_800A0A80.unk18 != 0) {
                    func_80047800(voice, place.unk1, place.unk0, -1);
                }
                index = voice->unkD;
                func_800221E4(1, &index);
                D_800A0A80.unk8 = 1;
                D_800A0A80.unk10 = D_8009FA2C + D_800A0A80.unk14;
            }
        }
    }
    return D_800A0A80.unk8 == 1;
}

/* Takes a voice for D_800A0A80, `size` bytes long: whether there is one.
   (arg2 unused: 14FA8's func_80029748 passes 0.) */
u8 func_80024064(s32 arg0, s32 size, s32 arg2) {
    UnkStruct_800AACC8 *voice = NULL;

    if (D_8009F26C != 0) {
        if (func_80024170()) {
            func_80023E84();
        }
        D_800A0A80.unk10 = 0;
        voice = func_80046B04(0x7F, 10, 0, 0xFF);
        if (voice != NULL) {
            func_8004749C(&D_800A0A80.unk0, voice);
            if (func_80045028(arg0)) {
                D_800A0A80.unk18 = 1;
                D_800A0A80.unkC = arg0;
            } else {
                D_800A0A80.unk18 = 0;
                D_800A0A80.unkC = -1;
            }
        }
        if (voice != NULL) {
            D_800A0A80.unk14 = size / 21;
            if (D_800A0A80.unk14 > 3000) {
                D_800A0A80.unk14 = 2100;
            }
        }
    }
    return voice != NULL;
}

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

/* Adds a sound to the bank `def` makes for the key: 1, or 0 when it is
   full. */
u8 func_800241D0(u16 key, u8 group, s8 id, s8 bank, UnkStruct_80047344 *def) {
    s32 result;
    s32 index;
    UnkStruct_800A7938 *b;

    index = func_80047344(def, key & 0xFF);
    result = 0;
    if (index != -1) {
        b = &D_800A7938[index];
        if (b->unk14 != 0 && b->unk10 < 4) {
            b->unk0[b->unk10].unk0 = group;
            b->unk0[b->unk10].unk2 = id;
            b->unk0[b->unk10].unk1 = bank;
            b->unk10++;
            result = 1;
        }
    }
    return result;
}

/* Takes the sound `group` out of a bank of the game's: whether it had it. */
u8 func_800242B4(s32 index, u8 group) {
    u8 result = 0;
    s32 i;
    UnkStruct_800A7938 *bank = &D_800A7938[index];

    for (i = 0; i < bank->unk10; i++) {
        if (bank->unk0[i].unk0 == group) {
            bank->unk10--;
            if (i != bank->unk10) {
                bank->unk0[i] = bank->unk0[bank->unk10];
            }
            result = 1;
            break;
        }
    }
    return result;
}

u8 func_80024358(UnkStruct_800A7938 *bank, UnkStruct_800AACC8 *voice, s32 arg2, s32 arg3, s32 arg4) {
    UnkStruct_80021F98 req;
    UnkStruct_80024358 *e;
    s32 result;

    req.unk4 = arg3;
    req.unk8 = arg2;
    req.unk0 = -1;
    e = voice->unk14;
    if (e->unk1 != -1 && func_80021F98(e->unk1, e->unk0, 0, bank->unk13, voice->unkD, &req) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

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
            func_800246A8(arg0);
        }
    }
}

/* Starts the music's stream: its first data, NULL if it can't. */
UnkStruct_80029650 *func_800244A4(void) {
    UnkStruct_80029650 *block = NULL;

    if (D_8009F26C != 0) {
        if (func_800226C8()) {
            func_800226D8();
            if (D_8009F280 != NULL) {
                func_8002A31C(D_8009F280, 0);
                D_8009F280 = NULL;
            }
        }
        D_8009F648 = 1;
        D_8009F64C = 450;
        D_8009F280 = NULL;
        if (func_80022484(1, 14260, 2, 0x2FC0, 3, 3, 10, 2, 6, func_80024470, 0) < 0) {
            func_80024630(0);
            return block;
        }
        block = func_800246A8(4);
        if (block != NULL) {
            if (func_80022710() == 0) {
                func_80024630(0);
                return NULL;
            }
            if (port_match_shared(func_800451E0()) != 0) {
                func_800227BC(0, port_match_shared(func_80045288()), 0);
                func_800227BC(1, port_match_shared(func_80045288()), 0x7F);
            } else {
                func_800227BC(0, port_match_shared(func_80045288()), 0x40);
                func_800227BC(1, port_match_shared(func_80045288()), 0x40);
            }
            func_800228F4();
        }
    }
    return block;
}

/* Stops the music's stream (arg0: once what is sent has been played). */
void func_80024630(s32 arg0) {
    if (D_8009F26C != 0) {
        if (D_8009F648 == 1) {
            if (arg0 != 0) {
                func_80022700();
            } else {
                func_800226D8();
            }
            D_8009F648 = 0;
        }
        if (D_8009F280 != NULL) {
            func_8002A31C(D_8009F280, 0);
            D_8009F280 = NULL;
        }
        func_8002A544();
    }
}

/* The next of the stream's data: its two channels', one after the other
   (arg0 unused). */
UnkStruct_80029650 *func_800246A8(s32 arg0) {
    u8 *data = NULL;

    if (D_8009F280 != NULL) {
        func_8002A31C(D_8009F280, 1);
        D_8009F280 = NULL;
    }
    D_8009F280 = func_8002A398();
    if (D_8009F280 != NULL) {
        *(volatile s32 *) &D_8009F280->unk4;
        data = D_8009F280->unk8.vag.unk14;
    }
    if (data != NULL) {
        func_80022B28(data + 0x2FC0, 0x2FC0, 1, 0);
        func_80022B28(data, 0x2FC0, 0, 0);
    }
    return D_8009F280;
}

void func_80024730(s32 volume) {
    if (D_8009F648 != 0) {
        if (port_match_shared(func_800451E0()) != 0) {
            func_8002283C(0, volume, 0);
            func_8002283C(1, volume, 0x7F);
        } else {
            func_8002283C(0, volume, 0x40);
            func_8002283C(1, volume, 0x40);
        }
    }
}
