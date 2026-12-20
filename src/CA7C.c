#include "common.h"
#include "CA7C.h"
#include "4214.h"
#include "psyq/libapi.h"
#include "psyq/libc.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"

/* A file's state, -9 for none (D_800A6D78's index, unsigned). */
#define FILE_STATE(i) ((i) < 4 && D_800A6D78[i].unk0 != 0 ? D_800A6D78[i].unk0 : -9)
/* A file's size, -9 for none. */
#define FILE_SIZE(i) ((i) < 4 && D_800A6D78[i].unk0 != 0 ? D_800A6D78[i].unk8 : -9)

/* .data */

/* Where files are looked for by default: the disc (1), then the PC's
   C:\PSX\ (2: the development kit's host file system), each with no
   directory of its own (D_8009F23C). */
UnkStruct_8009AA78 D_8009AA78 = {
    { 1, 2, 0, 0, 0, 0, 0, 0 },
    { D_8009F23C, D_8009F23C, D_8009F23C, D_8009F23C, D_8009F23C, D_8009F23C, D_8009F23C, D_8009F23C },
    1,
};
UnkStruct_8009AABC D_8009AABC = {
    { &D_8009AA78, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    1,
};

/* .sdata */

s32 D_8009F228 = 0; /* 1 while func_8001C808 starts the drive again */
s32 (*D_8009F22C)(void *) = NULL; /* frees a block (func_8001CDF0 by default) */
void *(*D_8009F230)(s32, s32) = NULL; /* gives a block (func_8001CDD0 by default) */
u8 D_8009F234 = 0; /* 1 once func_8001D248 has run */
s32 D_8009F238 = 0;
char D_8009F23C[] = "";
UnkStruct_8009AABC *D_8009F240 = &D_8009AABC;
s32 D_8009F244 = -1; /* the sector in D_800A85C0, in bytes */
u8 D_8009F248 = CdlReadN;
s32 D_8009F24C = 0;
s32 D_8009F250 = 0;
volatile u32 *D_8009F254 = &DMA1_CHCR;
char D_8009F258[] = "C:\\PSX\\"; /* the development kit's host directory */

/* .sbss */

static u8 D_8009F610[4]; /* CdlSetmode's parameter */
static UnkStruct_8001C27C D_8009F614; /* where the read is to start */
static s32 D_8009F618;               /* 1 while func_8001C808 calls back */
static UnkStruct_8001C27C D_8009F61C; /* where the drive is */
static s32 D_8009F620;               /* what func_8001E004's read gave */

/* Commons */

volatile u8 D_8009FA68; /* 1 once func_8001E004's read is done (func_8001DFF0) */

void func_8001C27C(UnkStruct_8001C27C *dst, UnkStruct_8001C27C *src) {
    dst->word = src->word;
}

/* pos a sector on (75 sectors a second, 60 seconds a minute), in BCD. */
#ifdef NON_MATCHING
/* 69 differing words (us 69, eu 69, de 69): the digits kept in registers where the original reloads them from the stack */
void func_8001C288(UnkStruct_8001C27C *pos) {
    u8 t[3];
    s32 carry;

    t[0] = (pos->loc.minute >> 4) * 10 + (pos->loc.minute & 0xF);
    t[1] = (pos->loc.second >> 4) * 10 + (pos->loc.second & 0xF);
    t[2] = (pos->loc.sector >> 4) * 10 + (pos->loc.sector & 0xF) + 1;
    carry = 0;
    if (t[2] == 75) {
        t[2] = 0;
        carry = 1;
    }
    t[1] += carry;
    carry = 0;
    if (t[1] == 60) {
        t[1] = 0;
        carry = 1;
    }
    t[0] += carry;
    pos->loc.minute = (t[0] / 10) * 16 + t[0] % 10;
    pos->loc.second = (t[1] / 10) * 16 + t[1] % 10;
    pos->loc.sector = (t[2] / 10) * 16 + t[2] % 10;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001C288);
#endif

s32 func_8001C3F8(UnkStruct_8001C27C *a, UnkStruct_8001C27C *b) {
    if (b->loc.minute > a->loc.minute) {
        return 1;
    }
    if (b->loc.minute < a->loc.minute) {
        return -1;
    }
    if (b->loc.second > a->loc.second) {
        return 1;
    }
    if (b->loc.second < a->loc.second) {
        return -1;
    }
    if (b->loc.sector > a->loc.sector) {
        return 1;
    }
    if (b->loc.sector < a->loc.sector) {
        return -1;
    }
    return 0;
}

void func_8001C470(UnkStruct_8001C27C *pos) {
    pos->word = 0;
}

/* Waits for the read in progress. */
s32 func_8001C478(s32 mode) {
    while (D_80010000.unk0 != 0) {
    }
    return 0;
}

/* pos from a place in bytes; what is left of a sector. */
s32 func_8001C494(UnkStruct_8001C27C *pos, u32 offset) {
    u32 secs = (offset >> 11) / 75;
    u8 sector = (offset >> 11) % 75;
    u8 minute = secs / 60;
    u8 second = secs % 60;
    u8 tens = second / 10; /* fake: the tens of the seconds first */

    pos->loc.track = 0;
    pos->loc.sector = (sector / 10) * 16 + sector % 10;
    pos->loc.minute = (minute / 10) * 16 + minute % 10;
    pos->loc.second = tens * 16 + second % 10;
    return offset & 0x7FF;
}

/* pos's place in bytes. */
s32 func_8001C588(CdlLOC *pos) {
    s32 n = pos->minute / 16 * 10 + pos->minute % 16;

    n *= 60;
    n += pos->second / 16 * 10 + pos->second % 16;
    n *= 75;
    n += pos->sector / 16 * 10 + pos->sector % 16;
    return n * 0x800;
}

/* A read's callback that does nothing. */
void func_8001C60C(s32 arg0, s32 arg1) {
}

/* CdSyncCallback's while seeking: reading once the seek is done. */
void func_8001C614(u8 intr, u8 *result) {
    switch (intr) {
        case CdlNoIntr:
        case CdlDataReady:
            break;
        case CdlComplete:
            if (D_80010000.unk0 == 1) {
                D_80010000.unk0 = 2;
                CdSyncCallback(D_80010000.unk1C);
            }
            break;
        case CdlAcknowledge:
        case CdlDataEnd:
        case CdlDiskError:
            break;
    }
}

/* Reading again from where the drive is. */
void func_8001C680(void) {
    while (CdReady(1, NULL) != 0) {
    }
    CD_REG0 = 0;
    CD_REG3 = 0;
    if (CdControl(CdlSetmode, D_8009F610, D_800A0798) == 0) {
        exit(-1);
    }
    func_8001C27C(&D_8009F61C, &D_8009F614);
    if (CdControlF(CdlReadN, &D_8009F614.loc.minute) == 0) {
        D_80010000.unk0 = 0;
    }
}

/* Seeking to the read's place again. */
void func_8001C718(void) {
    func_8001C494(&D_8009F614, D_800A6D78[D_80010000.unk10].unkC);
    while (CdReady(1, NULL) != 0) {
    }
    CD_REG0 = 0;
    CD_REG3 = 0;
    if (CdControl(CdlSetmode, D_8009F610, D_800A0798) == 0) {
        exit(-1);
    }
    D_80010000.unk0 = 1;
    D_80010000.unk1C = CdSyncCallback(func_8001C614);
    func_8001C27C(&D_8009F61C, &D_8009F614);
    if (CdControlF(CdlReadN, &D_8009F614.loc.minute) == 0) {
        D_80010000.unk0 = 0;
    }
}

/* CdReadyCallback's: a sector read (or the drive's error). */
#ifdef NON_MATCHING
/* 182 differing words (us 182, eu 182, de 182): the loads and stores of D_80010000's fields scheduled otherwise, its address kept in other registers */
void func_8001C808(u8 intr, u8 *result) {
    UnkStruct_8001C27C hdr[3];
    u32 rest[0x48];
    s32 debug;
    s32 sector;
    s32 want;
    s32 ofs;
    s32 n;
    s32 i;

    debug = CdSetDebug(0);
    D_80010000.unkC = 0;
    if (intr == CdlDataReady) {
        switch (D_80010000.unk0) {
            case 1:
                break;
            case 2:
                if (D_8009F250 != 0) {
                    i = 0;
                    while (*D_8009F254 & 0x01000000) {
                        i++;
                        if (i == 0x10001) {
                            break;
                        }
                    }
                }
                CdGetSector(hdr, 3);
                sector = func_8001C588(&hdr[0].loc);
                want = D_800A6D78[D_80010000.unk10].unkC & ~0x7FF;
                if (sector != want) {
                    D_8009F244 = -1;
                    CdGetSector(D_800A85C0, 0x200);
                    CdGetSector(rest, 0x46);
                    if (sector >= want || want >= sector + 0x10) {
                        func_8001C718();
                    }
                    return;
                }
                func_8001C288(&D_8009F61C);
                ofs = D_800A6D78[D_80010000.unk10].unkC & 0x7FF;
                n = D_80010000.unk4 + ofs;
                if (n > 0x800) {
                    n = 0x800;
                }
                n -= ofs;
                if (n < 0x800) {
                    if (CdGetSector(D_800A85C0, 0x200) == 1) {
                        D_8009F244 = D_800A6D78[D_80010000.unk10].unkC & ~0x7FF;
                        memcpy(D_80010000.unk20, D_800A85C0 + ofs, n);
                    } else {
                        D_80010000.unkC = -0xC;
                    }
                } else if (CdGetSector(D_80010000.unk20, 0x200) == 0) {
                    D_80010000.unkC = -0xC;
                }
                CdGetSector(rest, 0x46);
                if (D_80010000.unkC >= 0) {
                    D_80010000.unk8 += n;
                    D_80010000.unk20 += n;
                    D_800A6D78[D_80010000.unk10].unkC += n;
                    D_80010000.unk4 -= n;
                }
                do { /* fake: a block, as in func_8001CC6C */
                    if (D_80010000.unkC < 0 || D_80010000.unk4 <= 0) {
                        D_80010000.unk0 = 0;
                        D_800A6D78[D_80010000.unk10].unk0 = 1;
                        D_8009F24C = 0x8CA;
                        if (D_80010000.unk24 == 1) {
                            D_800A6D78[D_80010000.unk10].unk0 |= 0x100;
                        }
                        D_8009F618 = 1;
                        D_80010000.unk14(D_80010000.unk8, D_80010000.unkC);
                        D_8009F618 = 0;
                    }
                } while (0);
                break;
            case 0:
                func_8001C288(&D_8009F61C);
                if (D_8009F24C != 0 && --D_8009F24C == 0) {
                    func_8001C680();
                    D_8009F24C = 0x8CA;
                }
                break;
            default:
                D_80010000.unkC = -0x18;
                break;
        }
    } else {
        D_80010000.unkC = -0x1D;
        D_8009F228 = 1;
        do {
            CdControl(CdlNop, NULL, D_800A0798);
            if (!(D_800A0798[0] & CdlStatShellOpen)) {
                break;
            }
            InterruptCallback(2, NULL);
            CdInit();
            func_8001C470(&D_8009F61C);
            D_80010000.unk18 = CdReadyCallback(func_8001C808);
            D_8009F618 = 0;
        } while (D_800A0798[0] & CdlStatShellOpen);
        func_8001C718();
        D_8009F228 = 0;
    }
    CdSetDebug(debug);
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001C808);
#endif

/* What the read wants of the sector in D_800A85C0 (func_8001CE54). */
void func_8001CC6C(void) {
    s32 ofs;
    s32 n;

    D_80010000.unkC = 0;
    ofs = D_800A6D78[D_80010000.unk10].unkC & 0x7FF;
    n = D_80010000.unk4 + ofs;
    if (n > 0x800) {
        n = 0x800;
    }
    n -= ofs;
    memcpy(D_80010000.unk20, D_800A85C0 + ofs, n);
    D_80010000.unk20 += n;
    D_80010000.unk4 -= n;
    do { /* fake: the block that keeps unk4's store before unk8's load */
        D_80010000.unk8 += n;
        D_800A6D78[D_80010000.unk10].unkC += n;
        if (D_80010000.unk4 <= 0) {
            D_80010000.unk0 = 0;
            D_800A6D78[D_80010000.unk10].unk0 = 1;
            if (D_80010000.unk24 == 1) {
                D_800A6D78[D_80010000.unk10].unk0 |= 0x100;
            }
            D_80010000.unk14(D_80010000.unk8, D_80010000.unkC);
        }
    } while (0);
}

void *func_8001CDD0(s32 size, s32 arg1) {
    return func_80017EBC(size, 2);
}

s32 func_8001CDF0(void *block) {
    func_800181D4(block);
    return 0;
}

s32 func_8001CE10(void) {
    if (D_8009F234 != 1 && func_8001D248(NULL, NULL, NULL) < 0) {
        return -2;
    }
    return 0;
}

/* Starts reading `size` bytes of file `index` into dst (modes 1 and
   0x11; -7 for the others); `done` (or func_8001C60C) is called at the
   end.  What is read already (from D_800A85C0's sector). */
#ifdef NON_MATCHING
/* 20 differing words (us 20, eu 20, de 20): the file's address computed in the other order, the result loaded through D_80010000's address */
s32 func_8001CE54(s32 index, u8 *dst, s32 size, void (*done)(s32, s32)) {
    UnkStruct_800A6D78 *file = &D_800A6D78[index];
    s32 ret;

    if (file->unk10 != 1 && file->unk10 != 0x11) {
        return -7;
    }
    ret = func_8001C478(0x11);
    if (ret < 0) {
        return ret;
    }
    file->unk0 = 2;
    D_80010000.unk14 = done;
    if (done == NULL) {
        D_80010000.unk14 = func_8001C60C;
    }
    D_80010000.unk4 = size;
    D_80010000.unk10 = index;
    D_80010000.unk20 = dst;
    D_80010000.unk8 = 0;
    if ((file->unkC & ~0x7FF) == D_8009F244) {
        func_8001CC6C();
    }
    if (D_80010000.unk4 > 0) {
        func_8001C494(&D_8009F614, file->unkC);
        while (CdReady(1, NULL) != 0) {
        }
        CD_REG0 = 0;
        CD_REG3 = 0;
        if (CdControl(CdlSetmode, D_8009F610, D_800A0798) == 0) {
            CdSyncCallback(D_80010000.unk1C);
            D_80010000.unk0 = 0;
            return -4;
        }
        if (D_8009F618 == 0) {
            SwEnterCriticalSection();
        }
        if (func_8001C3F8(&D_8009F61C, &D_8009F614) == 0) {
            D_80010000.unk0 = 2;
            if (D_8009F618 == 0) {
                SwExitCriticalSection();
            }
        } else {
            D_80010000.unk0 = 1;
            if (D_8009F618 == 0) {
                SwExitCriticalSection();
            }
            D_80010000.unk1C = CdSyncCallback(func_8001C614);
            func_8001C27C(&D_8009F61C, &D_8009F614);
            if (CdControl(D_8009F248, &D_8009F614.loc.minute, D_800A0798) == 0) {
                CdSyncCallback(D_80010000.unk1C);
                D_80010000.unk0 = 0;
                return -4;
            }
        }
    }
    return D_80010000.unk8;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001CE54);
#endif


/* Seeks file `index`'s next read (modes 1 and 0x11); -4 if it fails. */
s32 func_8001D0A0(s32 index) {
    s32 kind = D_800A6D78[index].unk10 & 0xF;

    if (kind == 1 || kind == 0x11) {
        func_8001C494(&D_8009F614, D_800A6D78[index].unkC);
        if (CdControl(CdlSeekL, &D_8009F614.loc.minute, D_800A0798) == 0) {
            return -4;
        }
    }
    return 0;
}

/* Starts the drive for reading in mode 1 or 0x11 (the others are -6):
   -0x10 while a read is in progress, -3 with the shell open, -4 if
   CdlSetmode fails. */
#ifdef NON_MATCHING
/* 43 differing words (us 43, eu 43, de 43): D_800A0798's address taken before CdInit in the original, the registers otherwise */
s32 func_8001D130(s32 mode) {
    s32 ret;

    if (mode != 1 && mode != 0x11) {
        return -6;
    }
    if (D_80010000.unk0 != 0) {
        return -0x10;
    }
    D_80010000.unk0 = 0;
    D_80010000.unk10 = -1;
    D_80010000.unk4 = 0;
    D_80010000.unk8 = 0;
    InterruptCallback(2, NULL);
    CdInit();
    func_8001C470(&D_8009F61C);
    D_80010000.unk18 = CdReadyCallback(func_8001C808);
    D_8009F618 = 0;
    CdControl(CdlNop, NULL, D_800A0798);
    CdControl(CdlNop, NULL, D_800A0798);
    ret = -3;
    if (!(D_800A0798[0] & CdlStatShellOpen)) {
        D_8009F610[1] = 0x82;
        D_8009F610[0] = 0xA2;
        ret = 0;
        if (CdControl(CdlSetmode, D_8009F610, D_800A0798) == 0) {
            ret = -4;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001D130);
#endif

/* Sets up reading: the block functions (both or neither: func_8001CDD0's
   and func_8001CDF0 then), the files closed, each mode 1 to 3 tried
   (D_800A8E68: 0 ready, 3 busy, 1 not a mode, 2 failed), the lists of
   where to look (D_8009AABC's for NULL).  -7 if no mode is ready. */
s32 func_8001D248(void *(*alloc)(s32, s32), s32 (*release)(void *), UnkStruct_8009AABC *dirs) {
    s32 i;
    s32 count = 0;

    if (alloc != NULL && release == NULL) {
        return -0x11;
    }
    if (alloc == NULL) {
        if (release != NULL) {
            return -0x11;
        }
        D_8009F230 = func_8001CDD0;
        D_8009F22C = func_8001CDF0;
    } else {
        D_8009F230 = alloc;
        D_8009F22C = release;
    }
    for (i = 0; i < 4; i++) {
        D_800A6D78[i].unk0 = 0;
    }
    for (i = 1; i < 4; i++) {
        switch (func_8001D130(i)) {
            case 0:
                D_800A8E68[i] = 0;
                count++;
                break;
            case -0x10:
                D_800A8E68[i] = 3;
                count++;
                break;
            case -6:
                D_800A8E68[i] = 1;
                break;
            case -4:
            case -3:
            default:
                D_800A8E68[i] = 2;
                break;
        }
    }
    if (count == 0) {
        return -7;
    }
    D_8009F234 = 1;
    if (dirs != NULL) {
        D_8009F240 = dirs;
    } else {
        D_8009F240 = &D_8009AABC;
    }
    return 0;
}

/* Closes file `index`: its state before (-0xF while it is read). */
s32 func_8001D3A8(u32 index) {
    s32 st = FILE_STATE(index) & 0xFF;

    if (st >= 0) {
        if (st == 2 || st == 3) {
            return -0xF;
        }
    }
    D_800A6D78[index].unk0 = 0;
    return st;
}

/* Opens `name` in `dir` (func_8001DC48 makes the path) for reading in
   `mode` (-mode as well; 2 and 3 read as 1): the file's index, < 0 if
   it fails (-0xA: none free; -5: not found). */
#ifdef NON_MATCHING
/* 58 differing words (us 58, eu 58, de 58): the returns of -0xA and -5 branched otherwise, D_800A6DD8's address held in another register */
s32 func_8001D424(char *name, s32 mode, char *dir) {
    s32 i;
    s32 ret;
    s32 tries;

    if (func_8001CE10() < 0) {
        return -2;
    }
    for (i = 0; i < 4; i++) {
        if (D_800A6D78[i].unk0 == 0) {
            break;
        }
        if ((D_800A6D78[i].unk0 & 0xFF) < 0 || (D_800A6D78[i].unk0 & 0xFF) >= 4) {
            return -0x17;
        }
    }
    if (i == 4) {
        return -0xA;
    }
    if (mode < 0) {
        mode = -mode;
    }
    if ((mode & 0xF) == 3) {
        mode = 1;
    }
    if ((mode & 0xF) == 2) {
        mode = 1;
    }
    ret = func_8001DC48(mode, name, dir, D_800A6DD8);
    if (ret < 0) {
        return ret;
    }
    if (mode != 1 && mode != 0x11) {
        return -6;
    }
    ret = func_8001C478(mode);
    if (ret < 0) {
        return ret;
    }
    for (tries = 0; tries < 5; tries++) {
        if (CdSearchFile(&D_800A6E20, D_800A6DD8) != NULL) {
            break;
        }
    }
    if (tries == 5) {
        return -5;
    }
    D_800A6D78[i].unk4 = func_8001C588(&D_800A6E20.pos);
    D_800A6D78[i].unk10 = mode;
    D_800A6D78[i].unk8 = D_800A6E20.size;
    D_800A6D78[i].unkC = D_800A6D78[i].unk4;
    D_800A6D78[i].unk0 = 1;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001D424);
#endif

/* Opens `name` from the places of D_8009F240's list `list`, in turn. */
s32 func_8001D5E4(char *name, s32 list) {
    UnkStruct_8009AA78 *places;
    s32 err = -5;
    s32 count;
    s32 i;
    s32 ret;

    if (func_8001CE10() < 0) {
        return -2;
    }
    if (list >= D_8009F240->unk20 || list < 0) {
        return -8;
    }
    places = D_8009F240->unk0[list];
    count = places->unk40;
    for (i = 0; i < count; i++) {
        ret = func_8001D424(name, places->unk0[i], places->unk20[i]);
        if (ret >= 0) {
            return ret;
        }
        if (ret != -6 && ret != -5) {
            err = ret;
        }
    }
    return err;
}

/* Seeks file `index` (whence & 7: 0 from its start, 1 from here, 2 from
   its end, 3 only where it is; & 8: the drive too): where it is now. */
#ifdef NON_MATCHING
/* 51 differing words (us 51, eu 51, de 51): the switch's cases laid out otherwise and the variables in other registers */
s32 func_8001D6D0(u32 index, s32 offset, s32 whence) {
    s32 ret;
    s32 start;
    s32 pos;
    s32 at;
    s32 rel;

    ret = FILE_STATE(index);
    if (ret < 0) {
        return ret;
    }
    while ((D_800A6D78[index].unk0 & 0xFF) == 2 || (D_800A6D78[index].unk0 & 0xFF) == 3) {
    }
    D_800A6D78[index].unk0 = 2;
    if ((D_800A6D78[index].unk10 & 0xF) == 1) {
        ret = func_8001C478(D_800A6D78[index].unk10);
        if (ret < 0) {
            return ret;
        }
    }
    start = D_800A6D78[index].unk4;
    pos = D_800A6D78[index].unkC;
    switch (whence & 7) {
        default:
        case 0:
            at = start + offset;
            break;
        case 1:
            at = pos + offset;
            break;
        case 2:
            at = start + D_800A6D78[index].unk8 + offset;
            break;
        case 3:
            return pos - start;
    }
    rel = at - start;
    if (rel > D_800A6D78[index].unk8 || rel < 0) {
        rel = D_800A6D78[index].unk8;
        if (rel < 0) {
            rel = 0;
        }
        at = rel + start;
    }
    D_800A6D78[index].unkC = at;
    if (whence & 8) {
        ret = func_8001D0A0(index);
        if (ret < 0) {
            return ret;
        }
    }
    D_800A6D78[index].unk0 = 1;
    if (rel >= D_800A6D78[index].unk8) {
        D_800A6D78[index].unk0 |= 0x100;
    }
    return rel;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001D6D0);
#endif

/* Reads `size` bytes of file `index` into dst, `done` called at the end:
   how many (-0xE at its end). */
#ifdef NON_MATCHING
/* 51 differing words (us 51, eu 51, de 51): the read's result and count in each other's registers */
s32 func_8001D90C(u32 index, u8 *dst, s32 size, void (*done)(s32, s32)) {
    s32 end = 0;
    s32 mode = D_800A6D78[index].unk10;
    s32 st;
    s32 fsize;
    s32 pos;
    s32 n;

    do {
        st = FILE_STATE(index);
        if (st < 0) {
            return st;
        }
        if (st & 0x100) {
            return -0xE;
        }
    } while (st == 2 || st == 3);
    D_800A6D78[index].unk0 = 3;
    fsize = D_800A6D78[index].unk8;
    pos = D_800A6D78[index].unkC - D_800A6D78[index].unk4;
    if (pos >= fsize) {
        D_800A6D78[index].unk0 = 0x101;
        return -0xE;
    }
    st = 0;
    if (pos + size >= fsize) {
        size = fsize - pos;
        end = 0x100;
        if (mode == 0x11) {
            D_80010000.unk24 = 0;
        }
    }
    n = 0;
    if ((mode & 0xF) != 1) {
        D_800A6D78[index].unk0 = 2;
        st = func_8001D0A0(index);
    }
    if (st >= 0) {
        n = func_8001CE54(index, dst, size, done);
        st = 0;
        if (n < 0) {
            st = n;
            n = 0;
        } else if ((mode & 0xF) != 1) {
            D_800A6D78[index].unkC += n;
        }
    }
    if (st < 0) {
        D_800A6D78[index].unk0 = 1;
        if (done != NULL) {
            done(n, st);
        }
        return st;
    }
    if ((mode & 0xF) != 1) {
        D_800A6D78[index].unk0 = end | 1;
        if (done != NULL) {
            done(n, st);
        }
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001D90C);
#endif

/* func_8001D90C, waiting for the end in mode 1 (as 0x11 meanwhile). */
s32 func_8001DB60(s32 index, u8 *dst, s32 size, void (*done)(s32, s32)) {
    s32 ret;

    switch (D_800A6D78[index].unk10) {
        case 2:
        case 3:
        case 0x11:
            return func_8001D90C(index, dst, size, done);
        case 1:
            while ((D_800A6D78[index].unk0 & 0xFF) == 2 || (D_800A6D78[index].unk0 & 0xFF) == 3) {
            }
            D_800A6D78[index].unk10 |= 0x10;
            ret = func_8001D90C(index, dst, size, done);
            D_800A6D78[index].unk10 &= ~0x10;
            return ret;
    }
    return -6;
}

/* Makes out, the path of `name` in `dir`, for `mode` (& 0xF): a
   separator between them (':' after a one-letter name in mode 2), the
   characters the disc's names may not have dropped, and for the disc
   (mode 1) a name in upper case, '/' as '\', a "cdrom:" prefix's ':'
   dropping what came before, ".;1" completed: its length, < 0 if it is
   no name (-0x13) or too long (-0x12). */
/* Makes out, the path of `name` in `dir`, for `mode` (& 0xF): a
   separator between them (':' after a one-letter name in mode 2), the
   characters the disc's names may not have dropped, and for the disc
   (mode 1) a name in upper case, '/' as '\', a "cdrom:" prefix's ':'
   dropping what came before, ".;1" completed: its length, < 0 if it is
   no name (-0x13) or too long (-0x12). */
/* Makes out, the path of `name` in `dir`, for `mode` (& 0xF): a
   separator between them (':' after a one-letter name in mode 2), the
   characters the disc's names may not have dropped, and for the disc
   (mode 1) a name in upper case, '/' as '\', a "cdrom:" prefix's ':'
   dropping what came before, ".;1" completed: its length, < 0 if it is
   no name (-0x13) or too long (-0x12). */
/* Makes out, the path of `name` in `dir`, for `mode` (& 0xF): a
   separator between them (':' after a one-letter name in mode 2), the
   characters the disc's names may not have dropped, and for the disc
   (mode 1) a name in upper case, '/' as '\', a "cdrom:" prefix's ':'
   dropping what came before, ".;1" completed: its length, < 0 if it is
   no name (-0x13) or too long (-0x12). */
#ifdef NON_MATCHING
/* 222 differing words (us 222, eu 222, de 222): out's index strength-reduced to a pointer, the colon's tests folded */
s32 func_8001DC48(s32 mode, char *name, char *dir, char *out) {
    char buf[0x40];
    s32 last;
    s32 nlen = 0;
    s32 n = 0;
    s32 slashes = 0;
    u8 semi = 0;
    s32 dot = -9;
    s32 colon = -9;
    s32 colon2 = -9;
    s32 i;
    u8 c;

    mode &= 0xF;
    if (name != NULL) {
        nlen = strlen(name);
    }
    if (dir != NULL) {
        n = strlen(dir);
    }
    if (n + nlen == 0) {
        *out = 0;
        return n;
    }
    if (n + nlen + 1 >= 0x40) {
        return -0x12;
    }
    if (n != 0) {
        strcpy(buf, dir);
        if (nlen > 0) {
            c = dir[n - 1];
            if (c != '\\' && c != ':' && c != ';' && c != '.' && c != '/') {
                c = name[0];
                if (c != '\\' && c != ':' && c != ';' && c != '.' && c != '/') {
                    if (nlen == 1 && mode == 2) {
                        buf[n] = ':';
                    } else {
                        buf[n] = '\\';
                    }
                    n++;
                }
            }
        }
    }
    buf[n] = 0;
    if (nlen != 0) {
        strcat(buf, name);
    }
    last = strlen(buf) - 1;
    n = i = -1;
    for (;;) {
        i++;
        c = toupper(buf[i]);
        if (c >= 1 && c <= 0x2C && c != '!' && c != '*') {
            continue;
        }
        if (c >= '=' && c <= '@' && c != '?') {
            continue;
        }
        if (c >= '[' && c != '\\' && c != '_') {
            continue;
        }
        if (mode == 1) {
            switch (c) {
                case ':':
                    if (colon >= 0 || dot >= 0 || colon2 >= 0 || slashes > 0) {
                        return -0x13;
                    }
                    c = 0xFF;
                    n = -1;
                    break;
                case ';':
                    if (n == -1) {
                        return -0x13;
                    }
                    if (semi == 1) {
                        return -0x13;
                    }
                    if (i == last) {
                        c = 0xFF;
                    } else if (dot < 0) {
                        dot = n + 1;
                        i--;
                        c = '.';
                    } else {
                        semi = 1;
                    }
                    break;
                case '.':
                    if (dot >= 0) {
                        return -0x13;
                    }
                    dot = n + 1;
                    break;
                case '/':
                    c = '\\';
                    break;
                case '\\':
                    slashes++;
                    break;
                case 0:
                    if (n < 0) {
                        return -0x13;
                    }
                    if (dot < 0) {
                        out[++n] = '.';
                    }
                    if (semi == 0) {
                        out[++n] = ';';
                        out[++n] = '1';
                    }
                    break;
            }
        }
        if (c < 0x80) {
            out[++n] = c;
        }
        if (c == 0) {
            break;
        }
    }
    return n;
}
#else
INCLUDE_ASM("asm/nonmatchings/CA7C", func_8001DC48);
#endif

/* func_8001E004's read's callback. */
void func_8001DFF0(s32 size, s32 err) {
    D_8009FA68 = 1;
    D_8009F620 = size;
}

/* Reads all of file `index` into dst and closes it: how many bytes
   (in *size too). */
s32 func_8001E004(u32 index, u8 *dst, s32 *size) {
    s32 ret;
    s32 n;

    if (dst == NULL) {
        return -0x11;
    }
    ret = FILE_STATE(index);
    if (ret < 0) {
        return ret;
    }
    D_8009FA68 = 0;
    D_8009F620 = 0;
    ret = func_8001D90C(index, dst, FILE_SIZE(index), func_8001DFF0);
    if (ret < 0) {
        return ret;
    }
    while (D_8009FA68 == 0) {
    }
    n = D_8009F620;
    func_8001D3A8(index);
    if (size != NULL) {
        *size = n;
    }
    return n;
}

/* Loads file `name` into a block of D_8009F230's (*data; its size in
   *size): from list `list`'s places, or for list < 0 from C:\PSX\ in
   mode -list. */
s32 func_8001E110(char *name, s32 list, void **data, s32 *size, s32 arg4) {
    u32 index;

    if (list < 0) {
        index = func_8001D424(name, -list, D_8009F258);
    } else {
        index = func_8001D5E4(name, list);
    }
    if (index >= 4 || D_800A6D78[index].unk0 == 0) {
        return -5;
    }
    if (FILE_SIZE(index) == 0) {
        *size = 0;
        *data = NULL;
        return 0;
    }
    *data = D_8009F230(FILE_SIZE(index), arg4);
    if (*data == NULL) {
        return -0x16;
    }
    return func_8001E004(index, *data, size);
}

void *func_8001E240(s32 size, s32 arg1) {
    s32 *block;

    if (size == 0) {
        return NULL;
    }
    block = malloc3(size + 4);
    D_80010028 += size + 4;
    D_8001002C = D_80010028 >= D_8001002C ? D_80010028 : D_8001002C;
    if (block == NULL) {
        return NULL;
    }
    *block = size;
    return block + 1;
}

void func_8001E2C0(void *block) {
    if (block != NULL) {
        s32 size = ((s32 *) block)[-1];
        D_80010028 = D_80010028 - size - 4;
        free3((s32 *) block - 1);
    }
}

/* A block's size (func_8001E240's word before it), -1 for none. */
s32 func_8001E304(void *block) {
    s32 size = -1;

    if (block != NULL) {
        size = ((s32 *) block)[-1];
    }
    return size;
}
