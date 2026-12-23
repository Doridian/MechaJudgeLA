#include "common.h"
#include "13B14.h"
#include "190BC.h"
#include "356F8.h"
#include "5A31C.h"
#include "78EC8.h"
#include "A16C.h"
#include "A874.h"
#include "CA7C.h"
#include "30BD0.h"
#include "74FE0.h"
#include "psyq/libc.h"

#define STREAM_SIZE 0x6000 /* what is read at once, into a buffer */
#define STREAM_BUFFERS 4

/* A file whose chunks have all come (func_80028DC0), until func_800295E8
   gives it out. */
typedef struct UnkStruct_80028DC0 {
    struct UnkStruct_80028DC0 *unk0; /* the next */
    UnkStruct_80019C38 *unk4;
} UnkStruct_80028DC0;
SIZE_CHECK(UnkStruct_80028DC0, 8);

/* A file whose chunks are coming. */
typedef struct UnkStruct_80028BCC {
    UnkStruct_80019C38 *unk0;
    s32 unk4; /* how much of its data has come */
} UnkStruct_80028BCC;
SIZE_CHECK(UnkStruct_80028BCC, 8);

/* The stream. */
typedef struct UnkStruct_800A0B70 {
    s32 unk0; /* the file (CA7C's func_8001D5E4), below 0 if none */
    s32 unk4; /* its size */
    s32 unk8; /* where the next read starts */
    s32 unkC; /* the speech it reads (func_80029C34), -1: the music, -2: neither */
    UnkStruct_80028918 *unk10; /* the buffers to read into, */
    UnkStruct_80028918 *unk14; /* those read, */
    UnkStruct_80028918 *unk18; /* and those with chunks in use */
    s32 unk1C; /* STREAM_SIZE */
    u8 unk20;  /* 1: nothing is read */
    UnkStruct_80028BCC unk24;
    UnkStruct_800194DC *unk2C; /* the pool of unk30's */
    UnkStruct_80028DC0 *unk30; /* the files that have come */
    u8 unk34[8];
    u8 unk3C;
    u16 unk3E; /* how many buffers func_8002902C went through */
    u16 unk40; /* and how many there are to the mission's end: 0xFFFF until the CTRL chunk */
    s32 unk44; /* the CTRL chunk's three */
    s32 unk48; /* where the music starts, from unk4C */
    s32 unk4C; /* where the mission's own files end */
} UnkStruct_800A0B70;
SIZE_CHECK(UnkStruct_800A0B70, 0x50);

/* What is to be said (func_800298EC, func_80029A60): a ring. */
typedef struct UnkStruct_800A0BC0 {
    s16 unk0; /* how many */
    s16 unk2; /* the first */
    struct UnkStruct_800A0BC0_4 {
        s16 unk0; /* its number */
        s8 unk2;  /* 1: unk4 says it */
        UnkStruct_8002AD58 *unk4;
    } unk4[8];
    u8 unk44[0xC];
} UnkStruct_800A0BC0;
SIZE_CHECK(UnkStruct_800A0BC0, 0x50);

/* The speech's chunks. */
typedef struct UnkStruct_800A0C30 {
    UnkStruct_80029650 *unk0[2];
    UnkStruct_80029650 *unk8[2]; /* its pictures (CANM) */
    u8 unk10; /* how many of unk0 */
    u8 unk11; /* and of unk8 */
    u8 unk12; /* how many pictures there are */
    u8 unk13; /* the one shown, 0xFF: none */
    s32 unk14; /* its size, each VAGB chunk's rounded up to 0x40 */
    u8 unk18[8];
} UnkStruct_800A0C30;
SIZE_CHECK(UnkStruct_800A0C30, 0x20);

/* Where a speech is: the tTOS chunk's entries. */
typedef struct UnkStruct_80029E20 {
    s32 unk0;
    s32 unk4; /* from unk4C of D_800A0B70 */
    s32 unk8;
} UnkStruct_80029E20;
SIZE_CHECK(UnkStruct_80029E20, 0xC);

static u8 D_8009F308 = 0;

static UnkStruct_80029E20 *D_8009F698;
static u8 D_8009F69C;
static s32 D_8009F6A0;
static s32 D_8009F6A4;
static volatile u8 D_8009F6A8; /* 1 while a buffer is being read */
static UnkStruct_80028918 *volatile D_8009F6AC; /* that one */
static volatile s32 D_8009F6B0;
static volatile s32 D_8009F6B4;
static u8 D_8009F6B8; /* the speech's flags: 1 a VAGB has come, 2 a CANM, 4 all of it, 8 it is over,
                         0x10 and 0x20 it plays and shows, 0x40 it is being read */
static s32 D_8009F6BC; /* its number, -1 for none */
static u8 D_8009F6C0;
static s32 D_8009F6C4; /* when it is given up (D_8009FA2C), 0: never */
static s32 D_8009F6C8; /* when its pictures started (D_8009FAA4) */
static s32 D_8009F6CC;
static s32 D_8009F6D0;
static volatile s32 D_8009F6D4;
static volatile s32 D_8009F6D8;
static s32 D_8009F6DC; /* the music: 0 none, 1 it plays, 2 it waits for the speech, 3 and 4 it starts */
static u32 D_8009F6E0;
static u32 D_8009F6E4;
static s32 D_8009F6E8;

s32 D_8009F9B0;
UnkStruct_80028918 *D_8009FA48;

static UnkStruct_800A0B70 D_800A0B70;
static UnkStruct_800A0BC0 D_800A0BC0;
static UnkStruct_80028918 *D_800A0C10[STREAM_BUFFERS]; /* the buffers read */
static UnkStruct_80028918 *D_800A0C20[STREAM_BUFFERS]; /* and to read into */
static UnkStruct_800A0C30 D_800A0C30;
static UnkStruct_80029650 *D_800A0C50[4]; /* the music's chunks to play */
static UnkStruct_80029650 *D_800A0C60[4]; /* and to give back */

void func_80028AB4(void);

/* A buffer to the end of those to read into. */
void func_800288BC(UnkStruct_80028918 *buf) {
    UnkStruct_80028918 *last;

    buf->unkC = 0;
    if (D_800A0B70.unk10 == NULL) {
        D_800A0B70.unk10 = buf;
        return;
    }
    last = D_800A0B70.unk10;
    while (last->unk0 != NULL) {
        last = last->unk0;
    }
    last->unk0 = buf;
}

/* A buffer has been read (CA7C's func_8001DB60 calls it): `size` bytes,
   err 0 if it went well. */
void func_80028918(s32 size, s32 err) {
    UnkStruct_800A0B70 *stream = &D_800A0B70;
    u8 given;

    if (stream->unk0 < 0) {
        D_8009F6A8 = 0;
        return;
    }
    if (size != stream->unk1C) {
        err = 5;
    }
    if (stream->unk8 != D_8009F6AC->unk4) {
        err = 0xDEAD;
    } else if (size + stream->unk8 == stream->unk4) {
        err = 0;
        stream->unk20 = 1;
        D_8009F6E8 = 0;
    }
    if (err == 0) {
        stream->unk8 += size;
        if (D_8009F6E8 != 0 && stream->unk8 == stream->unk4C) {
            D_8009F6E8 = 0;
            stream->unk20 = 1;
        }
        given = 0;
        if (D_8009F6AC->unk10.unk1 == TAG_SWVR && stream->unkC != -1) {
            if (stream->unk3C) {
                stream->unk20 = 1;
                given = 1;
                func_800288BC(D_8009F6AC);
            } else {
                stream->unk3C = 1;
            }
        }
        if (!given) {
            D_800A0C10[D_8009F6B0] = D_8009F6AC;
            D_8009F6B0++;
            if (D_8009F6B0 == STREAM_BUFFERS) {
                D_8009F6B0 = 0;
            }
        }
    } else {
        func_800288BC(D_8009F6AC);
    }
    D_8009F6AC = NULL;
    D_8009F6A8 = 0;
    if (!stream->unk20) {
        func_80028AB4();
    }
}

/* The next buffer is read, if there is one. */
void func_80028AB4(void) {
    UnkStruct_800A0B70 *stream = &D_800A0B70;
    UnkStruct_80028918 *buf;

    buf = D_800A0C20[D_8009F6B4];
    if (buf != NULL && !stream->unk20 && stream->unk0 >= 0) {
        D_800A0C20[D_8009F6B4] = NULL;
        D_8009F6B4++;
        if (D_8009F6B4 == STREAM_BUFFERS) {
            D_8009F6B4 = 0;
        }
        D_8009F6AC = buf;
        D_8009F6AC->unk4 = stream->unk8;
        D_8009F6A8 = 1;
        func_8001D6D0(stream->unk0, stream->unk8, 0);
        func_8001DB60(stream->unk0, buf->unk10.unk0, stream->unk1C, func_80028918);
    }
}

void func_80028BA0(u32 *dst, u32 *src, u32 size) {
    u32 n;

    for (n = size >> 2; n != 0; n--) {
        *dst++ = *src++;
    }
}

/* A file's header has come (`header`: the chunk, which has the entry from
   its unk14 on): its block, if its first text lets it. */
#ifdef TARGET_PC
/* A SHDR chunk: an UnkStruct_80019C38 from its unk14 on, as the PlayStation
   lays it out. */
typedef struct ShdrChunk {
    s32 unk0[5];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u32 unk20;
    s32 unk24[3];
    s32 unk30;
    s32 unk34;
    u8 unk38[4];
} ShdrChunk;
#else
#define ShdrChunk UnkStruct_80019C38
#endif

#ifdef TARGET_PC
/* Zeros after each file's data: some readers go past its end, where the
   original has the heap's next block, and use nothing of it: a picture's
   (78EC8's func_80089BBC, two halfwords), a record's last fields when the
   file leaves them out (30BD0's func_80042504). */
#define FILE_SLACK 0x40
#endif

s32 func_80028BCC(UnkStruct_80028BCC *file, ShdrChunk *header) {
    u8 *first;
    u8 *text;
    s32 size;
    s32 total;
#ifdef TARGET_PC
    s32 psx;
#endif
    u8 wanted;
    UnkStruct_80019C38 *entry;

    if (header->unk18 == FILE_CSAC) {
        size = ((header->unk30 + header->unk34 + 3) & ~3) + 8;
        wanted = 1;
    } else {
        size = 0;
        first = header->unk38;
        text = first + header->unk30;
        wanted = func_80069D68(first, 0, -1, NULL);
        if (wanted) {
            func_80069D68(text, 0, -1, NULL);
        }
    }
    if (wanted) {
        if (header->unk18 == FILE_CBMP) {
            header->unk14 = 1;
        }
        if (header->unk18 == FILE_CPYR) {
            header->unk14 = 1;
        }
        if (header->unk18 == FILE_CACT) {
            header->unk14 = 3;
        }
#ifdef TARGET_PC
        /* (room for the pointers' size, the texts' word more than 8 apart) */
        psx = size + header->unk20 + 0x30;
        total = header->unk20 + sizeof(UnkStruct_80019C38) + FILE_SLACK;
        size = (size + 7) & ~7;
#else
        total = header->unk20 + 0x30;
#endif
        entry = ALLOC_SIZES(size + total, psx, header->unk14);
        file->unk0 = entry;
        file->unk4 = 0;
#ifdef TARGET_PC
        entry->unk14 = header->unk14;
        entry->unk18 = header->unk18;
        entry->unk1C = header->unk1C;
        entry->unk20 = header->unk20;
        /* (offsets, until 14FA8's func_80024EC8 makes them pointers) */
        entry->unk24 = (u8 *) (uintptr_t) (u32) header->unk24[0];
        entry->unk28 = (u8 *) (uintptr_t) (u32) header->unk24[1];
        entry->unk2C = (u8 *) (uintptr_t) (u32) header->unk24[2];
        entry->host = NULL;
        if (size != 0) {
            entry->unk30 = header->unk30;
            entry->unk34 = header->unk34;
            memcpy(entry->unk38, header->unk38, header->unk30 + header->unk34);
        }
        entry->unk0 = (UnkStruct_80019CA0 *) ((u8 *) entry + (size + sizeof(UnkStruct_80019C38)));
#else
        func_80028BA0((u32 *) &entry->unk14, (u32 *) &header->unk14, size + 0x1C);
        entry->unk0 = (UnkStruct_80019CA0 *) ((u8 *) entry + (size + 0x30));
#endif
        entry->unk4.unk1 = NULL;
        entry->unk8 = NULL;
        entry->unkC = NULL;
        entry->unk10 = NULL;
    }
    return 0;
}

/* The first buffer read is done with: to read into again, or until its
   chunks in use are given back. */
void func_80028D28(void) {
    UnkStruct_80028918 *buf;
    UnkStruct_80028918 *last;

    buf = D_800A0B70.unk14;
    D_800A0B70.unk14 = buf->unk0;
    buf->unk0 = NULL;
    buf->unk8 = 0;
    if (buf->unkC > 0) {
        if (D_800A0B70.unk18 == NULL) {
            D_800A0B70.unk18 = buf;
        } else {
            last = D_800A0B70.unk18;
            while (last->unk0 != NULL) {
                last = last->unk0;
            }
            last->unk0 = buf;
        }
    } else {
        func_800288BC(buf);
    }
}

void func_80028DC0(UnkStruct_80019C38 *entry) {
    UnkStruct_80028DC0 *file;
    UnkStruct_80028DC0 *last;

    file = func_800195A4(D_800A0B70.unk2C);
    if (file != NULL) {
        file->unk0 = NULL;
        file->unk4 = entry;
        if (D_800A0B70.unk30 == NULL) {
            D_800A0B70.unk30 = file;
        } else {
            last = D_800A0B70.unk30;
            while (last->unk0 != NULL) {
                last = last->unk0;
            }
            last->unk0 = file;
        }
    }
}

/* The buffers free are given to be read into and, if `all`, those read
   taken: the first of them. */
UnkStruct_80028918 *func_80028E58(u8 all) {
    UnkStruct_800A0B70 *stream = &D_800A0B70;
    UnkStruct_80028918 *buf;
    UnkStruct_80028918 *last;

    if (!stream->unk20) {
        while ((buf = stream->unk10) != NULL) {
            stream->unk10 = buf->unk0;
            buf->unk0 = NULL;
            D_800A0C20[D_8009F6A4] = buf;
            D_8009F6A4++;
            if (D_8009F6A4 == STREAM_BUFFERS) {
                D_8009F6A4 = 0;
            }
        }
        if (D_800A0C20[D_8009F6B4] != NULL && !D_8009F6A8) {
            func_80028AB4();
        }
    }
    if (all) {
        while ((buf = D_800A0C10[D_8009F6A0]) != NULL) {
            D_800A0C10[D_8009F6A0++] = NULL;
            if (D_8009F6A0 == STREAM_BUFFERS) {
                D_8009F6A0 = 0;
            }
            buf->unk0 = NULL;
            last = stream->unk14;
            if (last == NULL) {
                stream->unk14 = buf;
            } else {
                while (last->unk0 != NULL) {
                    last = last->unk0;
                }
                last->unk0 = buf;
            }
        }
    }
    return stream->unk14;
}

/* How much of the mission has come, of 0x400 (14FA8's func_80025690). */
s32 func_80028FD4(void) {
    if (D_800A0B70.unk40 == 0) {
        return 0;
    }
    return (D_800A0B70.unk3E << 10) / D_800A0B70.unk40;
}

/* The chunks of the buffers read. */
void func_8002902C(void) {
    UnkStruct_800A0B70 *stream;
    UnkStruct_80028918 *buf;
    UnkStruct_80028918 copy;
    UnkStruct_80029650 *chunk;
    UnkStruct_80028BCC *file;
    s32 size;
    UnkStruct_80029650 *music;

    if (func_80028E58(1) == NULL) {
        return;
    }
    stream = &D_800A0B70;
    while ((buf = stream->unk14) != NULL) {
        stream->unk3E++;
        copy = *buf;
        while (buf->unk8 < stream->unk1C) {
            chunk = (UnkStruct_80029650 *) ((u8 *) &buf->unk10 + buf->unk8);
            size = chunk->unk4;
            switch (chunk->unk0.unk0) {
            case TAG_SHOC:
                if (chunk->unk8.shoc.unk8 == TAG_SHDR) {
                    if (func_80028BCC(&stream->unk24, (ShdrChunk *) chunk) != 0) {
                        return;
                    }
                } else if (chunk->unk8.shoc.unk8 == TAG_SDAT) {
                    size -= 0x14;
                    buf->unk8 += 0x14;
                    file = &stream->unk24;
                    if (stream->unk24.unk0 != NULL) {
                        func_80028BA0((u32 *) ((u8 *) file->unk0->unk0 + file->unk4), (u32 *) chunk->unk8.shoc.unkC,
                                      size);
                        file->unk4 += size;
                        if (file->unk4 == stream->unk24.unk0->unk20) {
                            func_80028DC0(stream->unk24.unk0);
                            stream->unk24.unk0 = NULL;
                        }
                    }
                }
                break;
            case TAG_CTRL:
                if (stream->unk40 == 0xFFFF) {
                    stream->unk40 = chunk->unk8.ctrl.unkC / STREAM_SIZE;
                    stream->unk44 = chunk->unk8.ctrl.unk4;
                    stream->unk48 = chunk->unk8.ctrl.unk8;
                    stream->unk4C = chunk->unk8.ctrl.unkC;
                }
                break;
            case TAG_VAGM:
                if (D_8009F6DC != 0 && D_8009F6DC != 2) {
                    music = chunk;
                    if (D_800A0C50[D_8009F6D4] == NULL) {
                        D_800A0C50[D_8009F6D4] = chunk;
                        D_8009F6D4++;
                        if (D_8009F6D4 >= 4) {
                            D_8009F6D4 = 0;
                        }
                        buf->unkC++;
                        SET_CHUNK_BUFFER(chunk, buf);
                        if (D_8009F6DC == 3) {
                            D_8009F6E0++;
                            if (D_8009F6E0 >= 2) {
                                if (func_800244A4() == NULL) {
                                    func_8002A544();
                                } else {
                                    D_8009F6DC = 1;
                                }
                            }
                        } else {
                            D_8009F6DC = 1;
                        }
                        if (D_8009F6DC != 0 && music->unk8.vag.unkE + 1 == music->unk8.vag.unkC && stream->unk20 == 1) {
                            stream->unk20 = 0;
                            stream->unk8 = stream->unk4C + stream->unk48;
                        }
                    }
                }
                break;
            case TAG_VAGB:
                D_8009F6B8 |= 1;
                if (func_80023CA4(chunk->unk8.vag.unk10, size - 0x18, chunk->unk8.vag.unkE)) {
                    if (chunk->unk8.vag.unkE == 1) {
                        D_800A0C30.unk14 = 0;
                    }
                    D_800A0C30.unk14 += (size + 0x27) >> 6 << 6;
                    if (chunk->unk8.vag.unkE == chunk->unk8.vag.unkC) {
                        D_8009F6C4 = 0;
                        D_8009F6B8 |= 4;
                        D_8009F6B8 &= ~0x40;
                        if (D_8009F6C0) {
                            D_8009F6B8 |= 8;
                            D_8009F6C0 = 0;
                        }
                        if (D_8009FA24 == 0) {
                            stream->unk20 = 1;
                            func_8002A16C(1);
                        }
                    }
                }
                break;
            case TAG_CANM:
                if (D_800A0C30.unk11 < 2) {
                    buf->unkC++;
                    SET_CHUNK_BUFFER(chunk, buf);
                    D_800A0C30.unk8[D_800A0C30.unk11++] = chunk;
                    D_8009F6B8 |= 2;
                    if (D_800A0C30.unk11 == 1) {
                        D_800A0C30.unk12 = 0;
                    }
                    D_800A0C30.unk12 += chunk->unk8.canm.unkE;
                }
                break;
            case TAG_FILL:
                buf->unk8 = stream->unk1C;
                continue;
            case TAG_SWVR:
            default:
                break;
            }
            buf->unk8 += size;
        }
        func_80028D28();
        func_80028E58(0);
    }
}

/* The speech's chunks are given back. */
void func_80029520(void) {
    u32 i;

    for (i = 0; i < D_800A0C30.unk10; i++) {
        func_80029650(D_800A0C30.unk0[i]);
    }
    D_800A0C30.unk10 = 0;
    for (i = 0; i < D_800A0C30.unk11; i++) {
        func_80029650(D_800A0C30.unk8[i]);
    }
    D_800A0C30.unk11 = 0;
    D_800A0C30.unk12 = 0;
    D_800A0C30.unk13 = 0xFF;
}

/* The next file that has come, NULL if there is none; arg0: the buffers
   read are gone through first. */
UnkStruct_80019C38 *func_800295E8(u8 arg0) {
    UnkStruct_80028DC0 *file;
    UnkStruct_80019C38 *entry;
    UnkStruct_80019C38 *result;

    if (arg0) {
        func_8002902C();
    }
    file = D_800A0B70.unk30;
    if (file != NULL) {
        entry = file->unk4;
        D_800A0B70.unk30 = file->unk0;
        func_800195D0(D_800A0B70.unk2C, file);
        result = entry;
    } else {
        result = NULL;
    }
    return result;
}

/* A chunk in use is given back: its buffer too, with its last. */
void func_80029650(UnkStruct_80029650 *arg0) {
    UnkStruct_800A0B70 *stream = &D_800A0B70;
    UnkStruct_80028918 *buf;
    UnkStruct_80028918 *next;

    CHUNK_BUFFER(arg0)->unkC--;
    buf = stream->unk18;
    if (buf != NULL) {
        while (buf->unk0 != NULL) {
            next = buf->unk0;
            if (next->unkC == 0) {
                buf->unk0 = next->unk0;
                next->unk0 = NULL;
                func_800288BC(next);
            } else {
                buf = next;
            }
        }
        next = stream->unk18;
        if (next->unkC == 0) {
            stream->unk18 = next->unk0;
            next->unk0 = NULL;
            func_800288BC(next);
        }
    }
}

void func_80029720(void) {
    D_8009F6B8 &= ~0x10;
    if (!(D_8009F6B8 & 0x20)) {
        D_8009F6B8 |= 8;
    }
}

/* The speech plays once it has come: its number into *arg0; 1 while its
   pictures are shown. */
s32 func_80029748(s32 *arg0) {
    s32 n;
    UnkStruct_800A0C30 *speech;
    s32 first;
    UnkStruct_80029650 **chunk;

    *arg0 = D_8009F6BC;
    if (D_8009F6B8 & 4) {
        if (D_8009F6B8 & 8) {
            return 0;
        }
        if (!(D_8009F6B8 & 0x30)) {
            D_8009F6B8 |= 0x30;
            func_80024064(D_8009F6BC, D_800A0C30.unk14, 0);
            func_80023F08();
            if (D_8009F6B8 & 2) {
                D_8009F6C8 = D_8009FAA4 - 30;
            } else {
                D_8009F6B8 &= ~0x20;
            }
        }
        if (D_8009F6B8 & 2) {
            speech = &D_800A0C30;
            n = (D_8009FAA4 - D_8009F6C8) / 30 - 1;
            if (n >= speech->unk12) {
                D_8009F6B8 &= ~0x20;
                if (!(D_8009F6B8 & 0x10)) {
                    D_8009F6B8 |= 8;
                }
                return 0;
            }
            if (n != speech->unk13) {
                speech->unk13 = n;
                chunk = speech->unk8;
                first = (*chunk)->unk8.canm.unkE;
                while (n >= first) {
                    n -= (*chunk)->unk8.canm.unkE;
                    chunk++;
                }
                func_8001BBEC(NULL, (UnkStruct_800861E4 *) &(*chunk)->unk8.canm.unk20[(*chunk)->unk8.canm.unk12 * n], 0x3C0, 0x1CC, 0);
            }
            return 1;
        }
    }
    return 0;
}

/* A speech after those that wait. */
void func_800298EC(s32 id) {
    s32 i;

    if ((u32) D_8009FA00 < 5 && func_800452C8() != 0 && D_800A0BC0.unk0 < 8) {
        i = (D_800A0BC0.unk2 + D_800A0BC0.unk0) & 7;
        D_800A0BC0.unk4[i].unk0 = id;
        D_800A0BC0.unk4[i].unk2 = 0;
        D_800A0BC0.unk0++;
    }
}

/* A speech before those that wait, and before the one that plays. */
void func_80029974(s32 id) {
    s32 i;

    if ((u32) D_8009FA00 < 5 && func_800452C8() != 0) {
        if (D_800A0BC0.unk0 <= 0 && !(D_8009F6B8 & 0x70)) {
            func_800298EC(id);
        } else {
            if (D_8009F6B8 & 0x40) {
                D_8009F6C0 = 1;
            } else {
                func_80029DD8();
            }
            i = D_800A0BC0.unk2 - 1;
            if (i < 0) {
                i = 7;
            }
            D_800A0BC0.unk4[i].unk0 = id;
            D_800A0BC0.unk4[i].unk2 = 0;
            D_800A0BC0.unk2 = i;
            if (D_800A0BC0.unk0 < 8) {
                D_800A0BC0.unk0++;
            }
        }
    }
}

/* The actor says it: 1 if it will (now: before all others). */
s32 func_80029A60(s32 id, UnkStruct_8002AD58 *actor, u8 now) {
    s32 i;

    if (!now) {
        if (D_800A0BC0.unk0 > 0) {
            return 0;
        }
        if (D_8009F6B8 & 0x70) {
            return 0;
        }
    }
    if ((u32) D_8009FA00 >= 5) {
        return 0;
    }
    if (!now || D_800A0BC0.unk0 <= 0) {
        func_80041DC4(actor, id);
        i = (D_800A0BC0.unk2 + D_800A0BC0.unk0) & 7;
        D_800A0BC0.unk4[i].unk0 = id;
        D_800A0BC0.unk4[i].unk2 = 1;
        D_800A0BC0.unk4[i].unk4 = actor;
        D_800A0BC0.unk0++;
    } else {
        func_80029DD8();
        func_80041DC4(actor, id);
        i = D_800A0BC0.unk2 - 1;
        if (i < 0) {
            i = 7;
        }
        D_800A0BC0.unk4[i].unk0 = id;
        D_800A0BC0.unk4[i].unk2 = 1;
        D_800A0BC0.unk4[i].unk4 = actor;
        D_800A0BC0.unk2 = i;
        if (D_800A0BC0.unk0 < 8) {
            D_800A0BC0.unk0++;
        }
    }
    return 1;
}

u8 func_80029BC0(void) {
    return func_80045028(D_8009F6BC);
}

/* Whether the music has enough to go on while a speech is read. */
s32 func_80029BE4(void) {
    if (D_8009F6DC == 3 || D_8009F6DC == 4) {
        return 0;
    }
    if (D_8009F6DC == 0) {
        return 1;
    }
    return (u32) func_8002443C() >= 0x227;
}

/* The first speech that waits is read. */
void func_80029C34(void) {
    UnkStruct_800A0B70 *stream = &D_800A0B70;
    s32 id;
    s32 first;

    if (D_800A0BC0.unk0 > 0 && !(D_8009F6B8 & 0x70)) {
        first = D_800A0BC0.unk2;
        id = D_800A0BC0.unk4[first].unk0;
        if (D_800A0BC0.unk4[first].unk2) {
            func_80044FF8(id, D_800A0BC0.unk4[first].unk4);
        } else {
            func_80044FF8(-1, NULL);
        }
        if (id == D_8009F6BC) {
            D_8009F6B8 &= ~8;
        } else {
            if (D_8009F6DC == 3) {
                return;
            }
            if ((u8) func_80029BE4() != 1) {
                return;
            }
            if (D_8009F6DC != 2 && D_8009F6DC != 0) {
                D_800A0B70.unk20 = 1;
                func_8002A49C();
                func_8002A408();
                D_8009F6DC = 2;
            }
            D_8009F6BC = id;
            D_8009F6B8 = 0x40;
            D_8009F6C0 = 0;
            D_8009F6C4 = D_8009FA2C + 3000;
            func_80029520();
        }
        D_8009F69C = 0;
        D_800A0BC0.unk2 = (D_800A0BC0.unk2 + 1) & 7;
        D_800A0BC0.unk0--;
        if (D_8009F6B8 == 0x40) {
            stream->unk3C = 0;
            stream->unk20 = 0;
            stream->unkC = id;
            stream->unk8 = stream->unk4C + D_8009F698[id].unk4;
        }
    }
}

/* The speech stops. */
void func_80029DD8(void) {
    if (!D_8009F69C) {
        D_8009F69C = 1;
        func_80023E84();
        D_8009F6C4 = 0;
        D_8009F6C0 = 0;
        D_8009F6B8 &= ~0x20;
        D_8009F6B8 |= 8;
    }
}

/* The loader of the files tagged "Ctos": where each speech is. */
void func_80029E20(UnkStruct_80019C38 *entry) {
    func_80019A74(entry);
    D_8009F698 = (UnkStruct_80029E20 *) func_80019C38(entry->unk0, entry->unk20, 0x74544F53 /* "tTOS" */, entry->unk1C);
}

#ifdef TARGET_PC
/* (port_fast_loads) What is being read, as far as the buffers go. */
void port_stream_fill(void) {
    while (D_8009F6A8) {
        port_idle_disc();
    }
}
#endif

/* The mission's files have all come: their pool goes. */
void func_80029E64(void) {
    if (D_800A0B70.unk2C != NULL && D_8009F6E8 == 0) {
        func_80019584(D_800A0B70.unk2C);
        D_800A0B70.unk2C = NULL;
    }
}

/* The stream stops. */
void func_80029EB8(void) {
    s32 file;

    file = D_800A0B70.unk0;
    D_800A0B70.unk0 = -1;
    func_80029DD8();
    func_80029520();
    D_800A0B70.unk4 = 0;
    D_800A0B70.unk8 = 0;
    D_800A0B70.unk44 = 0;
    D_800A0B70.unk48 = 0;
    D_800A0B70.unk4C = 0;
    if (D_800A0B70.unk2C != NULL) {
        func_80019584(D_800A0B70.unk2C);
        D_800A0B70.unk2C = NULL;
    }
    if (file != -1) {
        while (D_8009F6A8) {
            port_idle_disc();
        }
        func_8001D3A8(file);
    }
}

/* The stream of the mission file `name` starts. */
void func_80029F50(char *name) {
    UnkStruct_800A0B70 *stream;
    UnkStruct_80028918 *buf;
    UnkStruct_80028918 *last;
    s32 size;
    s32 i;
    s32 n;
    s32 step;

    D_800A0C30.unk10 = 0;
    D_800A0C30.unk11 = 0;
    D_800A0C30.unk12 = 0;
    D_800A0C30.unk13 = 0xFF;
    D_8009F6A8 = 0;
    D_8009F6AC = NULL;
    D_8009F6B0 = 0;
    D_8009F6B4 = 0;
    D_8009F9B0 = 0;
    D_8009F6B8 = 0;
    D_8009F6BC = -1;
    D_8009F6C0 = 0;
    D_8009F6C4 = 0;
    D_8009F69C = 0;
    D_8009F698 = NULL;
    D_8009F6A0 = 0;
    D_8009F6A4 = D_8009F6B4;
    for (i = 0; i < STREAM_BUFFERS; i++) {
        D_800A0C10[i] = NULL;
        D_800A0C20[i] = NULL;
    }
    step = sizeof(UnkStruct_80028918) + STREAM_SIZE;
    D_800A0B70.unk2C = NULL;
#ifdef TARGET_PC
    /* 74FE0's func_80087EA0 has its small movies' reader here too, which fits
       the original's to 80 bytes: more, for a 64-bit host's pointers in it */
    buf = port_alloc(STREAM_BUFFERS * step + sizeof(UnkStruct_8009F970),
                     STREAM_BUFFERS * (PSX_SIZEOF(UnkStruct_80028918) + STREAM_SIZE), 2);
#else
    buf = func_80017EBC(STREAM_BUFFERS * step, 2);
#endif
    last = NULL;
    D_8009FA48 = buf;
    for (n = STREAM_BUFFERS; n != 0; n--) {
        buf->unk0 = last;
        buf->unk8 = 0;
        buf->unkC = 0;
        last = buf;
        buf = (UnkStruct_80028918 *) ((u8 *) buf + step);
    }
    stream = &D_800A0B70;
    stream->unk10 = last;
    stream->unk14 = NULL;
    stream->unk18 = NULL;
    stream->unk1C = STREAM_SIZE;
    stream->unk8 = 0;
    stream->unk24.unk0 = NULL;
    stream->unk20 = 0;
    stream->unk30 = NULL;
    stream->unk3C = 1;
    stream->unk3E = 0;
    stream->unk40 = 0xFFFF;
    stream->unk44 = 0;
    stream->unk48 = 0;
    stream->unk4C = 0;
    stream->unkC = -2;
    stream->unk2C = ALLOC_POOL(0x280, UnkStruct_80028DC0, 1);
    stream->unk0 = func_8001D5E4(name, D_8009F238);
    size = -9;
    if ((u32) stream->unk0 < 4 && D_800A6D78[stream->unk0].unk0 != 0) {
        size = D_800A6D78[stream->unk0].unk8;
    }
    stream->unk4 = size;
    D_800A0BC0.unk0 = 0;
    D_800A0BC0.unk2 = 0;
    for (i = 0; i < 4; i++) {
        D_800A0C50[i] = NULL;
        D_800A0C60[i] = NULL;
    }
    D_8009F6CC = 0;
    D_8009F6D0 = 0;
    D_8009F6D4 = 0;
    D_8009F6D8 = 0;
    D_8009F6DC = 0;
    D_8009F6E4 = 0;
    D_8009F6E8 = 1;
}

/* The music starts, or goes on (arg0: if its volume isn't 0). */
void func_8002A16C(u8 arg0) {
    UnkStruct_800A0B70 *stream;
    s32 volume;

    if (arg0) {
        volume = port_match_shared(func_80045288());
    } else {
        volume = 1;
    }
    stream = &D_800A0B70;
    if (stream->unk44 != 0 && volume > 0 && stream->unk20 && !(D_8009F6B8 & 0x40)) {
        if (D_8009F6DC == 0) {
            D_8009F6DC = 3;
            D_8009F6E0 = 0;
        } else {
            D_8009F6DC = 4;
        }
        stream->unkC = -1;
        stream->unk20 = 0;
        stream->unk8 = stream->unk4C + stream->unk48 + D_8009F6E4 * STREAM_SIZE;
    }
}

/* The music's stream has timed out (119FC's func_80022A50). */
void func_8002A23C(UnkStruct_800A0968 *stream) {
    if (D_8009F6DC != 0) {
        func_80024630(0);
        func_8002A16C(1);
    }
}

void func_8002A26C(void) {
    func_8002A408();
    if (D_8009F6C4 != 0 && D_8009F6C4 < D_8009FA2C) {
        D_8009F6C4 = 0;
        func_80029DD8();
        if (D_8009F6B8 & 0x40) {
            D_8009F6B8 = 0;
            D_8009F6BC = -1;
        }
        if (D_8009FA24 == 0 && (D_8009F6DC == 2 || D_8009F6DC == 0)) {
            D_800A0B70.unk20 = 1;
            func_8002A16C(1);
        }
    }
}

/* A chunk of the music has been played: func_8002A408 gives it back. */
void func_8002A31C(UnkStruct_80029650 *arg0, s32 arg1) {
    if (D_800A0C60[D_8009F6D8] != NULL) {
        func_80029650(arg0);
    } else {
        D_800A0C60[D_8009F6D8] = arg0;
        D_8009F6D8++;
        if (D_8009F6D8 >= 4) {
            D_8009F6D8 = 0;
        }
    }
}

/* The next chunk of the music to play, NULL if there is none. */
UnkStruct_80029650 *func_8002A398(void) {
    UnkStruct_80029650 *chunk;

    chunk = NULL;
    if (D_8009F308 != 1) {
        chunk = D_800A0C50[D_8009F6CC];
        if (chunk != NULL) {
            D_8009F6E4 = chunk->unk8.vag.unkE + 1;
            if (D_8009F6E4 >= chunk->unk8.vag.unkC) {
                D_8009F6E4 = 0;
            }
            D_800A0C50[D_8009F6CC++] = NULL;
            if (D_8009F6CC >= 4) {
                D_8009F6CC = 0;
            }
        }
    }
    return chunk;
}

void func_8002A408(void) {
    UnkStruct_80029650 *chunk;

    while ((chunk = D_800A0C60[D_8009F6D0]) != NULL) {
        func_80029650(chunk);
        D_800A0C60[D_8009F6D0] = NULL;
        D_8009F6D0++;
        if (D_8009F6D0 >= 4) {
            D_8009F6D0 = 0;
        }
    }
}

/* The music's chunks to play are given back. */
void func_8002A49C(void) {
    UnkStruct_80029650 *chunk;

    if (D_8009F6DC != 0) {
        D_8009F308 = 1;
        while ((chunk = D_800A0C50[D_8009F6CC]) != NULL) {
            func_8002A31C(chunk, 0);
            D_800A0C50[D_8009F6CC] = NULL;
            D_8009F6CC++;
            if (D_8009F6CC >= 4) {
                D_8009F6CC = 0;
            }
        }
        D_8009F308 = 0;
    }
}

/* The music stops. */
void func_8002A544(void) {
    if (D_8009F6DC != 0) {
        if (!(D_8009F6B8 & 0x40)) {
            D_800A0B70.unk20 = 1;
        }
        func_8002A49C();
        D_8009F6DC = 0;
    }
}

u8 func_8002A58C(void) {
    return D_8009F6DC != 0;
}
