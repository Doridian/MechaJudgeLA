#include "common.h"
#include "game/fixed.h"
#include "game/object.h"
#include "A874.h"
#include "4214.h"
#include "A104.h"
#include "A16C.h"
#include "A7CC.h"
#include "190BC.h"
#include "74FE0.h"
#ifdef TARGET_PC
#include "wide.h"
#endif
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/libetc.h"

/* .data */
/* An image func_8001B4A8 loads before the frame's (nothing sets it). */
UnkStruct_800A0520 D_8009AA68 = { NULL, NULL, { 0, 0, 0, 0 } };

/* .sdata */
/* A queue of 20 images for LoadImage (D_800A0520): where the next goes,
   where the next to free is and where the next to load is
   (func_8001B4A8). */
s32 D_8009F218 = 0;
s32 D_8009F21C = 0;
s32 D_8009F220 = 0;
s8 D_8009F224 = -1; /* the frame shown, D_800A06B0's index (func_8001BFE4) */
u8 D_8009F225 = 0; /* how many drawing environments (func_8001BF78) */
u8 D_8009F226 = 0xFF; /* the frame PutDispEnv was last given */

/* .sbss */
static s32 D_8009F5C0; /* which view of two is drawn next: 0 or 1 (func_8001BBAC) */
/* The two frames' buffers (func_8001B2C8): the primitives of 0x34 and 0x1C
   bytes and the ordering tables. */
static UnkStruct_8009F9F0 *D_8009F5C8[2];
static UnkStruct_8009FA90 *D_8009F5D0[2];
static OTTag *D_8009F5D8[2];
static UnkStruct_8009F9F0 *D_8009F5E0; /* the frame being built's: D_8009F5C8[D_8009F600] */
static UnkStruct_8009FA90 *D_8009F5E4; /* D_8009F5D0[D_8009F600] */
static s32 D_8009F5E8; /* D_800A0660's: where the next goes (func_8001BBEC) */
static s32 D_8009F5EC; /* where the next to free is (func_8001B4A8) */
static s32 D_8009F5F0; /* where the next to run is (func_8001B4A8) */
static s32 D_8009F5F4; /* how many 0x34-byte primitives a frame has */
static s32 D_8009F5F8; /* how many 0x1C-byte ones: 0x400 */
static s32 D_8009F5FC; /* the ordering tables' length, less 2 */
static s32 D_8009F600; /* the frame being built: 0 or 1 */
/* Never used by the code: an unused variable of the original's, which the
   layout has (eu's and de's too). */
static s32 D_8009F604;
static u8 D_8009F608; /* func_8001C088's second argument (func_8001BFA8) */

/* .bss */
static UnkStruct_800A0520 D_800A0520[20]; /* (D_8009F218, D_8009F21C, D_8009F220) */
static UnkStruct_800A0660 D_800A0660[4];
/* The two frames' display and drawing environments (func_8001BE68). */
static DISPENV D_800A06B0[2];
static DRAWENV D_800A06E0[2];

/* Commons */
UnkStruct_8009FA90 D_800A63E0[2];
s32 D_8009F9D4; /* 0x100, or 0 when func_8001C034 is not 0 */
/* 4214's: the frame being built's primitives, how far they are filled and
   where they end. */
UnkStruct_8009F9F0 *D_8009F9F0;
UnkStruct_8009F9F0 *D_8009FA28;
UnkStruct_8009FA90 *D_8009FA90;
UnkStruct_8009FA90 *D_8009F9C0;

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

void func_8001A180(UnkStruct_80044610 *v) {
    s32 x;
    s32 y;
    s32 z;
    s32 ax;
    s32 ay; /* then the largest of the three, how far to shift */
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
    ay = LOG2(ay);
    if (ay > 20) {
        ay -= 20;
        x >>= ay;
        y >>= ay;
        z >>= ay;
    } else {
        ay = 20 - ay;
        x <<= ay;
        y <<= ay;
        z <<= ay;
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

/* v scaled by a power of two so that its length (A16C's func_80019F54)
   has its top bit at bit 15; returns the length it had. */
s32 func_8001A644(VECTOR *v) {
    s32 len;
    s32 n;
    s32 shift;

    len = func_80019F54(v);
    n = LOG2(len);
    shift = 15;
    if (n >= 16) {
        shift = n - shift;
        v->vx >>= shift;
        v->vy >>= shift;
        v->vz >>= shift;
    } else {
        shift = shift - n;
        v->vx <<= shift;
        v->vy <<= shift;
        v->vz <<= shift;
    }
    return len;
}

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

/* The two frames' buffers: n primitives of 0x34 bytes, 0x400 of 0x1C and
   ordering tables of otlen + 2 entries. */
void func_8001B2C8(s32 n, s32 otlen) {
    s32 offset;

    D_8009F5F4 = LIMIT(n, n * 8);
    D_8009F5C0 = 0;
    D_8009F5F8 = LIMIT(0x400, 0x2000);
    D_8009F5FC = otlen;
    D_8009F5C8[0] = ALLOC_ARRAY(LIMIT(n, D_8009F5F4), UnkStruct_8009F9F0, 2);
    D_8009F5C8[1] = ALLOC_ARRAY(D_8009F5F4, UnkStruct_8009F9F0, 2);
    D_8009F5D0[0] = ALLOC_ARRAY(D_8009F5F8, UnkStruct_8009FA90, 2);
    D_8009F5D0[1] = ALLOC_ARRAY(D_8009F5F8, UnkStruct_8009FA90, 2);
    D_8009F5D8[0] = ALLOC_SIZES((otlen + 2) * sizeof(OTTag), (otlen + 2) * 4, 2);
    D_8009F5D8[1] = ALLOC_SIZES((otlen + 2) * sizeof(OTTag), (otlen + 2) * 4, 2);
    D_8009F600 = 0;
    D_8009F5E0 = D_8009F9F0 = D_8009F5C8[0];
    D_8009F5E4 = D_8009FA90 = D_8009F5D0[0];
    ClearOTagR(D_8009F5D8[0], D_8009F5FC + 2);
    D_8009FA28 = &D_8009F5E0[D_8009F5F4 - 1];
    D_8009F9C0 = &D_8009F5E4[D_8009F5F8 - 1];
    offset = func_8001C034();
    if (offset != 0) {
        offset = 0x100;
    }
    D_8009F9D4 = 0x100 - offset;
    D_8009F5EC = 0;
    D_8009F5E8 = 0;
    D_8009F5F0 = 0;
}

void func_8001B448(void) {
    func_800181D4(D_8009F5C8[0]);
    func_800181D4(D_8009F5C8[1]);
    func_800181D4(D_8009F5D0[0]);
    func_800181D4(D_8009F5D0[1]);
    func_800181D4(D_8009F5D8[0]);
    func_800181D4(D_8009F5D8[1]);
}

/* The depth a primitive waits with, in its tag's address. */
#ifdef TARGET_PC
#define DEPTH(p) ((s32) ((uintptr_t) getaddr(p) & 0xFFFFFF))
#else
#define DEPTH(p) ((p)->tag & 0xFFFFFF)
#endif

#ifdef TARGET_PC
void port_prims_first(UnkStruct_8009F9F0 **p34, UnkStruct_8009FA90 **p1C) {
    *p34 = D_8009F5E0;
    *p1C = D_8009F5E4;
}

s32 port_prims_depths(void) {
    return D_8009F5FC;
}
#endif

/* The frame's end (arg0 not 0) or a view's (two players: func_8001BBAC):
   the primitives built since the last are sorted into the frame's
   ordering table by the depths they hold in their tags, the queued images
   loaded and the queued calls made, the table drawn; at a frame's end the
   two frames' buffers swap. */
void func_8001B4A8(s32 arg0) {
    UnkStruct_8009F9F0 *p34;
    UnkStruct_8009FA90 *p1C;
    UnkStruct_8009F9F0 *q34;
    UnkStruct_8009FA90 *q1C;
    UnkStruct_8009F9F0 *base34;
    UnkStruct_8009FA90 *base1C;
    OTTag *ot;
    s32 y;
    s32 x;
    s32 hi; /* the deepest, then a depth, then an index of ot */
    s32 lo;
    s32 n;
    s32 shift;
    s32 top;
    u32 e;
    u32 tag;
    s32 d;
    u32 mask;
    UnkStruct_8009FA90 *dr;
    s32 i;
    UnkStruct_800A0660 *call;
    u16 ofs[2];
    RECT rect;

    while (D_8009FA3C != 0) {
        port_idle();
    }
    y = func_8001C034();
    if (y != 0) {
        y = 0x100;
    }
    q34 = p34 = D_8009F9F0 - 1;
    D_8009F9D4 = 0x100 - y;
    base34 = D_8009F5E0;
    base1C = D_8009F5E4;
    q1C = p1C = D_8009FA90 - 1;
    if (p34 < base34 && p1C < base1C) {
        return;
    }
    hi = -0x400000;
    lo = 0x400000;
    while (q34 >= base34) {
        s32 d = DEPTH(&q34->g4);

        q34--;
        if (d != 0) {
            if (hi < d) {
                hi = d;
            }
            if (d < lo) {
                lo = d;
            }
        }
    }
    while (q1C >= base1C) {
        s32 d = DEPTH(&q1C->tpage);

        q1C--;
        if (d != 0) {
            if (hi < d) {
                hi = d;
            }
            if (d < lo) {
                lo = d;
            }
        }
    }
    n = hi - 1;
    n = (D_8009F5FC + n - lo) / D_8009F5FC;
    shift = 1;
    if (n != 0) {
        shift = 32 - Lzc(n);
    }
    if (hi != -0x400000) {
        top = ((hi - lo) >> shift) + 1;
    } else {
        top = 0;
    }
    mask = 0xFFFFFF;
    ot = D_8009F5D8[D_8009F600];
#ifdef TARGET_PC
    /* (the same through addPrim: a link is a pointer) */
    for (; p1C >= base1C; p1C--) {
        hi = DEPTH(&p1C->tpage);
        if (hi != 0) {
            hi = ((hi - lo) >> shift) + 1;
        }
        addPrim(&ot[hi], p1C);
    }
    for (; p34 >= base34; p34--) {
        hi = DEPTH(&p34->g4);
        if (hi != 0) {
            hi = ((hi - lo) >> shift) + 1;
        }
        addPrim(&ot[hi], p34);
    }
#else
    while (p1C >= base1C) {
        tag = p1C->tpage.tag;
        hi = tag & mask;
        tag ^= hi;
        if (hi != 0) {
            hi -= lo;
            hi >>= shift;
            hi++;
        }
        e = ot[hi];
        d = e & mask;
        e ^= d;
        p1C->tpage.tag = tag | d;
        ot[hi] = e | ((u32) p1C & mask);
        p1C--;
    }
    while (p34 >= base34) {
        tag = p34->g4.tag;
        hi = tag & mask;
        tag ^= hi;
        if (hi != 0) {
            hi -= lo;
            hi >>= shift;
            hi++;
        }
        e = ot[hi];
        d = e & mask;
        e ^= d;
        p34->g4.tag = tag | d;
        ot[hi] = e | ((u32) p34 & mask);
        p34--;
    }
#endif
    if (D_8009FA0C >= 2 || arg0 != 0) {
        x = 0;
        if (arg0 == 0 && D_8009F5C0 != 0) {
            x = 0xA0;
        }
        rect.x = x;
        rect.y = y;
        rect.w = arg0 != 0 ? 0x140 : 0xA0;
#if VERSION_US
        rect.h = 240;
#else
        rect.h = 256;
#endif
        dr = D_800A63E0;
        SetDrawArea(&dr->area, &rect);
        addPrim(&ot[top + 1], &dr->area);
        dr++;
        ofs[0] = x;
        ofs[1] = y;
        SetDrawOffset(&dr->offset, ofs);
        addPrim(&ot[top + 1], &dr->offset);
    }
    while (D_8009F21C != D_8009F220) {
        if (D_800A0520[D_8009F21C].unk4 != NULL) {
            func_80029650(D_800A0520[D_8009F21C].unk4);
        }
        if (++D_8009F21C >= 20) {
            D_8009F21C = 0;
        }
    }
    while (D_8009F220 != D_8009F218) {
        LoadImage(&D_800A0520[D_8009F220].unk8, D_800A0520[D_8009F220].unk0);
        DrawSync(0);
        if (++D_8009F220 >= 20) {
            D_8009F220 = 0;
        }
    }
    if (D_8009AA68.unk0 != NULL) {
        LoadImage(&D_8009AA68.unk8, D_8009AA68.unk0);
        DrawSync(0);
        if (D_8009AA68.unk4 != NULL) {
            func_80029650(D_8009AA68.unk4);
        }
        D_8009AA68.unk0 = NULL;
    }
    if (arg0 != 0 || D_8009F5C0 == 0 || D_8009FA0C == 1) {
        while (D_8009F5EC != D_8009F5F0) {
            if (D_800A0660[D_8009F5EC].unk4 != NULL) {
                func_80029650(D_800A0660[D_8009F5EC].unk4);
            }
            if (++D_8009F5EC >= 4) {
                D_8009F5EC = 0;
            }
        }
        while (D_8009F5F0 != D_8009F5E8) {
            call = &D_800A0660[D_8009F5F0];
            func_800861E4(call->unk0, call->unk8, call->unkC, call->unk10);
            DrawSync(0);
            if (++D_8009F5F0 >= 4) {
                D_8009F5F0 = 0;
            }
        }
    }
    hi = top + 1;
    DrawSync(0);
#ifdef TARGET_PC
    port_wide_draw(lo, shift, arg0 == 0 && D_8009FA0C >= 2);
#endif
    DrawOTag(&ot[hi]);
    if (arg0 != 0) {
        port_step();
        D_8009FA3C = 1;
    }
    i = 1 - D_8009F600;
    D_8009F600 = i;
    D_8009F9F0 = D_8009F5E0 = D_8009F5C8[i];
    D_8009FA90 = D_8009F5E4 = D_8009F5D0[i];
    D_8009FA28 = &D_8009F5E0[D_8009F5F4 - 1];
    D_8009F9C0 = &D_8009F5E4[D_8009F5F8 - 1];
    ClearOTagR(D_8009F5D8[i], D_8009F5FC + 2);
}

#ifdef TARGET_PC
/* (port_fast_loads) What a frame's end does for a load, the images queued
   loaded, with nothing drawn and nothing new shown. */
void port_load_images(void) {
    UnkStruct_8009F9F0 *p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;

    setcode(&p->rect, 0x60);
    setaddr(&p->rect, 0);
    setlen(&p->rect, 3);
    setRGB0(&p->rect, 0, 0, 0);
    p->rect.x0 = p->rect.y0 = p->rect.w = p->rect.h = 0;
    func_8001B4A8(1);
    D_8009FA3C = 0;
}
#endif

#if VERSION_US
void func_8001BBAC(void) {
#else
void func_8001BBAC(s32 view) {
#endif
    func_8001B4A8(0);
    if (++D_8009F5C0 >= 2) {
        D_8009F5C0 = 0;
    }
}

void func_8001BBEC(struct UnkStruct_80029650 *arg0, UnkStruct_800861E4 *picture, s32 arg2, s32 arg3, u8 arg4) {
    s32 i;

    i = D_8009F5E8;
    D_800A0660[i].unk8 = arg4;
    D_800A0660[i].unk4 = arg0;
    D_800A0660[i].unk0 = picture;
    D_800A0660[i].unkC = arg2;
    D_800A0660[i].unk10 = arg3;
    if (++D_8009F5E8 >= 4) {
        D_8009F5E8 = 0;
    }
}

/* r, g and b as 0xRRGGBB. */
s32 func_8001BC44(u8 r, u8 g, u8 b) {
    return (r << 16) | (g << 8) | b;
}

/* A 0xRRGGBB colour's components times scale. */
void func_8001BC64(u32 colour, s32 scale, UnkStruct_80044610 *out) {
    out->unk0 = ((colour >> 16) & 0xFF) * scale;
    out->unk4 = ((colour >> 8) & 0xFF) * scale;
    out->unk8 = (colour & 0xFF) * scale;
}

/* A 0xRRGGBB colour's components, 0x10000 = 1. */
void func_8001BCA4(u32 colour, UnkStruct_80044610 *out) {
    out->unk0 = colour & 0xFF0000;
    out->unk4 = ((colour >> 8) & 0xFF) << 16;
    out->unk8 = (colour & 0xFF) << 16;
}

void func_8001BCD0(u32 colour, s32 scale, UnkStruct_80044610 *out) {
    out->unk0 += ((colour >> 16) & 0xFF) * scale;
    out->unk4 += ((colour >> 8) & 0xFF) * scale;
    out->unk8 += (colour & 0xFF) * scale;
}

void func_8001BD2C(u32 colour, UnkStruct_80044610 *out) {
    out->unk0 += colour & 0xFF0000;
    out->unk4 += ((colour >> 8) & 0xFF) << 16;
    out->unk8 += (colour & 0xFF) << 16;
}

/* func_8001BCA4's components back to 0xRRGGBB, each at most 0xFF. */
s32 func_8001BD70(UnkStruct_8001BD70 *c) {
    u32 r;
    u32 g;
    u32 b;

    r = c->unk2;
    if (r >> 8) {
        r = 0xFF;
    }
    g = c->unk6;
    if (g >> 8) {
        g = 0xFF;
    }
    b = c->unkA;
    if (b >> 8) {
        b = 0xFF;
    }
    return func_8001BC44(r, g, b);
}

/* A 15-bit colour as 0xRRGGBB. */
s32 func_8001BDE4(u16 colour) {
    u32 r;
    u32 g;
    u32 b;

    r = (colour >> 10) & 0x1F;
    r = (r << 3) | (r >> 2);
    g = (colour >> 5) & 0x1F;
    g = (g << 3) | (g >> 2);
    b = colour & 0x1F;
    b = (b << 3) | (b >> 2);
    return func_8001BC44(r, g, b);
}

void func_8001BE40(void) {
}

void func_8001BE48(void) {
}

void func_8001BE50(void) {
}

void func_8001BE58(void) {
}

void func_8001BE60(void) {
}

/* The display's set up: two frames of 320 by 240, one above the other. */
s32 func_8001BE68(void) {
    s32 i;

    ResetGraph(0);
    SetDispMask(0);
    SetGraphDebug(0);
#if VERSION_US
    SetDefDrawEnv(&D_800A06E0[0], 0, 0, 320, 240);
    SetDefDrawEnv(&D_800A06E0[1], 0, 256, 320, 240);
    SetDefDispEnv(&D_800A06B0[0], 0, 0, 320, 240);
    SetDefDispEnv(&D_800A06B0[1], 0, 256, 320, 240);
#else
    /* PAL: 256 lines, shown from the 22nd */
    SetDefDrawEnv(&D_800A06E0[0], 0, 0, 320, 256);
    SetDefDrawEnv(&D_800A06E0[1], 0, 256, 320, 256);
    setRECT(&D_800A06B0[0].disp, 0, 0, 320, 256);
    setRECT(&D_800A06B0[0].screen, 0, 22, 0, 256);
    D_800A06B0[0].isrgb24 = 0;
    D_800A06B0[0].isinter = 0;
    D_800A06B0[0].pad0 = 0;
    D_800A06B0[0].pad1 = 0;
    setRECT(&D_800A06B0[1].disp, 0, 256, 320, 256);
    setRECT(&D_800A06B0[1].screen, 0, 22, 0, 256);
    D_800A06B0[1].isrgb24 = 0;
    D_800A06B0[1].isinter = 0;
    D_800A06B0[1].pad0 = 0;
    D_800A06B0[1].pad1 = 0;
#endif
    D_800A06E0[0].ofs[0] = 0;
    D_800A06E0[0].ofs[1] = 0;
    D_800A06E0[1].ofs[0] = 0;
    D_800A06E0[1].ofs[1] = 256;
    for (i = 0; i < D_8009F225; i++) {
        D_800A06E0[i].dtd = 1;
    }
    SetDispMask(1);
    D_8009F608 = 1;
    return 0;
}

s32 func_8001BF78(void) {
#if VERSION_US
    SetVideoMode(0); /* NTSC */
#else
    SetVideoMode(1); /* PAL */
#endif
    D_8009F225 = 2;
    return func_8001BE68();
}

void func_8001BFA8(void) {
    func_8001C088((1 - D_8009F224) & 0xFF, D_8009F608);
}

void func_8001BFD8(u8 arg0) {
    D_8009F608 = arg0;
}

s32 func_8001BFE4(void) {
    s32 ret;

    if (D_8009F224 < 0) {
        ret = 0xF;
    } else {
        D_8009F226 = D_8009F224;
        PutDispEnv(&D_800A06B0[D_8009F224]);
        ret = 0;
    }
    return ret;
}

u8 func_8001C034(void) {
    return D_8009F224;
}

/* The drawing environments' background colour, 0xRRGGBB. */
void func_8001C040(u32 colour) {
    s32 i;

    for (i = 0; i < D_8009F225; i++) {
        D_800A06E0[i].r0 = colour >> 16;
        D_800A06E0[i].g0 = colour >> 8;
        D_800A06E0[i].b0 = colour;
    }
}

void func_8001C088(s32 index, u8 isbg) {
    s32 i;

    D_8009F224 = index;
    if (isbg) {
        for (i = 0; i < D_8009F225; i++) {
            D_800A06E0[i].isbg = 1;
        }
    } else {
        for (i = 0; i < D_8009F225; i++) {
            D_800A06E0[i].isbg = 0;
        }
    }
    PutDrawEnv(&D_800A06E0[D_8009F224]);
}
