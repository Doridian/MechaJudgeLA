/* 5491C (0x8006411C): which of the ground's tiles around a place show, and
   which 16ths of each. */
#include "5491C.h"
#include "51FD8.h"
#include "548D8.h"
#include "text0.h"
#include "4214.h"

/* 51FD8's: one file with this one in the original */
COMMON UnkStruct_8006429C **D_8009F808;
COMMON UnkStruct_8009F80C *D_8009F80C;

/* Which quarters of the square around pos show (size: half its side): bits
   1 to 4, from balls[1] to balls[4]. */
s32 func_8006411C(SVECTOR *pos, s32 size, UnkStruct_8006411C *balls) {
    SVECTOR v;
    SVECTOR out;
    s32 bits;

    bits = 0;
    v.vx = pos->vx + (size >> 1);
    v.vy = pos->vy + balls[1].unk2;
    v.vz = pos->vz + (size >> 1);
    if (func_800640D8(&v, &out) == 0) {
        bits = func_80063FF8(&out, balls[1].unk0 << 4) << 1;
    }
    v.vy = pos->vy + balls[2].unk2;
    v.vz += size;
    if (func_800640D8(&v, &out) == 0) {
        bits |= func_80063FF8(&out, balls[2].unk0 << 4) << 2;
    }
    v.vx += size;
    v.vy = pos->vy + balls[4].unk2;
    if (func_800640D8(&v, &out) == 0) {
        bits |= func_80063FF8(&out, balls[4].unk0 << 4) << 4;
    }
    v.vy = pos->vy + balls[3].unk2;
    v.vz -= size;
    if (func_800640D8(&v, &out) == 0) {
        bits |= func_80063FF8(&out, balls[3].unk0 << 4) << 3;
    }
    return bits;
}

/* Whether a tile at pos shows (bit 0), which quarters (1 to 4) and which
   quarters of those (5 to 20). */
s32 func_8006429C(UnkStruct_8006429C *tile, SVECTOR pos) {
    SVECTOR v;
    SVECTOR out;
    UnkStruct_8006411C *balls;
    s32 bits;

    balls = tile->unk374;
    v.vx = pos.vx + 0x1000;
    v.vy = pos.vy + balls->unk2;
    v.vz = pos.vz + 0x1000;
    func_800640D8(&v, &out);
    bits = func_80063FF8(&out, tile->unk374[0].unk0 << 4);
    if (bits != 0) {
        bits |= func_8006411C(&pos, 0x1000, balls);
        if (bits & 2) {
            bits |= func_8006411C(&pos, 0x800, &tile->unk374[4]) << 4;
            if (!(bits & 0x1E0)) {
                bits &= ~2;
            }
        }
        pos.vz += 0x1000;
        if (bits & 4) {
            bits |= func_8006411C(&pos, 0x800, &balls[8]) << 8;
            if (!(bits & 0x1E00)) {
                bits &= ~4;
            }
        }
        pos.vx += 0x1000;
        if (bits & 0x10) {
            bits |= func_8006411C(&pos, 0x800, &balls[16]) << 16;
            if (!(bits & 0x1E0000)) {
                bits &= ~0x10;
            }
        }
        pos.vz -= 0x1000;
        if (bits & 8) {
            bits |= func_8006411C(&pos, 0x800, &balls[12]) << 12;
            if (!(bits & 0x1E000)) {
                bits &= ~8;
            }
        }
        if (!(bits & 0x1E)) {
            bits = 0;
        }
    }
    return bits;
}

void func_80064460(s32 x, s32 z, UnkStruct_80064460 *out) {
    SVECTOR pos;
    UnkStruct_80044610 d;
    UnkStruct_80044610 *eye;
    UnkStruct_8006429C *tile;
    s32 bits;
    s32 i;
    s32 j;

    eye = &D_8009F9E4->unk58.unk24;
    d.unk0 = (z << 17) - eye->unk0;
    d.unk4 = -eye->unk4;
    d.unk8 = (x << 17) - eye->unk8;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            tile = D_8009F808[(D_8009F80C->unk24[(z + i) * D_8009F80C->unk4 + x + j] & 0xFFFC) >> 2];
            pos.vx = (d.unk0 + (i << 17)) >> 4;
            pos.vz = (d.unk8 + (j << 17)) >> 4;
            pos.vy = d.unk4 >> 4;
            bits = func_8006429C(tile, pos);
            out->unk0 = 0;
            if (bits & 1) {
                out->unk0 = ((((((((bits & 0x20) >> 2) | ((bits & 0x40) >> 4) | ((bits & 0x200) >> 8)
                                  | ((bits & 0x400) >> 10))
                                 << 4)
                                | (((bits & 0x80) >> 4) | ((bits & 0x100) >> 6) | ((bits & 0x800) >> 10)
                                   | ((bits & 0x1000) >> 12)))
                               << 4)
                              | (((bits & 0x2000) >> 10) | ((bits & 0x4000) >> 12) | ((bits & 0x20000) >> 16)
                                 | ((bits & 0x40000) >> 18)))
                             << 4)
                            | (((bits & 0x8000) >> 12) | ((bits & 0x10000) >> 14) | ((bits & 0x80000) >> 18)
                               | ((bits & 0x100000) >> 20));
                out->unk4 = tile;
                out->unk8 = *(UnkStruct_80064678 *) &pos;
            }
            out++;
        }
    }
}
