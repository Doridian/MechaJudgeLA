#include "common.h"
#include "psyq/libgte.h"
#include "A16C.h"
#include "4214.h"
#include "EB18.h"
#include "text0.h"

/* func_80019A74's list: its first and last entry. */
static UnkStruct_80019C38 *D_8009F5B8;
static UnkStruct_80019C38 *D_8009F5BC;

#if VERSION_US
UnkStruct_8001996C *func_8001996C(UnkStruct_80019CA0 *chunks, s32 size) {
#else
/* eu's and de's take the pixels' depth (PDAT 8, PIX4 4, PX16 16) and a
   LkUp chunk's data as well. */
UnkStruct_8001996C *func_8001996C(UnkStruct_80019CA0 *chunks, s32 size, s32 *depth, u8 **lkup) {
#endif
    UnkStruct_8001996C *ccb;
#ifdef TARGET_PC
    static UnkStruct_8001996C host_ccb;
#endif
    u8 *pix;
    u8 *plut;
    UnkStruct_80019CA0 *p;
    UnkStruct_80019CA0 *chunk;
    u8 *data;

    ccb = NULL;
    pix = NULL;
    plut = NULL;
    p = chunks;
#if !VERSION_US
    *depth = 0;
    *lkup = NULL;
#endif
    do {
        chunk = p;
        /* these chunks' data starts at the third word: PDAT, PIX4 (and
           eu's and de's PX16, LkUp) */
        data = (u8 *) &p->unk8;
        switch (p->unk0) {
            case TAG_CCB:
#ifdef TARGET_PC
                /* (the file has 4 bytes for each pointer; only they are read) */
                ccb = &host_ccb;
#else
                ccb = (UnkStruct_8001996C *) (p + 1);
#endif
                break;
            case TAG_PLUT:
                plut = (u8 *) (p + 1);
                break;
#if VERSION_US
            case TAG_PDAT:
            case TAG_PIX4:
                pix = data;
                break;
#else
            case TAG_PDAT:
                *depth = 8;
                pix = data;
                break;
            case TAG_PIX4:
                *depth = 4;
                pix = data;
                break;
            case TAG_PX16:
                *depth = 16;
                pix = data;
                break;
            case TAG_LKUP:
                *lkup = data;
                break;
#endif
        }
        p = (UnkStruct_80019CA0 *) ((u8 *) p + chunk->unk4);
    } while ((u8 *) p - (u8 *) chunks < size);
    ccb->unk28 = pix;
    ccb->unk2C = plut;
    return ccb;
}

u8 *func_80019A20(u32 tag, UnkStruct_80019CA0 *chunks, s32 size) {
    UnkStruct_80019CA0 *chunk;
    u8 *data;

    chunk = chunks;
    do {
        data = (u8 *) (chunk + 1);
        if (tag == chunk->unk0) {
            return data;
        }
        chunk = (UnkStruct_80019CA0 *) ((u8 *) chunk + chunk->unk4);
    } while ((u8 *) chunk - (u8 *) chunks < size);
    return NULL;
}

void func_80019A64(void) {
    D_8009F5B8 = NULL;
    D_8009F5BC = NULL;
}

void func_80019A74(UnkStruct_80019C38 *entry) {
    entry->unkC = NULL;
    entry->unk10 = NULL;
    if (D_8009F5BC != NULL) {
        entry->unk10 = D_8009F5BC;
        D_8009F5BC->unkC = entry;
        D_8009F5BC = entry;
    } else {
        D_8009F5BC = entry;
        D_8009F5B8 = entry;
    }
}

u8 func_80019AA8(UnkStruct_80019C38 *entry) {
    UnkStruct_80019C38 *node;

    for (node = D_8009F5B8; node != NULL; node = node->unkC) {
        if (node->unk18 == entry->unk18 && node->unk1C == entry->unk1C) {
            break;
        }
    }
    return node != NULL;
}

#ifdef TARGET_PC
typedef struct EntryBlock {
    struct EntryBlock *next;
    u64 data[1];
} EntryBlock;

void *port_entry_block(UnkStruct_80019C38 *entry, u32 size) {
    EntryBlock *block;

    size += sizeof(EntryBlock);
    block = port_alloc(size, 0, 2);
    block->next = entry->host;
    entry->host = block;
    return block->data;
}

void port_free_entry(UnkStruct_80019C38 *entry) {
    EntryBlock *block;

    while ((block = entry->host) != NULL) {
        entry->host = block->next;
        func_800181D4(block);
    }
    func_800181D4(entry);
}
#endif

void func_80019AF8(UnkStruct_80019C38 *entry) {
    if (entry->unk8 != NULL) {
        entry->unk8(entry);
    }
    if (entry->unk10 != NULL) {
        entry->unk10->unkC = entry->unkC;
    } else {
        D_8009F5B8 = entry->unkC;
        if (D_8009F5B8 != NULL) {
            D_8009F5B8->unk10 = NULL;
        }
    }
    if (entry->unkC != NULL) {
        entry->unkC->unk10 = entry->unk10;
    } else {
        D_8009F5BC = entry->unk10;
        if (D_8009F5BC != NULL) {
            D_8009F5BC->unkC = NULL;
        }
    }
    FREE_ENTRY(entry);
}

void func_80019BA4(void) {
    UnkStruct_80019C38 *node;
    UnkStruct_80019C38 *entry;

    node = D_8009F5B8;
    while (node != NULL) {
        entry = node;
        node = node->unkC;
        func_80019AF8(entry);
    }
    D_8009F5B8 = NULL;
    D_8009F5BC = NULL;
}

UnkStruct_80019C38 *func_80019BF0(s32 arg0, s32 arg1) {
    UnkStruct_80019C38 *node;

    for (node = D_8009F5B8; node != NULL; node = node->unkC) {
        if (node->unk18 == arg0 && node->unk1C == arg1) {
            return node;
        }
    }
    return NULL;
}

u8 *func_80019C38(UnkStruct_80019CA0 *chunks, u32 size, u32 tag, s32 arg3) {
    UnkStruct_80019CA0 *chunk;
    u8 found;

    if (arg3 == 0) {
        return NULL;
    }
    chunk = chunks;
    found = 0;
    while (!found && (u8 *) chunk - (u8 *) chunks < size) {
        if (!(found = chunk->unk8 == arg3 && chunk->unk0 == tag)) {
            chunk = (UnkStruct_80019CA0 *) ((u8 *) chunk + chunk->unk4);
        }
    }
    return (u8 *) (chunk + 1);
}

UnkStruct_80019CA0 *func_80019CA0(UnkStruct_80019CA0 *chunks, u32 size, u32 tag, s32 arg3) {
    UnkStruct_80019CA0 *chunk;
    UnkStruct_80019CA0 *last;
    u8 found;

    last = NULL;
    chunk = chunks;
    found = 0;
    while (!found && (u8 *) chunk - (u8 *) chunks < size) {
        last = chunk;
        if (!(found = chunk->unk8 == arg3 && last->unk0 == tag)) {
            chunk = (UnkStruct_80019CA0 *) ((u8 *) last + last->unk4);
        }
    }
    return last;
}

void func_80019D00(UnkStruct_80019C38 *entry) {
    UnkStruct_80019C38 *node;

    for (node = D_8009F5B8; node != NULL; node = node->unkC) {
        if (node->unk18 == entry->unk18 && node->unk1C == entry->unk1C) {
            break;
        }
    }
    func_800181D4(entry);
}

void func_80019D60(void) {
#if VERSION_US
    func_80010030(0xA0, 0x78, 0x200);
#else
    func_80010030(0xA0, 0x80, 0x200);
#endif
}

void func_80019D88(void) {
}

u8 func_80019D90(SVECTOR *arg0, s32 arg1) {
    s32 z;
    s32 limit;
    s32 x;
    s32 y;

    z = arg0->vz << 4;
    if (z <= 0x1000) {
        return 1;
    }
    if (D_8009FA0C == 1 || port_full) {
        limit = z + ((arg0->vz << 6) + (arg1 << 4) + ((arg1 + arg1 * 2) >> 2));
        x = arg0->vx << 8;
    } else {
        limit = z + ((arg0->vz << 6) + (arg1 << 5) + ((arg1 + arg1 * 2) >> 3));
        x = arg0->vx << 9;
    }
    if (x < 0) {
        x = -x;
    }
#ifdef TARGET_PC
    if (port_wide != 0) { /* (one player's view, wider) */
        x = x * 160 / (160 + port_wide);
    }
#endif
    if (limit < x) {
        return 0;
    }
    y = arg0->vy << 10;
#if !VERSION_US
    y -= y >> 4;
#endif
    if (y < 0) {
        y = -y;
    }
    z = (z << 4) - z + (arg1 << 6) + (((arg1 * 8 - arg1) * 16 - arg1) >> 6);
    return (z >= y) << 1;
}

s32 func_80019E70(SVECTOR *arg0, s32 arg1) {
    s32 z;
    s32 limit;
    s32 x;
    s32 y;

    z = arg0->vz << 4;
    if (z + arg1 < 0x406) {
        return 1;
    }
    if (D_8009FA0C == 1 || port_full) {
        limit = z + ((arg0->vz << 6) + (arg1 << 4) + ((arg1 + arg1 * 2) >> 2));
        x = arg0->vx << 8;
    } else {
        limit = z + ((arg0->vz << 6) + (arg1 << 5) + ((arg1 + arg1 * 2) >> 3));
        x = arg0->vx << 9;
    }
    if (x < 0) {
        x = -x;
    }
#ifdef TARGET_PC
    if (port_wide != 0) { /* (one player's view, wider) */
        x = x * 160 / (160 + port_wide);
    }
#endif
    if (limit < x) {
        return 0;
    }
    y = arg0->vy << 10;
#if !VERSION_US
    y -= y >> 4;
#endif
    if (y < 0) {
        y = -y;
    }
    z = (z << 4) - z + (arg1 << 6) + (((arg1 * 8 - arg1) * 16 - arg1) >> 6);
    return (z >= y) << 1;
}

/* |v|, roughly: the largest component plus a quarter of the other two. */
s32 func_80019F54(VECTOR *arg0) {
    s32 a;
    s32 b;
    s32 c;

    a = arg0->vx;
    if (a < 0) {
        a = -a;
    }
    b = arg0->vy;
    if (b < 0) {
        b = -b;
    }
    c = arg0->vz;
    if (c < 0) {
        c = -c;
    }
    if (a < b) {
        a ^= b;
        b ^= a;
        a ^= b;
    }
    if (a < c) {
        a ^= c;
        c ^= a;
        a ^= c;
    }
    b += c;
    return a + (b >> 2);
}
