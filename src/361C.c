#include "common.h"
#include "361C.h"
#include "4214.h"
#include "51FD8.h"
#include "A16C.h"
#include "EB18.h"
#include "game/model.h"
#include "game/object.h"

/* The first byte of a face's or a colour's first word: how a face is
   drawn; a colour's kind (0 and 1: that word alone; 2 and 3: four words,
   the last a number of D_800A8E80 until func_800131A0 looks it up). */
#define LOW_BYTE(word) (*(u8 *) &(word))

/* .sbss */

/* The model file's chunks func_80012E48 has found: 3DTL's size, then the
   data of 4DGI (the model itself: the chunk as it is), 3DQL, 3DTL, 3DHY,
   3DMI, 3DBB, AnmD, 3DHS, 3DTA and 3DAL.  D_8009F528 is also
   where the .bss that Psy-Q's start-up code (libsn's snmain) clears begins:
   global for it, which GCC would make a common. */
static s32 D_8009F528;
#ifndef TARGET_PC
__asm__(".globl D_8009F528");
#endif
static UnkStruct_8003CDAC *D_8009F52C;
static UnkStruct_8003A960 *D_8009F530;
static UnkStruct_800172A8 *D_8009F534;
static UnkStruct_8003A90C *D_8009F538;
static s16 *D_8009F53C;
static UnkStruct_80013F08 *D_8009F540;
static UnkStruct_80044988 *D_8009F544;
static UnkStruct_8003CE88 *D_8009F548;
static UnkStruct_800597C0 *D_8009F54C;
static UnkStruct_800135C0 *D_8009F550;
/* The chunks a model has several of, by their number (func_80012E1C). */
static UnkStruct_8003CE88 **D_8009F554; /* 4DVL */
static UnkStruct_8003CE88 **D_8009F558; /* 4DNL */
static UnkStruct_8001484C **D_8009F55C; /* 3DRL */
static UnkStruct_8001306C **D_8009F560; /* 3DRF */
/* The lists func_800136C8 runs. */
static UnkStruct_800597C0 *D_8009F564;
static UnkStruct_800135C0 *D_8009F568;

void func_80012E1C(UnkStruct_80012E1C *tables) {
    UnkStruct_80012E1C *table;

    table = tables;
    D_8009F554 = table->unk0;
    table++;
    D_8009F558 = table->unk0;
    table++;
    D_8009F55C = table->unk1;
    table++;
    D_8009F560 = table->unk2;
    D_8009F564 = NULL;
    D_8009F568 = NULL;
}

void func_80012E48(UnkStruct_80019CA0 *chunks, u32 size, s32 arg2) {
    UnkStruct_80019CA0 *chunk;
    u32 tag;
    s32 len;
    s32 id;
    u8 *data;

    D_8009F544 = NULL;
    D_8009F548 = NULL;
    D_8009F54C = NULL;
    D_8009F550 = NULL;
    chunk = chunks;
    while ((u32) ((u8 *) chunk - (u8 *) chunks) < size) {
        tag = chunk->unk0;
        len = chunk->unk4;
        id = chunk->unk8;
        data = (u8 *) (chunk + 1);
        switch (tag) {
            case TAG_4DVL:
                D_8009F554[id] = (UnkStruct_8003CE88 *) data;
                break;
            case TAG_4DNL:
                D_8009F558[id] = (UnkStruct_8003CE88 *) data;
                break;
            case TAG_3DRL:
                D_8009F55C[id] = (UnkStruct_8001484C *) data;
                break;
            case TAG_3DRF:
                D_8009F560[id] = (UnkStruct_8001306C *) data;
                break;
            case TAG_3DBB:
                D_8009F540 = (UnkStruct_80013F08 *) &chunk->unk8;
                break;
            case TAG_4DGI:
                D_8009F52C = (UnkStruct_8003CDAC *) chunk;
                break;
            case TAG_3DQL:
                D_8009F530 = (UnkStruct_8003A960 *) data;
                break;
            case TAG_3DTL:
                D_8009F534 = (UnkStruct_800172A8 *) data;
                D_8009F528 = len - sizeof(UnkStruct_80019CA0);
                break;
            case TAG_3DHY:
                D_8009F538 = (UnkStruct_8003A90C *) data;
                break;
            case TAG_3DMI:
                D_8009F53C = (s16 *) data;
                break;
            case TAG_ANMD:
                chunk->unk8 = (len - sizeof(UnkStruct_80019CA0)) / sizeof(UnkStruct_80044B34);
                D_8009F544 = (UnkStruct_80044988 *) &chunk->unk8;
                break;
            case TAG_3DHS:
                D_8009F548 = (UnkStruct_8003CE88 *) &chunk->unk8;
                break;
            case TAG_3DTA:
                D_8009F54C = (UnkStruct_800597C0 *) chunk;
                break;
            case TAG_3DAL:
                D_8009F550 = (UnkStruct_800135C0 *) chunk;
                break;
        }
        chunk = (UnkStruct_80019CA0 *) ((u8 *) chunk + len);
    }
}

/* A list's numbers become pointers to the chunks. */
s32 func_8001306C(UnkStruct_8001306C *list) {
    u32 i;

    switch (list->unk0) {
        case TAG_4DVL:
            for (i = 0; i < list->unk4.unk0.unk0; i++) {
                list->unk4.unk1.unk4[i] = D_8009F554[list->unk4.unk0.unk4[i]];
            }
            break;
        case TAG_4DNL:
            for (i = 0; i < list->unk4.unk0.unk0; i++) {
                list->unk4.unk1.unk4[i] = D_8009F558[list->unk4.unk0.unk4[i]];
            }
            break;
        case TAG_3DRL:
            for (i = 0; i < list->unk4.unk0.unk0; i++) {
                list->unk4.unk2.unk4[i] = D_8009F55C[list->unk4.unk0.unk4[i]];
            }
            break;
    }
    return 0;
}

#ifdef TARGET_PC
/* A 4DGI chunk, a 3DRF chunk's data, a 3DTA and a 3DAL chunk as they are in
   the file: the model and its lists are made in blocks of the entry's, since
   their pointers don't fit in the file's words. */
typedef struct ModelChunk {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u32 unkC;
    s32 unk10[3];
    s32 unk1C; /* which 3DRF chunks */
    s32 unk20;
    s32 unk24[2];
    s32 unk2C;
    u8 unk30[4];
    s32 unk34[2];
} ModelChunk;

typedef struct ListChunk {
    u32 unk0; /* the tag */
    u32 unk4; /* how many */
    s32 unk8[1];
} ListChunk;

typedef struct AnimChunk {
    UnkStruct_80019CA0 unk0; /* (its unk8: how many) */
    struct {
        u8 unk0[4];
        s16 unk4[2];
        s32 unk8;
        s32 unkC;
    } unkC[1];
} AnimChunk;

typedef struct ColourChunk {
    UnkStruct_80019CA0 unk0; /* (its unk8: how many) */
    UnkStruct_800135DC unkC[1];
} ColourChunk;

static UnkStruct_80019C38 *file_entry; /* whose model func_800131A0 makes */

static UnkStruct_8001306C *host_list(s32 id) {
    ListChunk *chunk = (ListChunk *) D_8009F560[id];
    UnkStruct_8001306C *list = port_entry_block(file_entry, sizeof(*list) + chunk->unk4 * sizeof(void *));
    u32 i;

    list->unk0 = chunk->unk0;
    list->unk4.unk0.unk0 = chunk->unk4;
    for (i = 0; i < chunk->unk4; i++) {
        switch (chunk->unk0) {
            case TAG_4DVL:
                list->unk4.unk1.unk4[i] = D_8009F554[chunk->unk8[i]];
                break;
            case TAG_4DNL:
                list->unk4.unk1.unk4[i] = D_8009F558[chunk->unk8[i]];
                break;
            case TAG_3DRL:
                list->unk4.unk2.unk4[i] = D_8009F55C[chunk->unk8[i]];
                break;
        }
    }
    return list;
}

static UnkStruct_8003CDAC *host_model(ModelChunk *chunk) {
    UnkStruct_8003CDAC *model = port_entry_block(file_entry, sizeof(*model));

    model->unk0 = chunk->unk0;
    model->unk4 = chunk->unk4;
    model->unkC.unk0 = chunk->unkC;
    model->unk20 = &host_list(chunk->unk20)->unk4.unk1;
    model->unk1C = &host_list(chunk->unk1C)->unk4.unk1;
    model->unk2C = &host_list(chunk->unk2C)->unk4.unk2;
    func_8001E318(model->unk30, chunk->unk30, sizeof(model->unk30));
    return model;
}

static UnkStruct_800597C0 *host_anim(AnimChunk *chunk, UnkStruct_8003CDAC *model) {
    s32 n = chunk->unk0.unk8;
    UnkStruct_800597C0 *anim = port_entry_block(file_entry, sizeof(*anim) + n * sizeof(anim->unkC[0]));
    u8 *frames = (u8 *) (chunk->unkC + n);
    s32 i;

    anim->unk4 = chunk->unk0.unk4;
    anim->unk8 = n;
    for (i = 0; i < n; i++) {
        func_8001E318(&anim->unkC[i], &chunk->unkC[i], 8);
        anim->unkC[i].unk8.unk1 = (u16 *) (frames + chunk->unkC[i].unk8);
        anim->unkC[i].unkC.unk1 = (u16 *) ((u8 *) model->unk28 + chunk->unkC[i].unkC);
    }
    return anim;
}

static UnkStruct_800135C0 *host_colours(ColourChunk *chunk) {
    s32 n = chunk->unk0.unk8;
    UnkStruct_800135C0 *colours = port_entry_block(file_entry, sizeof(*colours) + n * sizeof(colours->unkC[0]));

    colours->unk8 = n;
    func_8001E318(colours->unkC, chunk->unkC, n * sizeof(colours->unkC[0]));
    return colours;
}
#endif

/* A model from its file's chunks. */
void func_800131A0(UnkStruct_8003CDAC **out, UnkStruct_80019CA0 *chunks, u32 size, s32 arg3) {
    UnkStruct_8003CDAC *model;
    UnkStruct_8001306C *list;
    UnkStruct_800172A8 *colour;
    UnkStruct_800172A8 *end;
    UnkStruct_800597C0 *anim;
    UnkStruct_80013358 *entry;
    UnkStruct_80013358 *frames;
    UnkStruct_8003A9A0 *face;
    s32 i;
    s32 n;
    s32 bits;
    s32 semi;
    s32 type;
    u8 code;
    u8 kind;
    u8 flag;
    s32 high;

    func_80012E48(chunks, size, arg3);
#ifdef TARGET_PC
    model = host_model((ModelChunk *) D_8009F52C);
#else
    model = D_8009F52C;
#endif
    model->unk34 = D_8009F540;
    model->unk34->unk4 = model->unkC.unk1.unk0 * sizeof(UnkStruct_800175F8);
    model->unk28 = D_8009F534;
    model->unk24 = D_8009F530;

#ifndef TARGET_PC
    list = (UnkStruct_8001306C *) model->unk20;
    list = D_8009F560[(s32) list];
    model->unk20 = &list->unk4.unk1;
    func_8001306C(list);
    list = (UnkStruct_8001306C *) model->unk1C;
    list = D_8009F560[(s32) list];
    model->unk1C = &list->unk4.unk1;
    func_8001306C(list);
    list = (UnkStruct_8001306C *) model->unk2C;
    list = D_8009F560[(s32) list];
    model->unk2C = &list->unk4.unk2;
    func_8001306C(list);
#endif

    colour = end = model->unk28;
    end = (UnkStruct_800172A8 *) (D_8009F528 + (u8 *) end);
    while (colour < end) {
        switch (LOW_BYTE(colour->unk0)) {
            case 0:
                colour = (UnkStruct_800172A8 *) &colour->unk4;
                break;
            case 1:
                colour = (UnkStruct_800172A8 *) &colour->unk4;
                break;
            case 2:
            case 3:
                colour->unkC = D_800A8E80[colour->unkC];
                if (LOW_BYTE(colour->unk0) == 3) {
                    colour->unkC |= 0x20;
                    LOW_BYTE(colour->unk0) = 2;
                }
                colour++;
                break;
        }
    }

    if (D_8009F54C != NULL) {
#ifdef TARGET_PC
        anim = host_anim((AnimChunk *) D_8009F54C, model);
#else
        anim = D_8009F54C;
#endif
        entry = anim->unkC;
        model->unk8 = anim;
        model->unkC.unk1.unk3_0 = 1;
        anim->unk0 = D_8009F564;
        D_8009F564 = anim;
        frames = &entry[anim->unk8];
        for (i = 0; i < anim->unk8; i++, entry++) {
#ifndef TARGET_PC
            entry->unk8.unk1 = (u16 *) ((u8 *) frames + entry->unk8.unk0);
            entry->unkC.unk1 = (u16 *) ((u8 *) model->unk28 + entry->unkC.unk0);
#endif
            if (entry->unk2 >= 0x10) {
                entry->unk4 = 0x20000 / (entry->unk4 * entry->unk0);
            }
        }
    } else {
        model->unk8 = NULL;
        model->unkC.unk1.unk3_0 = 0;
    }

    if (D_8009F550 != NULL) {
#ifdef TARGET_PC
        D_8009F550 = host_colours((ColourChunk *) D_8009F550);
#endif
        D_8009F550->unk4 = model->unk24->unk4;
        D_8009F550->unk0 = D_8009F568;
        D_8009F568 = D_8009F550;
    }

    semi = 0;
    type = semi;
    face = model->unk24->unk4;
    for (n = model->unk24->unk0; n > 0; n--, face++) {
        code = LOW_BYTE(face->unk0);
        kind = code & 7;
        flag = (code & 8) >> 3;
        high = code >> 7;
        switch ((code & 0x70) >> 4) {
            case 0:
                semi = 0;
                type = high;
                break;
            case 1:
                semi = 0;
                type = high;
                break;
            case 2:
                semi = 1;
                type = high;
                break;
            case 3:
                semi = 1;
                type = high;
                break;
            case 4:
                semi = 1;
                type = 2;
                if ((u8) high) {
                    type = 3;
                }
                break;
            case 5:
                semi = 1;
                type = 2;
                if ((u8) high) {
                    type = 3;
                }
                break;
            case 6:
                semi = 0;
                type = 1;
                break;
        }
        if (kind == 4) {
            type += 4;
        }
        bits = type << 4;
        if (flag) {
            bits |= 2;
        }
        LOW_BYTE(face->unk0) = bits | semi;
    }

    if (model->unkC.unk1.unk3_1) {
        model->unk14 = D_8009F538;
        model->unk18 = D_8009F53C;
    }
    model->unk10 = D_8009F544;
    model->unk38 = D_8009F548;
    *out = model;
}

void func_80013550(UnkStruct_80019C38 *entry) {
    UnkStruct_8003CDAC *model;

    model = NULL;
    if (func_80019AA8(entry) == 0) {
#ifdef TARGET_PC
        file_entry = entry;
#endif
        func_800131A0(&model, entry->unk0, entry->unk20, entry->unk1C);
        entry->unk8 = NULL;
        entry->unk0 = (UnkStruct_80019CA0 *) model;
        func_80019A74(entry);
    } else {
        func_80019D00(entry);
    }
}

/* The faces' colours, on their way there and back.  (entry isn't stepped
   on: a list of more than one does its first over and over.) */
void func_800135C0(UnkStruct_800135C0 *list, s32 time) {
    UnkStruct_8003A9A0 *faces;
    UnkStruct_8003A9A0 *face;
    UnkStruct_800135DC *entry;
    s32 i;
    s32 t;
    s32 from;
    s32 less;
    s32 to;

    for (; list != NULL; list = list->unk0) {
        faces = list->unk4;
        entry = list->unkC;
        for (i = list->unk8; i > 0; i--) {
            face = &faces[entry->unk0];
            t = time * entry->unk1;
            t &= 0xFFF;
            if (t >= 0x800) {
                t = 0xFFF - t;
            }
            from = entry->unk2[0];
            to = entry->unk5[0];
            less = from - 1;
            less = to - less;
            face->unk4[1] = from + less * t / 0x800;
            from = entry->unk2[1];
            to = entry->unk5[1];
            less = from - 1;
            less = to - less;
            face->unk4[2] = from + less * t / 0x800;
            from = entry->unk2[2];
            to = entry->unk5[2];
            less = from - 1;
            less = to - less;
            face->unk4[3] = from + less * t / 0x800;
        }
    }
}

void func_800136C8(s32 steps) {
    UnkStruct_800597C0 *anim;
    UnkStruct_80013358 *entry;
    s32 i;
    s32 changed;
    s32 cos;
    s32 sin;
    u32 angle;
    u8 flags;
    u16 *from;
    u16 *to;

    func_800135C0(D_8009F568, D_8009FAA4);
    for (anim = D_8009F564; anim != NULL; anim = anim->unk0) {
        entry = anim->unkC;
        for (i = 0; i < anim->unk8; i++, entry++) {
            flags = entry->unk3;
            if (flags & 4) {
                continue;
            }
            changed = 0;
            if (entry->unk2 < 0x10) {
                entry->unk6 -= steps;
                if (entry->unk6 <= 0) {
                    changed = 1;
                    entry->unk6 += entry->unk4;
                    switch (entry->unk2) {
                        case 0:
                            entry->unk1++;
                            if (entry->unk1 == entry->unk0) {
                                entry->unk1 = 0;
                            }
                            break;
                        case 2:
                            if (flags & 2) {
                                if (entry->unk1 == 0) {
                                    entry->unk1++;
                                    entry->unk3 = flags ^ 2;
                                } else {
                                    entry->unk1--;
                                }
                            } else {
                                entry->unk1++;
                                if (entry->unk1 == entry->unk0) {
                                    entry->unk1 = entry->unk0 - 2;
                                    entry->unk3 = flags ^ 2;
                                }
                            }
                            break;
                        case 1:
                            if (entry->unk1 == 0) {
                                entry->unk1 = entry->unk0;
                            }
                            entry->unk1--;
                            break;
                        case 3:
                            entry->unk1 = (u32) func_80019668() % entry->unk0;
                            break;
                    }
                }
            } else {
                steps *= entry->unk4;
                steps >>= 3;
                angle = entry->unk6;
                angle += steps;
                angle &= 0x7FFF;
                entry->unk6 = angle;
                if (entry->unk2 == 0x11) {
                    func_8001846C(angle >> 3, &cos, &sin);
                } else {
                    angle &= 0x3FFF;
                    func_8001846C(angle >> 3, &sin, &cos);
                }
                cos += 0x10000;
                cos = cos * entry->unk0 >> 17;
                if (cos >= entry->unk0) {
                    cos = entry->unk0 - 1;
                }
                if (cos != entry->unk1) {
                    entry->unk1 = cos;
                    changed = 1;
                }
            }
            if (changed) {
                from = entry->unk8.unk1;
                if (flags & 1) {
                    from += entry->unk1 * 4;
                } else {
                    from += entry->unk1 * 3;
                }
                to = entry->unkC.unk1;
                to[0] = from[0];
                to[1] = from[1];
                to[2] = from[2];
                if (flags & 1) {
                    to[3] = from[3];
                }
            }
        }
    }
}
