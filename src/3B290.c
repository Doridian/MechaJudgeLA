#include "common.h"
#include "game/object.h"
#include "psyq/libc.h"
#include "3B290.h"
#include "text0.h"
#include "41EA0.h"
#include "game/fixed.h"
#include "game/model.h"
#include "4214.h"
#include "A874.h"
#include "280BC.h"
#include "2FD70.h"
#include "550BC.h"

/* A common (gp-relative in 3B290, its only user): how many pieces are out. */
s32 D_8009F9DC;

/* The pool's free pieces, and the pool. */
static UnkStruct_8004AAD4 *D_8009F798;
static UnkStruct_8004AAD4 *D_8009F79C;

u8 func_8004B5F8(UnkStruct_8004C324 *obj, UnkStruct_8003D680 *hit);

/* A vertex, as its two words. */
#define COPY_VERTEX(to, from) (*(UnkStruct_8001047C *) &(to) = *(UnkStruct_8001047C *) &(from))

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
    D_8009F79C = D_8009F798 = ALLOC_ARRAY(200, UnkStruct_8004AAD4, 2);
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

/* Sets off an object that goes whole (unk7B & 8), pushed by `hit`: 0 when
   it can't. */
u8 func_8004ABE4(UnkStruct_8004C324 *obj, UnkStruct_8003D680 *hit) {
    UnkStruct_8003CF6C *inst;
    s32 range;
    s16 push;

    inst = NULL;
    if (obj->unk0.unk1C != NULL) {
        inst = obj->unk0.unk1C->unk34;
    }
    if (inst == NULL) {
        obj->unk0.unkF |= 1;
        return 0;
    }
    obj->unk80.unk0 = ALLOC(UnkStruct_8004ABE4, 1);
    if (obj->unk80.unk0 == NULL) {
        return 0;
    }
    obj->unk80.unk0->unk0 = ((func_80019668() & 0x1F) + 0xA0) << 3;
    obj->unk80.unk0->unk0 = obj->unk80.unk0->unk0 * obj->unk7C / 100;
    obj->unk80.unk0->unk0 = -obj->unk80.unk0->unk0 << 4;
    range = obj->unk78 - obj->unk76;
    obj->unk80.unk0->unk4 = 0;
    obj->unk80.unk0->unk6 = 0;
    if (range > 0) {
        obj->unk80.unk0->unk8 = obj->unk76 + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
        obj->unk80.unk0->unkA = obj->unk76 + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
    } else {
        obj->unk80.unk0->unk8 = obj->unk78;
        obj->unk80.unk0->unkA = obj->unk78;
    }
    range = obj->unk6C - obj->unk6A;
    if (range > 0) {
        range = obj->unk6A + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
    } else {
        range = obj->unk6C;
    }
    if (range != 0) {
        obj->unk80.unk0->unkC.unk0 = (obj->unk70[0] * range) >> 8;
        obj->unk80.unk0->unkC.unk4 = (obj->unk70[1] * range) >> 8;
        obj->unk80.unk0->unkC.unk8 = (obj->unk70[2] * range) >> 8;
    } else {
        obj->unk80.unk0->unkC.unk0 = 0;
        obj->unk80.unk0->unkC.unk4 = 0;
        obj->unk80.unk0->unkC.unk8 = 0;
    }
    if (obj->unk0.unk1A & 0x104) {
        func_80010820(&inst->unk4.unk0);
        func_8001006C(&obj->unk80.unk0->unkC, &obj->unk80.unk0->unkC, 1);
    }
    if (hit != NULL && (hit->unk49 & 2)) {
        push = 0;
        if (!(obj->unk0.unk1A & 0x200)) {
            if (obj->unk0.unk1A & 0x400) {
                push = -(hit->unk40 << 3);
            } else {
                push = hit->unk40 << 3;
            }
        }
        if (push != 0) {
            obj->unk80.unk0->unkC.unk0 += ((hit->unk4.unk0 >> 4) * push) >> 8;
            obj->unk80.unk0->unkC.unk4 += ((hit->unk4.unk4 >> 4) * push) >> 8;
            obj->unk80.unk0->unkC.unk8 += ((hit->unk4.unk8 >> 4) * push) >> 8;
        }
    }
    if (obj->unk0.unk20->unk20 != 0) {
        obj->unk80.unk0->unk18 = obj->unk0.unk16;
    } else {
        obj->unk80.unk0->unk18 = 0;
    }
    obj->unk0.unkC = 0;
    obj->unk0.unk16 = 0;
    obj->unk84 = NULL;
    if (obj->unk65 != 0) {
        func_8003E984(obj->unk0.unk1C, NULL, obj->unk65, NULL, (obj->unk0.unk10 >> 1) & 1);
    }
    return 1;
}

/* Moves an object that goes whole, dt 256ths of a second on. */
void func_8004AFC0(UnkStruct_8004C324 *obj, s32 dt) {
    UnkStruct_80044610 fall;
    UnkStruct_800188D0 turn;
    UnkStruct_8003CF6C *inst;
    s32 scale;

    inst = NULL;
    if (obj->unk0.unk1C != NULL && (obj->unk0.unk1C->unk39 & 2)) {
        inst = obj->unk0.unk1C->unk34;
    }
    if (inst == NULL) {
        obj->unk0.unkF |= 1;
        return;
    }
    func_800188D0(obj->unk80.unk0->unk4, obj->unk80.unk0->unk6, 0, &turn);
    func_80010820(&turn);
    func_8001006C(obj->unk0.unk34.unk0.unk0, inst->unk4.unk0.unk0, 3);
    fall.unk0 = 0;
    fall.unk4 = obj->unk80.unk0->unk0;
    fall.unk8 = 0;
    scale = dt * 218;
    func_8001ACA4(&obj->unk80.unk0->unkC, &fall, scale, &obj->unk80.unk0->unkC);
    func_8001ACA4(&inst->unk4.unk24, &obj->unk80.unk0->unkC, scale, &inst->unk4.unk24);
    obj->unk80.unk0->unk4 += (obj->unk80.unk0->unk8 * dt) >> 8;
    obj->unk80.unk0->unk6 += (obj->unk80.unk0->unkA * dt) >> 8;
    if (func_80066F78(&inst->unk4.unk24, NULL, NULL, NULL) >= inst->unk4.unk24.unk4) {
        obj->unk80.unk0->unk18 = -1;
    } else if (obj->unk80.unk0->unk18 > 0) {
        obj->unk80.unk0->unk18 -= dt;
    }
}

/* Ends an object that went whole once it is down: unk64 is made there. */
void func_8004B180(UnkStruct_8004C324 *obj) {
    UnkStruct_8003D680 def;
    s32 speed;

    if (obj->unk80.unk0->unk18 < 0) {
        obj->unk0.unkF |= 1;
        if (obj->unk64 != 0) {
            def.unk4 = obj->unk80.unk0->unkC;
            speed = func_8001A314(&def.unk4);
            if (def.unk4.unk4 < 0) {
                def.unk4.unk4 = -def.unk4.unk4;
            }
            def.unk40 = speed >> 12;
            def.unk49 = 2;
            func_8003E984(obj->unk0.unk1C, NULL, obj->unk64, &def, (obj->unk0.unk10 >> 1) & 1);
        }
    }
}

/* The push `hit` gives obj's pieces: 0 for none. */
s32 func_8004B244(UnkStruct_8004C324 *obj, UnkStruct_8003D680 *hit, UnkStruct_80044610 *out) {
    s16 push;

    if (hit == NULL || !(hit->unk49 & 2)) {
        return 0;
    }
    push = 0;
    if (!(obj->unk0.unk1A & 0x200)) {
        if (obj->unk0.unk1A & 0x400) {
            push = -(hit->unk40 << 3);
        } else {
            push = hit->unk40 << 3;
        }
    }
    if (push == 0) {
        return 0;
    }
    out->unk0 = ((hit->unk4.unk0 >> 4) * push) >> 8;
    out->unk4 = ((hit->unk4.unk4 >> 4) * push) >> 8;
    out->unk8 = ((hit->unk4.unk8 >> 4) * push) >> 8;
    return 1;
}

/* How a piece at `at` from the middle flies: how fast it turns (spinX,
   spinY), falls and moves, with `push` if pushed. */
void func_8004B310(UnkStruct_8004C324 *obj, UnkStruct_80044610 *at, UnkStruct_80044610 *push, u8 pushed,
                   u16 *spinX, s16 *spinY, s32 *fall, UnkStruct_80044610 *vel) {
    s32 range;

    range = obj->unk78 - obj->unk76;
    if (range > 0) {
        *spinX = obj->unk76 + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
        *spinY = obj->unk76 + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
    } else {
        *spinX = obj->unk78;
        *spinY = obj->unk78;
    }
    *fall = ((func_80019668() & 0x1F) + 0xA0) << 3;
    *fall = -(*fall * obj->unk7C / 100) << 4;
    func_8001A180(at);
    range = obj->unk68 - obj->unk66;
    if (range > 0) {
        range += obj->unk66 + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
    } else {
        range = obj->unk68;
    }
    vel->unk0 = ((at->unk0 >> 4) * range) >> 8;
    vel->unk4 = ((at->unk4 >> 4) * range) >> 8;
    vel->unk8 = ((at->unk8 >> 4) * range) >> 8;
    if (vel->unk4 < 0) {
        vel->unk4 = -vel->unk4;
    }
    range = obj->unk6C - obj->unk6A;
    if (range > 0) {
        range = obj->unk6A + ((u32) (range * (func_80019668() & 0xFFF)) >> 12);
    } else {
        range = obj->unk6C;
    }
    if (range != 0) {
        vel->unk0 += (obj->unk70[0] * range) >> 8;
        vel->unk4 += (obj->unk70[1] * range) >> 8;
        vel->unk8 += (obj->unk70[2] * range) >> 8;
    }
    if (pushed) {
        vel->unk0 += push->unk0;
        vel->unk4 += push->unk4;
        vel->unk8 += push->unk8;
    }
    if (obj->unk7B & 4) {
        vel->unk4 = 0;
    }
}

/* Takes an object's model apart: its faces, or as many at random as it may
   have (unk7D; 200 pieces at most, half when two play), pieces of their
   own.  0 when there are none. */
u8 func_8004B5F8(UnkStruct_8004C324 *obj, UnkStruct_8003D680 *hit) {
    SVECTOR mid;
    UnkStruct_80044610 at;
    UnkStruct_80044610 push;
    s32 want;
    u8 pushed;
    s32 mode;
    u32 *set;
    u32 *left;
    u32 *taken;
    UnkStruct_8003CF6C *inst;
    UnkStruct_8003CDAC *model;
    UnkStruct_8003A9A0 *face;
    UnkStruct_8004AAD4 *piece;
    SVECTOR *points;
    SVECTOR *normals;
    s32 count;
    s32 first;
    s32 words;
    s32 n;
    s32 i;
    s32 j;
    s32 todo;
    s32 rest;
    u32 bit;
    u8 corners;
    s32 radius;
    s16 x;

    left = (u32 *) SCRATCHPAD;
    taken = (u32 *) SCRATCHPAD + 8;
    inst = NULL;
    if (obj->unk0.unk1C != NULL) {
        inst = obj->unk0.unk1C->unk34;
    }
    obj->unk84 = NULL;
    if (inst == NULL) {
        return 0;
    }
    model = inst->unk0;
    if (model == NULL) {
        return 0;
    }
    obj->unk80.unk1 = (u8 *) model->unk28;
    count = model->unk24->unk0;
    todo = count;
    if (obj->unk7D > 0 && obj->unk7D < count) {
        todo = obj->unk7D;
    }
    if (D_8009F9DC + todo > LIMIT(200, 1600)) {
        todo = LIMIT(200, 1600) - D_8009F9DC;
    }
    mode = func_80017B88();
    if (mode == 1) {
        todo >>= 1;
    }
    if (todo == 0) {
        return 0;
    }
    words = count / 32;
    for (i = 0; i < words; i++) {
        left[i] = -1;
    }
    for (i = words + 1; i < 8; i++) {
        left[i] = 0;
    }
    n = 32 - (count & 0x1F);
#ifdef TARGET_PC
    /* 32 when there are a multiple of 32: the PlayStation shifts by none then, all of the word's
       bits are set, and the ones past the last piece are never come to (its shift is 5 bits) */
    left[words] = (0xFFFFFFFF >> (n & 0x1F)) << (n & 0x1F);
#else
    left[words] = (0xFFFFFFFF >> n) << n;
#endif
    n = func_80019668() & 0xFF;
    while (n >= count) {
        n /= 2;
    }
    want = todo;
    if (count / 2 >= todo) {
        for (i = 7; i >= 0; i--) {
            taken[i] = 0;
        }
        while (todo > 0) {
            i = left[n / 32];
            bit = 1 << (~n & 0x1F);
            if (i & bit) {
                left[n / 32] = i ^ bit;
                taken[n / 32] |= bit;
                n = func_80019668() & 0xFF;
                while (n >= count) {
                    n /= 2;
                }
                todo--;
            } else {
                n++;
                if (n >= count) {
                    n = 0;
                }
            }
        }
        set = taken;
    } else {
        rest = count;
        rest -= want;
        while (rest > 0) {
            i = left[n / 32];
            bit = 1 << (~n & 0x1F);
            if (i & bit) {
                left[n / 32] = i ^ bit;
                n = func_80019668() & 0xFF;
                while (n >= count) {
                    n /= 2;
                }
                rest--;
            } else {
                n++;
                if (n >= count) {
                    n = 0;
                }
            }
        }
        set = left;
    }
    pushed = func_8004B244(obj, hit, &push);
    if (inst != NULL) {
        COPY_MATRIX_FIELDS(obj->unk0.unk34, inst->unk4);
    }
    first = want;
    if (obj->unk7A != -1) {
        first = obj->unk7A;
    }
    if (mode == 1) {
        first >>= 1;
    }
    n = -1;
    for (i = 0; i < want; i++) {
        n++;
        while (!(set[n / 32] & (0x80000000 >> (n & 0x1F)))) {
            n++;
        }
        face = &model->unk24->unk4[n];
        if (((face->unk0 >> 8) & 0xF) == 3 || ((face->unk0 >> 8) & 0xF) == 4) {
            piece = func_8004AA90();
            if (piece == NULL) {
                break;
            }
            if (obj->unk65 != 0 && i < first) {
                piece->unk4C.ptr = func_8003D680(NULL, 0, 0, NULL, NULL, 0);
                piece->unk4C.ptr->unk3A++;
                piece->unk28 = ((face->unk0 >> 8) & 0xF) | 0x80;
            } else {
                piece->unk28 = (face->unk0 >> 8) & 0xF;
            }
            normals = model->unk20->unk4[0]->unk4;
            points = model->unk1C->unk4[0]->unk4;
            piece->unk2A = face->unk0 >> 16;
            piece->unk29 = face->unk0;
            COPY_VERTEX(piece->unk0[0], points[face->unk4[0]]);
            COPY_VERTEX(piece->unk0[1], points[face->unk4[1]]);
            COPY_VERTEX(piece->unk0[2], points[face->unk4[2]]);
            corners = piece->unk28 & 0x7F;
            if (corners == 3) {
                COPY_VERTEX(piece->unk0[3], points[face->unk4[0]]);
            } else if (corners == 4) {
                COPY_VERTEX(piece->unk0[3], points[face->unk4[3]]);
            }
            COPY_VERTEX(piece->unk20, normals[face->unk8[0]]);
            func_8001B148(&obj->unk0.unk34, piece->unk0, piece->unk0, 5);
            x = piece->unk0[0].vx;
            mid.vy = piece->unk0[0].vy;
            mid.vz = piece->unk0[0].vz;
            mid.vx = x;
            for (j = 1; j < 4; j++) {
                mid.vx += piece->unk0[j].vx;
                mid.vy += piece->unk0[j].vy;
                mid.vz += piece->unk0[j].vz;
            }
            mid.vx >>= 2;
            mid.vy >>= 2;
            mid.vz >>= 2;
            for (j = corners - 1; j >= 0; j--) {
                piece->unk0[j].vx -= mid.vx;
                piece->unk0[j].vy -= mid.vy;
                piece->unk0[j].vz -= mid.vz;
                radius = func_8001AF08(&piece->unk0[j]) >> 4;
                if (piece->unk28 & 0x80) {
                    piece->unk4C.ptr->unk3C = radius;
                } else {
                    piece->unk46 = radius;
                }
            }
            at.unk0 = mid.vx << 4;
            at.unk4 = mid.vy << 4;
            at.unk8 = mid.vz << 4;
            if (piece->unk28 & 0x80) {
                piece->unk4C.ptr->unk4.unk0.unk24.unk0 = obj->unk0.unk34.unk24.unk0 + at.unk0;
                piece->unk4C.ptr->unk4.unk0.unk24.unk4 = obj->unk0.unk34.unk24.unk4 + at.unk4;
                piece->unk4C.ptr->unk4.unk0.unk24.unk8 = obj->unk0.unk34.unk24.unk8 + at.unk8;
            } else {
                piece->unk4C.words.unk0 = obj->unk0.unk34.unk24.unk0 + at.unk0;
                piece->unk4C.words.unk4 = obj->unk0.unk34.unk24.unk4 + at.unk4;
                piece->unk4C.words.unk8 = obj->unk0.unk34.unk24.unk8 + at.unk8;
            }
            piece->unk2C = 0;
            piece->unk2E = 0;
            func_8004B310(obj, &at, &push, pushed, (u16 *) &piece->unk30, &piece->unk32, &piece->unk40,
                          &piece->unk34);
            if (obj->unk0.unk16 != 0) {
                piece->unk44 = obj->unk0.unk16 + (func_80019668() & 0xFF);
            } else {
                piece->unk44 = 0;
            }
            D_8009F9DC++;
            func_8004AAC0(obj, piece);
            if (i < first && obj->unk65 != 0) {
                func_8003E984(piece->unk4C.ptr, NULL, obj->unk65, NULL, (obj->unk0.unk10 >> 1) & 1);
            }
        }
    }
    obj->unk0.unkC = 0;
    obj->unk0.unk16 = 0;
    if (obj->unk84 == NULL) {
        obj->unk0.unkF |= 1;
        return 0;
    }
    return 1;
}

/* Moves an object's pieces, dt 256ths of a second on; an eighth of them
   looks for the ground each frame. */
void func_8004BEE8(UnkStruct_8004C324 *obj, s32 dt) {
    UnkStruct_8004AAD4 *piece;
    s32 scale;
    s32 frame;
    s32 i;

    scale = dt * 218;
    piece = obj->unk84;
    if (piece == NULL) {
        obj->unk0.unkF |= 1;
        return;
    }
    frame = FRAME_COUNT;
    for (i = 0; piece != NULL; piece = piece->unk48, i++) {
        piece->unk34.unk4 += MUL_FIXED16(piece->unk40, scale);
        if (piece->unk28 & 0x80) {
            func_8001ACA4(&piece->unk4C.ptr->unk4.unk0.unk24, &piece->unk34, scale,
                          &piece->unk4C.ptr->unk4.unk0.unk24);
        } else {
            func_8001ACA4(&piece->unk4C.words, &piece->unk34, scale, &piece->unk4C.words);
        }
        piece->unk2C += (piece->unk30 * dt) >> 8;
        piece->unk2E += (piece->unk32 * dt) >> 8;
        if (PER_FRAME(1) && ((frame ^ i) & 7) == 0) {
            if (piece->unk28 & 0x80) {
                if (func_80066F78(&piece->unk4C.ptr->unk4.unk0.unk24, NULL, NULL, NULL) >=
                    piece->unk4C.ptr->unk4.unk0.unk24.unk4) {
                    piece->unk44 = -1;
                }
            } else if (func_80066F78(&piece->unk4C.words, NULL, NULL, NULL) >= piece->unk4C.words.unk4) {
                piece->unk44 = -1;
            }
        }
        if (piece->unk44 > 0) {
            piece->unk44 -= dt;
            if (piece->unk44 <= 0) {
                piece->unk44 = -1;
            }
        }
    }
}

/* Puts back the pieces that are done; where half of them were, unk64 is
   made. */
void func_8004C0C0(UnkStruct_8004C324 *obj) {
    UnkStruct_8003D680 def;
    UnkStruct_8004AAD4 *piece;
    UnkStruct_8004AAD4 *prev;
    UnkStruct_8004AAD4 *next;

    prev = NULL;
    for (piece = obj->unk84; piece != NULL; piece = next) {
        next = piece->unk48;
        if (piece->unk44 < 0) {
            D_8009F9DC--;
            if (func_8004AAD4(obj, prev, piece) == NULL) {
                obj->unk0.unkF |= 1;
            }
            if ((D_8009F9DC & 3) >= 2 && obj->unk64 != 0) {
                if (piece->unk28 & 0x80) {
                    def.unk10 = piece->unk4C.ptr->unk4.unk0.unk24;
                    def.unk0 = piece->unk4C.ptr->unk3C << 4;
                } else {
                    def.unk10 = piece->unk4C.words;
                    def.unk0 = piece->unk46 << 4;
                }
                def.unk49 = 5;
                func_800402DC(NULL, obj->unk64, &def, (obj->unk0.unk10 >> 1) & 1, NULL);
            }
        } else {
            prev = piece;
        }
    }
}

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

intptr_t func_8004C324(s32 msg, UnkStruct_8004C324 *obj, uintptr_t arg2, s32 arg3) {
    UnkStruct_8003CF6C *inst;
    UnkStruct_8004AAD4 *piece;
    UnkStruct_8004AAD4 *next;

    if (func_8003C7B8(msg, &obj->unk0, arg2, arg3) != 0 || msg == 1) {
        return 0;
    }
    switch (msg) {
    case 0:
        inst = NULL;
        if (obj->unk0.unk1C != NULL) {
            inst = obj->unk0.unk1C->unk34;
        }
        if (obj->unk7B & 8) {
            return func_8004ABE4(obj, (UnkStruct_8003D680 *) arg2);
        }
        if (obj->unk7B & 0x10) {
            if (inst != NULL && ((inst->unk0->unkC.unk0 >> 25) & 1) && obj->unk0.unk1C->unk38 == 0) {
                obj->unk84 = NULL;
                COPY_ROTATION_FIELDS(obj->unk0.unk1C->unk4.unk1.unk0->unk28.unk4.unk0, D_8009AA38.unk0);
                func_8003A8C0(obj->unk0.unk1C->unk4.unk1.unk0, -1, obj, (UnkStruct_8003D680 *) arg2);
                if (obj->unk0.unk16 == 0) {
                    obj->unk0.unkC = 300;
                    obj->unk0.unk16 = 300;
                }
                return 1;
            }
            obj->unk7B &= ~0x18;
            return func_8004B5F8(obj, (UnkStruct_8003D680 *) arg2);
        }
        return func_8004B5F8(obj, (UnkStruct_8003D680 *) arg2);
    case 0xA:
        if (obj->unk7B & 8) {
            func_800181D4(obj->unk80.unk0);
        }
        for (piece = obj->unk84; piece != NULL; piece = next) {
            next = piece->unk48;
            D_8009F9DC--;
            if (func_8004AAD4(obj, NULL, piece) == NULL) {
                break;
            }
        }
        func_800181D4(obj);
        return 0;
    }
    return func_8003C980(msg, &obj->unk0, arg2, arg3);
}

/* Draws the pieces of the objects near `pos`. */
void func_8004C5C8(UnkStruct_8004C324 *list, UnkStruct_80044610 *pos) {
    UnkStruct_8009AA38 m;
    UnkStruct_80044610 d;
    UnkStruct_800172A8_Points at;
    UnkStruct_8009AA38 turn;
    u8 clip[4];
    UnkStruct_8009AA38 *mat;
    UnkStruct_8004C324 *obj;
    UnkStruct_8004AAD4 *piece;
    u8 corners;

    for (; list != NULL; list = (UnkStruct_8004C324 *) list->unk0.unk0) {
        if (list->unk0.unkF & 8) {
            continue;
        }
        obj = list;
        if (obj->unk7B & 0x18) {
            continue;
        }
        {
            piece = list->unk84;
            mat = func_8003D9C4(&list->unk0);
            d.unk0 = mat->unk24.unk0 - pos->unk0;
            d.unk4 = mat->unk24.unk4 - pos->unk4;
            d.unk8 = mat->unk24.unk8 - pos->unk8;
            if (func_8001A100(&d) <= 0x1FFFF) {
                if (obj->unk0.unk1C != NULL && obj->unk0.unk1C->unk40.unk0 != 0) {
                    func_80013AA0(obj->unk0.unk1C->unk40.unk1[0], obj->unk0.unk1C->unk40.unk1[1]);
                }
                for (; piece != NULL; piece = piece->unk48) {
                    corners = piece->unk28 & 0x7F;
                    func_800188D0(piece->unk2C, piece->unk2E, 0, &turn.unk0);
                    if (piece->unk28 & 0x80) {
                        turn.unk24 = piece->unk4C.ptr->unk4.unk0.unk24;
                    } else {
                        turn.unk24 = piece->unk4C.words;
                    }
                    d.unk0 = turn.unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
                    d.unk4 = turn.unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
                    d.unk8 = turn.unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
                    func_80010820(&D_8009F9E4->unk28.unk0);
                    func_8001006C(&d, &m.unk24, 1);
                    func_8001006C(turn.unk0.unk0, m.unk0.unk0, 3);
                    func_80010750(&m);
                    port_object_once(piece);
                    func_8001047C(piece->unk0, at.unk0, clip, corners);
                    if (!((clip[0] | clip[1] | clip[2] | clip[corners - 1]) & 1)) {
                        at.unk20 = piece->unk20;
                        func_800172A8(corners, piece->unk29,
                                      (UnkStruct_800172A8 *) (obj->unk80.unk1 + piece->unk2A), &at);
                    }
                }
                if (obj->unk0.unk1C != NULL && obj->unk0.unk1C->unk40.unk0 != 0) {
                    func_80013AA0(0, 0);
                }
            }
        }
    }
}
