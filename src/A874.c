#include "common.h"
#include "game/fixed.h"
#include "game/object.h"
#include "A874.h"
#include "4214.h"
#include "A104.h"
#include "A16C.h"
#include "A7CC.h"
#include "psyq/libgte.h"

/* The length of (vec[0], vec[1]), approximated without a square root. */
s32 func_8001A074(s32 *vec) {
    s32 a;
    s32 b;
    s32 sum;

    a = vec[0];
    if (a < 0) {
        a = -a;
    }
    b = vec[1];
    if (b < 0) {
        b = -b;
    }
    if (a < b) {
        a ^= b;
        b ^= a;
        a ^= b;
    }
    if ((a >> 1) < b) {
        sum = a + b;
        sum = (sum << 6) + (sum << 3) + (sum << 1) + a + (b << 5);
        b = a - b;
        a = sum >> 7;
    }
    return a + (b >> 2) - (b >> 6);
}

s32 func_8001A100(UnkStruct_80044610 *arg0) {
    s32 planar[2];

    planar[0] = func_8001A074(&arg0->unk0);
    planar[1] = arg0->unk8;
    return func_8001A074(planar);
}

s32 func_8001A13C(UnkStruct_80044610 *a, UnkStruct_80044610 *b) {
    s32 delta[2];

    delta[0] = a->unk8 - b->unk8;
    delta[1] = a->unk0 - b->unk0;
    return func_8001A074(delta);
}

#ifdef NON_MATCHING
/* 11 differing words (us 11, eu 11, de 11): n in $v1, the original's in $a0 */
void func_8001A180(UnkStruct_80044610 *v) {
    s32 n;
    s32 x;
    s32 y;
    s32 z;
    s32 ax;
    s32 ay;
    s32 az;
    s32 a;
    s32 b;
    s32 c;
    s32 scale;

    x = v->unk0;
    y = v->unk4;
    z = v->unk8;
    ax = x;
    ay = y;
    az = z;
    if (x < 0) {
        ax = -x;
    }
    if (y < 0) {
        ay = -y;
    }
    if (z < 0) {
        az = -z;
    }
    ay = ay - (((ay - ax) >> 31) & (ay - ax));
    ay = az - (((az - ay) >> 31) & (az - ay));
    n = (ay != 0) ? 31 - Lzc(ay) : 0;
    if (n > 20) {
        n -= 20;
        x >>= n;
        y >>= n;
        z >>= n;
    } else {
        n = 20 - n;
        x <<= n;
        y <<= n;
        z <<= n;
    }
    a = MUL_FIXED16(x, x);
    b = MUL_FIXED16(y, y);
    c = MUL_FIXED16(z, z);
    a = a + b + c;
    if (a > 0) {
        scale = func_80019904(a);
        v->unk0 = MUL_FIXED16(x, scale);
        v->unk4 = MUL_FIXED16(y, scale);
        v->unk8 = MUL_FIXED16(z, scale);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/A874", func_8001A180);
#endif


/* v scaled to length 1.0 (0x10000); returns the length it had. */
s32 func_8001A314(UnkStruct_80044610 *v) {
    s32 x;
    s32 y;
    s32 z;
    s32 ax;
    s32 ay;
    s32 az;
    s32 m;
    s32 a;
    s32 b;
    s32 c;
    s32 r;
    s32 len;
    u32 scale;

    x = v->unk0;
    y = v->unk4;
    z = v->unk8;
    ax = x;
    ay = y;
    az = z;
    if (x < 0) {
        ax = -x;
    }
    if (y < 0) {
        ay = -y;
    }
    if (z < 0) {
        az = -z;
    }
    m = ay - (((ay - ax) >> 31) & (ay - ax));
    m = az - (((az - m) >> 31) & (az - m));
    if (m < 0x200) {
        x <<= 10;
        y <<= 10;
        z <<= 10;
    } else if (m > 0x800000) {
        x >>= 10;
        y >>= 10;
        z >>= 10;
    }
    a = MUL_FIXED16(x, x);
    b = MUL_FIXED16(y, y);
    c = MUL_FIXED16(z, z);
    r = SquareRoot12(a + b + c);
    len = r * 4;
    if (len >= 2) {
        scale = 0x80000000U / (len >> 1);
        v->unk0 = MUL_FIXED16(x, scale);
        v->unk4 = MUL_FIXED16(y, scale);
        v->unk8 = MUL_FIXED16(z, scale);
    }
    if (m < 0x200) {
        len >>= 10;
    } else if (m > 0x800000) {
        len = r << 12;
    }
    return len;
}

s32 func_8001A4E8(UnkStruct_80044610 *a, UnkStruct_80044610 *b) {
    s32 x;
    s32 y;
    s32 z;

    x = a->unk0 - b->unk0;
    if (x < 0) {
        x = -x;
    }
    y = a->unk4 - b->unk4;
    if (y < 0) {
        y = -y;
    }
    z = a->unk8 - b->unk8;
    if (z < 0) {
        z = -z;
    }
    if (x < y) {
        x ^= y;
        y ^= x;
        x ^= y;
    }
    if (x < z) {
        x ^= z;
        z ^= x;
        x ^= z;
    }
    y += z;
    return x + (y >> 2);
}

/* (vec[0], vec[1]) turned by angle (4096 to the turn). */
void func_8001A578(s32 angle, s32 *vec) {
    s32 a;
    s32 b;
    s32 x;

    func_8001846C(angle, &a, &b);
    x = vec[0];
    vec[0] = MUL_FIXED16(b, x) - MUL_FIXED16(a, vec[1]);
    vec[1] = MUL_FIXED16(a, x) + MUL_FIXED16(b, vec[1]);
}

#ifdef NON_MATCHING
/* 35 differing words (us 35, eu 35, de 35): the original keeps n = 0 a block of its own */
/* v scaled by a power of two so that its length (A16C's func_80019F54)
   has its top bit at bit 15; returns the length it had. */
s32 func_8001A644(VECTOR *v) {
    s32 len;
    s32 n;
    s32 shift;

    len = func_80019F54(v);
    if (len != 0) {
        n = 31 - Lzc(len);
    } else {
        n = 0;
    }
    if (n >= 16) {
        shift = n - 15;
        v->vx >>= shift;
        v->vy >>= shift;
        v->vz >>= shift;
    } else {
        shift = 15 - n;
        v->vx <<= shift;
        v->vy <<= shift;
        v->vz <<= shift;
    }
    return len;
}
#else
INCLUDE_ASM("asm/nonmatchings/A874", func_8001A644);
#endif


void func_8001A6F8(UnkStruct_80044610 *a, UnkStruct_80044610 *b) {
    s32 t;

    t = b->unk0;
    b->unk0 = (t * 3 + a->unk0) >> 2;
    t = b->unk4;
    b->unk4 = (t * 3 + a->unk4) >> 2;
    t = b->unk8;
    b->unk8 = (t * 3 + a->unk8) >> 2;
}

s32 func_8001A750(UnkStruct_80044610 *a, UnkStruct_80044610 *b) {
    s32 x;
    s32 z;

    x = a->unk0 - b->unk0;
    if (x < 0) {
        x = -x;
    }
    z = a->unk8 - b->unk8;
    if (z < 0) {
        z = -z;
    }
    return x + z - (((((x - z) >> 31) & (x - z)) + z) >> 1);
}

/* (vec[0], vec[1]) scaled to length 1.0 (0x10000); returns the length it
   had. */
s32 func_8001A7AC(s32 *vec) {
    s32 len;

    len = SquareRoot12(func_8001A030(vec)) << 2;
    if (len >= 2) {
        func_8001ABE0(0x80000000U / (len >> 1), vec);
    }
    return len;
}

void func_8001A81C(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out) {
    s32 x;
    s32 y;
    s32 z;
    s32 a;
    s32 b;
    s32 c;

    x = in->unk0;
    y = in->unk4;
    z = in->unk8;
    a = MUL_FIXED16(x, m->unk0[0].unk0);
    b = MUL_FIXED16(y, m->unk0[1].unk0);
    c = MUL_FIXED16(z, m->unk0[2].unk0);
    out->unk0 = a + b + c;
    a = MUL_FIXED16(x, m->unk0[0].unk4);
    b = MUL_FIXED16(y, m->unk0[1].unk4);
    c = MUL_FIXED16(z, m->unk0[2].unk4);
    out->unk4 = a + b + c;
    a = MUL_FIXED16(x, m->unk0[0].unk8);
    b = MUL_FIXED16(y, m->unk0[1].unk8);
    c = MUL_FIXED16(z, m->unk0[2].unk8);
    out->unk8 = a + b + c;
}

void func_8001A970(UnkStruct_8009AA38 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out) {
    s32 x;
    s32 y;
    s32 z;
    s32 a;
    s32 b;
    s32 c;

    x = in->unk0;
    y = in->unk4;
    z = in->unk8;
    a = MUL_FIXED16(x, m->unk0.unk0[0].unk0);
    b = MUL_FIXED16(y, m->unk0.unk0[1].unk0);
    c = MUL_FIXED16(z, m->unk0.unk0[2].unk0);
    out->unk0 = a + b + c;
    a = MUL_FIXED16(x, m->unk0.unk0[0].unk4);
    b = MUL_FIXED16(y, m->unk0.unk0[1].unk4);
    c = MUL_FIXED16(z, m->unk0.unk0[2].unk4);
    out->unk4 = a + b + c;
    a = MUL_FIXED16(x, m->unk0.unk0[0].unk8);
    b = MUL_FIXED16(y, m->unk0.unk0[1].unk8);
    c = MUL_FIXED16(z, m->unk0.unk0[2].unk8);
    out->unk8 = a + b + c;
    out->unk0 += m->unk24.unk0;
    out->unk4 += m->unk24.unk4;
    out->unk8 += m->unk24.unk8;
}

s32 func_8001AB00(UnkStruct_80044610 *a, UnkStruct_80044610 *b) {
    return MUL_FIXED16(a->unk0, b->unk0) + MUL_FIXED16(a->unk4, b->unk4) + MUL_FIXED16(a->unk8, b->unk8);
}

void func_8001AB78(s32 scale, UnkStruct_80044610 *v) {
    v->unk0 = MUL_FIXED16(v->unk0, scale);
    v->unk4 = MUL_FIXED16(v->unk4, scale);
    v->unk8 = MUL_FIXED16(v->unk8, scale);
}

void func_8001ABE0(s32 scale, s32 *v) {
    v[0] = MUL_FIXED16(v[0], scale);
    v[1] = MUL_FIXED16(v[1], scale);
}

void func_8001AC28(UnkStruct_80044610 *a, UnkStruct_80044610 *b, s32 scale, UnkStruct_80044610 *out) {
    out->unk0 = a->unk0 + MUL_FIXED16(b->unk0, scale);
    out->unk4 = a->unk4 + MUL_FIXED16(b->unk4, scale);
    out->unk8 = a->unk8 + MUL_FIXED16(b->unk8, scale);
}

/* The same as func_8001AC28. */
void func_8001ACA4(UnkStruct_80044610 *a, UnkStruct_80044610 *b, s32 scale, UnkStruct_80044610 *out) {
    out->unk0 = a->unk0 + MUL_FIXED16(b->unk0, scale);
    out->unk4 = a->unk4 + MUL_FIXED16(b->unk4, scale);
    out->unk8 = a->unk8 + MUL_FIXED16(b->unk8, scale);
}

void func_8001AD20(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out) {
    out->unk0 = MUL_FIXED16(b->unk8, a->unk4) - MUL_FIXED16(b->unk4, a->unk8);
    out->unk4 = MUL_FIXED16(b->unk0, a->unk8) - MUL_FIXED16(b->unk8, a->unk0);
    out->unk8 = MUL_FIXED16(b->unk4, a->unk0) - MUL_FIXED16(b->unk0, a->unk4);
}

void func_8001AE14(UnkStruct_800188D0 *m, UnkStruct_80044610 *in, UnkStruct_80044610 *out) {
    s32 x;
    s32 y;
    s32 z;

    x = in->unk0 >> 2;
    y = in->unk4 >> 2;
    z = in->unk8 >> 2;
    out->unk0 = (x * (m->unk0[0].unk0 >> 2) + y * (m->unk0[0].unk4 >> 2) + z * (m->unk0[0].unk8 >> 2)) >> 12;
    out->unk4 = (x * (m->unk0[1].unk0 >> 2) + y * (m->unk0[1].unk4 >> 2) + z * (m->unk0[1].unk8 >> 2)) >> 12;
    out->unk8 = (x * (m->unk0[2].unk0 >> 2) + y * (m->unk0[2].unk4 >> 2) + z * (m->unk0[2].unk8 >> 2)) >> 12;
}

s32 func_8001AF08(SVECTOR *v) {
    s32 a;
    s32 b;
    s32 c;

    a = v->vx;
    if (a < 0) {
        a = -a;
    }
    b = v->vy;
    if (b < 0) {
        b = -b;
    }
    c = v->vz;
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
    return (a << 4) + (b << 2);
}

void func_8001AF84(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n) {
    s32 m0;
    s32 m1;
    s32 m2;
    s32 m3;
    s32 m4;
    s32 m5;
    s32 m6;
    s32 m7;
    s32 m8;
    s32 tx;
    s32 ty;
    s32 tz;
    s32 x;
    s32 y;
    s32 z;

    if (n <= 0) {
        return;
    }
    m0 = m->unk0.unk0[0].unk0 >> 4;
    m1 = m->unk0.unk0[0].unk4 >> 4;
    m2 = m->unk0.unk0[0].unk8 >> 4;
    m3 = m->unk0.unk0[1].unk0 >> 4;
    m4 = m->unk0.unk0[1].unk4 >> 4;
    m5 = m->unk0.unk0[1].unk8 >> 4;
    m6 = m->unk0.unk0[2].unk0 >> 4;
    m7 = m->unk0.unk0[2].unk4 >> 4;
    m8 = m->unk0.unk0[2].unk8 >> 4;
    tx = m->unk24.unk0 >> 4;
    ty = m->unk24.unk4 >> 4;
    tz = m->unk24.unk8 >> 4;
    do {
        x = in->vx;
        y = in->vy;
        z = in->vz;
        out->vx = ((x * m0 + y * m3 + z * m6) >> 12) + tx;
        out->vy = ((x * m1 + y * m4 + z * m7) >> 12) + ty;
        out->vz = ((x * m2 + y * m5 + z * m8) >> 12) + tz;
        in++;
        out++;
        n--;
    } while (n != 0);
}

void func_8001B148(UnkStruct_8009AA38 *m, SVECTOR *in, SVECTOR *out, s32 n) {
    s32 m0;
    s32 m1;
    s32 m2;
    s32 m3;
    s32 m4;
    s32 m5;
    s32 m6;
    s32 m7;
    s32 m8;
    s32 x;
    s32 y;
    s32 z;

    if (n <= 0) {
        return;
    }
    m0 = m->unk0.unk0[0].unk0 >> 4;
    m1 = m->unk0.unk0[0].unk4 >> 4;
    m2 = m->unk0.unk0[0].unk8 >> 4;
    m3 = m->unk0.unk0[1].unk0 >> 4;
    m4 = m->unk0.unk0[1].unk4 >> 4;
    m5 = m->unk0.unk0[1].unk8 >> 4;
    m6 = m->unk0.unk0[2].unk0 >> 4;
    m7 = m->unk0.unk0[2].unk4 >> 4;
    m8 = m->unk0.unk0[2].unk8 >> 4;
    do {
        x = in->vx;
        y = in->vy;
        z = in->vz;
        out->vx = (x * m0 + y * m3 + z * m6) >> 12;
        out->vy = (x * m1 + y * m4 + z * m7) >> 12;
        out->vz = (x * m2 + y * m5 + z * m8) >> 12;
        in++;
        out++;
        n--;
    } while (n != 0);
}

INCLUDE_ASM("asm/nonmatchings/A874", func_8001B2C8);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001B448);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001B4A8);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BBAC);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BBEC);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BC44);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BC64);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BCA4);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BCD0);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BD2C);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BD70);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BDE4);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BE40);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BE48);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BE50);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BE58);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BE60);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BE68);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BF78);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BFA8);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BFD8);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001BFE4);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001C034);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001C040);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001C088);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001C148);

INCLUDE_ASM("asm/nonmatchings/A874", func_8001C214);
