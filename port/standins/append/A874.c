/* MechaJudgeLA: A874's functions that src/A874.c has only as INCLUDE_ASM or
   as a near miss that a 64-bit host can't use, at the end of its translation
   unit (they need its statics); port/tools/exe_data.py defines
   PORT_STANDIN_<name> for those still missing there.  From src/A874.c's near
   misses, which behave as the original's code does. */

#ifdef PORT_STANDIN_func_8001A180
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
    if (ay != 0) {
        n = 31 - Lzc(ay);
    } else {
        n = 0;
    }
    if (n > 20) {
        ay = n - 20;
        x >>= ay;
        y >>= ay;
        z >>= ay;
    } else {
        ay = 20;
        ay -= n;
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
#endif

#ifdef PORT_STANDIN_func_8001B4A8
/* The frame's end (arg0 not 0) or a view's, as src/A874.c says; the depth a
   primitive waits with is in its tag's address (setaddr), and the ordering
   table's links are addresses, which on the PlayStation both fit in 24
   bits. */
#define DEPTH(p) ((s32) ((uintptr_t) getaddr(p) & 0xFFFFFF))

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
    s32 hi;
    s32 lo;
    s32 d;
    s32 n;
    s32 shift;
    s32 top;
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
    D_8009F9D4 = 0x100 - y;
    base34 = D_8009F5E0;
    base1C = D_8009F5E4;
    p34 = D_8009F9F0 - 1;
    p1C = D_8009FA90 - 1;
    q34 = p34;
    q1C = p1C;
    if (p34 < base34 && p1C < base1C) {
        return;
    }
    hi = -0x400000;
    lo = 0x400000;
    while (q34 >= base34) {
        d = DEPTH(&(q34--)->g4);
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
        d = DEPTH(&(q1C--)->tpage);
        if (d != 0) {
            if (hi < d) {
                hi = d;
            }
            if (d < lo) {
                lo = d;
            }
        }
    }
    n = ((hi - 1) - lo + D_8009F5FC) / D_8009F5FC;
    shift = 1;
    if (n != 0) {
        shift = 32 - Lzc(n);
    }
    if (hi != -0x400000) {
        top = ((hi - lo) >> shift) + 1;
    } else {
        top = 0;
    }
    ot = D_8009F5D8[D_8009F600];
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
        SetDrawArea(&D_800A63E0[0].area, &rect);
        addPrim(&ot[top + 1], &D_800A63E0[0]);
        ofs[0] = x;
        ofs[1] = y;
        SetDrawOffset(&D_800A63E0[1].offset, ofs);
        addPrim(&ot[top + 1], &D_800A63E0[1]);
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
            func_800861E4((UnkStruct_800861E4 *) (uintptr_t) call->unk0, call->unk8, call->unkC, call->unk10);
            DrawSync(0);
            if (++D_8009F5F0 >= 4) {
                D_8009F5F0 = 0;
            }
        }
    }
    DrawSync(0);
    DrawOTag(&ot[top + 1]);
    if (arg0 != 0) {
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
#endif

#ifdef PORT_STANDIN_func_8001C148
/* A rectangle of a colour, semi-transparent with arg4, after a texture page
   of 0. */
void func_8001C148(u8 r, u8 g, u8 b, UnkStruct_8001C214 *rect, u8 arg4) {
    UnkStruct_8009FA90 *p;

    p = D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90;
    setaddr(&p->tpage, 0);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE1000000;
    p = D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90;
    p->tile.tag.code = 0x60;
    setaddr(&p->tile, 0);
    setlen(&p->tile, 3);
    if (arg4) {
        p->tile.tag.code = 0x62;
    }
    p->tile.tag.r0 = r;
    p->tile.tag.g0 = g;
    p->tile.tag.b0 = b;
    p->tile.unk8.unk0[0] = rect->unk0[0];
    p->tile.unk8.unk0[1] = rect->unk0[1];
}
#endif
