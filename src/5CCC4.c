/* 5CCC4: spheres (func_8006C84C, 48F14's shields) and the rings of kind
   0x5C (func_8006E814, 5F2F0's func_8006EB80 makes them). */
#include "common.h"
#include "5CCC4.h"
#include "game/player.h"
#include "text0.h"
#include "4214.h"
#include "2B10C.h"
#include "30BD0.h"
#include "51FD8.h"
#include "A874.h"
#include "5F2F0.h"

UnkStruct_8009B214 D_8009B214[8] = {
    { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, { 1, 0, 1 }, { 1, 1, 0 }, { 1, 1, 1 }, { 0, 1, 0 }, { 0, 1, 1 },
};

void func_8006C4C4(UnkStruct_8009FA08 *verts, s16 step, s16 squash) {
    s32 sinA;
    s32 cosA;
    s32 sinB;
    s32 cosB;
    s16 fall;
    s16 height;
    s16 a;
    s16 b;
    s32 n;

    n = 0;
    if (squash) {
        height = 0x800;
        fall = 0x800 / (0x400 / step);
        verts[n].in.vx = 0;
        verts[n].in.vy = 0x800;
        verts[n].in.vz = 0;
    } else {
        verts[n].in.vx = 0;
        verts[n].in.vy = 0x1000;
        verts[n].in.vz = 0;
    }
    n++;
    for (a = step; a <= 0x400; a += step) {
        func_8001846C(a, &sinA, &cosA);
        sinA >>= 4;
        cosA >>= 4;
        if (squash) {
            for (b = 0; b <= 0x200; b += step) {
                func_8001846C(b, &sinB, &cosB);
                sinB >>= 4;
                cosB >>= 4;
                verts[n].in.vx = (sinA * sinB) >> 12;
                verts[n].in.vy = (height * cosA) >> 12;
                verts[n].in.vz = (sinA * cosB) >> 12;
                n++;
            }
            height += fall;
        } else {
            for (b = 0; b <= 0x200; b += step) {
                func_8001846C(b, &sinB, &cosB);
                sinB >>= 4;
                cosB >>= 4;
                verts[n].in.vx = (sinA * sinB) >> 12;
                verts[n].in.vy = (0x1000 * cosA) >> 12;
                verts[n].in.vz = (sinA * cosB) >> 12;
                n++;
            }
        }
    }
}

void func_8006C768(UnkStruct_8006C768 *faces, s16 n, s16 arg2, s16 count) {
    s32 face;
    s32 upper;
    s32 lower;
    s32 i;

    face = 0;
    upper = 1;
    lower = 1;
    for (i = 0; i < n - 1; i++) {
        faces[face].unk0 = 3;
        faces[face].unk1[0] = 0;
        faces[face].unk1[1] = lower++;
        faces[face].unk1[2] = lower;
        face++;
    }
    lower = upper + n;
    while (lower < count) {
        for (i = 0; i < n - 1; i++) {
            faces[face].unk0 = 4;
            faces[face].unk1[0] = upper++;
            faces[face].unk1[1] = lower++;
            faces[face].unk1[2] = lower;
            faces[face].unk1[3] = upper;
            face++;
        }
        lower++;
        upper++;
    }
}

UnkStruct_8006C84C *func_8006C84C(s16 step, u8 flags) {
    UnkStruct_8006C84C *sphere;
    s32 angle;
    s32 rings;
    s32 n;
    s32 count;

    if (step <= 0 || step > 0x200) {
        angle = 0x200;
    } else {
        angle = 0x200 / (0x200 / step);
    }
    rings = 0x200 / angle;
    n = rings + 1;
    count = n * 2 - 1;
    sphere = ALLOC(UnkStruct_8006C84C, 1);
    if (sphere == NULL) {
        return NULL;
    }
    sphere->unkC = n * 2 - 2;
    sphere->unkD = rings;
    sphere->unkA = n * (n * 2 - 2) + 1;
    sphere->unk8 = n - 1 + rings * (n * 2 - 3);
    sphere->unk0 = ALLOC_ARRAY(sphere->unkA, UnkStruct_8009FA08, 1);
    if (sphere->unk0 == NULL) {
        func_800181D4(sphere);
        return NULL;
    }
    sphere->unk4 = ALLOC_ARRAY(sphere->unk8, UnkStruct_8006C768, 1);
    if (sphere->unk4 == NULL) {
        func_800181D4(sphere->unk0);
        func_800181D4(sphere);
        return NULL;
    }
    sphere->unk18 = flags;
    if (flags & 1) {
        sphere->unkC >>= 1;
    }
    sphere->unk10 = D_8009FA08;
    sphere->unk14 = D_8009FA1C;
    func_8006C4C4(sphere->unk0, angle, flags & 0x10);
    func_8006C768(sphere->unk4, n, count, sphere->unkA);
    return sphere;
}

void func_8006CA68(UnkStruct_8006C84C *sphere) {
    func_800181D4(sphere->unk0);
    func_800181D4(sphere->unk4);
    func_800181D4(sphere);
}

void func_8006CAAC(UnkStruct_8009FA08 *out, UnkStruct_8009FA08 *in, s16 count, UnkStruct_8006CAAC *way, s16 index) {
    s32 i;
    s32 first;

    first = index * count;
    for (i = 0; i < count; i++) {
        (out + first)[i].in.vx = (way->unk0 * in->unk0[way->unk6]) >> 12;
        (out + first)[i].in.vy = (way->unk2 * in->unk0[1]) >> 12;
        (out + first)[i].in.vz = (way->unk4 * in->unk0[way->unk7]) >> 12;
        in++;
    }
}

void func_8006CB58(UnkStruct_8006C84C *sphere, UnkStruct_8009AA38 *m, s32 size, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1,
                   u8 b1) {
    UnkStruct_80044610 d;
    UnkStruct_8009AA38 mat;
    UnkStruct_8006CE0C fade;
    UnkStruct_8006CAAC ways[16];
    UnkStruct_8009F9F0 *p;
    UnkStruct_8006C768 *face;
    UnkStruct_8009FA08 *verts;
    u8 *flags;
    u32 upper;
    u32 lower;
    s32 flag;
    s32 first;
    s32 n;
    s32 i;
    s32 j;
    s16 z;
    s8 left;
    u8 started;

    started = 0;
    n = 0;
    ways[n].unk0 = size;
    ways[n].unk2 = size;
    ways[n].unk4 = size;
    ways[n].unk6 = 0;
    ways[n].unk7 = 2;
    n++;
    ways[n].unk0 = size;
    ways[n].unk2 = size;
    ways[n].unk4 = size;
    ways[n].unk6 = 2;
    ways[n].unk7 = 0;
    n++;
    ways[n].unk0 = -size;
    ways[n].unk2 = size;
    ways[n].unk4 = size;
    ways[n].unk6 = 0;
    ways[n].unk7 = 2;
    n++;
    ways[n].unk0 = -size;
    ways[n].unk2 = size;
    ways[n].unk4 = size;
    ways[n].unk6 = 2;
    ways[n].unk7 = 0;
    n++;
    if (!(sphere->unk18 & 4)) {
        ways[n].unk0 = size;
        ways[n].unk2 = size;
        ways[n].unk4 = -size;
        ways[n].unk6 = 0;
        ways[n].unk7 = 2;
        n++;
        ways[n].unk0 = -size;
        ways[n].unk2 = size;
        ways[n].unk4 = -size;
        ways[n].unk6 = 0;
        ways[n].unk7 = 2;
        n++;
        ways[n].unk0 = size;
        ways[n].unk2 = size;
        ways[n].unk4 = -size;
        ways[n].unk6 = 2;
        ways[n].unk7 = 0;
        n++;
        ways[n].unk0 = -size;
        ways[n].unk2 = size;
        ways[n].unk4 = -size;
        ways[n].unk6 = 2;
        ways[n].unk7 = 0;
        n++;
    }
    if (!(sphere->unk18 & 2)) {
        ways[n].unk0 = size;
        ways[n].unk2 = -size;
        ways[n].unk4 = size;
        ways[n].unk6 = 0;
        ways[n].unk7 = 2;
        n++;
        ways[n].unk0 = size;
        ways[n].unk2 = -size;
        ways[n].unk4 = size;
        ways[n].unk6 = 2;
        ways[n].unk7 = 0;
        n++;
        ways[n].unk0 = -size;
        ways[n].unk2 = -size;
        ways[n].unk4 = size;
        ways[n].unk6 = 0;
        ways[n].unk7 = 2;
        n++;
        ways[n].unk0 = -size;
        ways[n].unk2 = -size;
        ways[n].unk4 = size;
        ways[n].unk6 = 2;
        ways[n].unk7 = 0;
        n++;
        if (!(sphere->unk18 & 4)) {
            ways[n].unk0 = size;
            ways[n].unk2 = -size;
            ways[n].unk4 = -size;
            ways[n].unk6 = 0;
            ways[n].unk7 = 2;
            n++;
            ways[n].unk0 = -size;
            ways[n].unk2 = -size;
            ways[n].unk4 = -size;
            ways[n].unk6 = 0;
            ways[n].unk7 = 2;
            n++;
            ways[n].unk0 = size;
            ways[n].unk2 = -size;
            ways[n].unk4 = -size;
            ways[n].unk6 = 2;
            ways[n].unk7 = 0;
            n++;
            ways[n].unk0 = -size;
            ways[n].unk2 = -size;
            ways[n].unk4 = -size;
            ways[n].unk6 = 2;
            ways[n].unk7 = 0;
            n++;
        }
    }
    fade.unk0.unk1[1] = r0;
    fade.unk0.unk1[2] = g0;
    fade.unk0.unk1[3] = b0;
    fade.unk4[0] = r0 << 4;
    fade.unk4[1] = g0 << 4;
    fade.unk4[2] = b0 << 4;
    switch (sphere->unkC) {
    case 8:
        fade.unkA[0] = (r1 - r0) << 1;
        fade.unkA[1] = (g1 - g0) << 1;
        fade.unkA[2] = (b1 - b0) << 1;
        break;
    case 2:
        fade.unkA[0] = (r1 - r0) << 3;
        fade.unkA[1] = (g1 - g0) << 3;
        fade.unkA[2] = (b1 - b0) << 3;
        break;
    case 4:
        fade.unkA[0] = (r1 - r0) << 2;
        fade.unkA[1] = (g1 - g0) << 2;
        fade.unkA[2] = (b1 - b0) << 2;
        break;
    default:
        fade.unkA[0] = ((r1 - r0) << 4) / sphere->unkC;
        fade.unkA[1] = ((g1 - g0) << 4) / sphere->unkC;
        fade.unkA[2] = ((b1 - b0) << 4) / sphere->unkC;
        break;
    }
    d.unk0 = m->unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
    d.unk4 = m->unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
    d.unk8 = m->unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
    func_80010820(&D_8009F9E4->unk28.unk0);
    func_8001006C(&d, &mat.unk24, 1);
    if (sphere->unk18 & 8) {
        func_80010820(&D_8009F9E4->unk28.unk0);
        func_8001006C(m->unk0.unk0, mat.unk0.unk0, 3);
    } else {
        first = D_8009F9E4->unk28.unk0.unk0[0].unk0;
        mat.unk0.unk0[0].unk4 = D_8009F9E4->unk28.unk0.unk0[0].unk4;
        mat.unk0.unk0[0].unk8 = D_8009F9E4->unk28.unk0.unk0[0].unk8;
        mat.unk0.unk0[1].unk0 = D_8009F9E4->unk28.unk0.unk0[1].unk0;
        mat.unk0.unk0[1].unk4 = D_8009F9E4->unk28.unk0.unk0[1].unk4;
        mat.unk0.unk0[1].unk8 = D_8009F9E4->unk28.unk0.unk0[1].unk8;
        mat.unk0.unk0[2].unk0 = D_8009F9E4->unk28.unk0.unk0[2].unk0;
        mat.unk0.unk0[2].unk4 = D_8009F9E4->unk28.unk0.unk0[2].unk4;
        mat.unk0.unk0[2].unk8 = D_8009F9E4->unk28.unk0.unk0[2].unk8;
        mat.unk0.unk0[0].unk0 = first;
    }
    for (i = 0; i < n; i++) {
        func_8006CAAC(sphere->unk10, sphere->unk0, sphere->unkA, &ways[i], i);
    }
    func_80010750(&mat);
    port_object_once(sphere);
    func_8001047C(&sphere->unk10->in, &sphere->unk10->out, sphere->unk14, sphere->unkA * n);
    left = 0;
    if (sphere->unk18 & 1) {
        left = sphere->unkD * sphere->unkC;
    }
    for (i = 0; i < sphere->unk8; i++) {
        left--;
        if (left < 0) {
            started = 1;
            left = sphere->unkD - 1;
            upper = fade.unk0.unk0 >> 8;
            fade.unk4[0] += fade.unkA[0];
            fade.unk4[1] += fade.unkA[1];
            fade.unk4[2] += fade.unkA[2];
            fade.unk0.unk1[1] = fade.unk4[0] >> 4;
            fade.unk0.unk1[2] = fade.unk4[1] >> 4;
            fade.unk0.unk1[3] = fade.unk4[2] >> 4;
            lower = fade.unk0.unk0 >> 8;
        }
        if (started) {
            face = &sphere->unk4[i];
            verts = sphere->unk10;
            flags = sphere->unk14;
            for (j = 0; j < n; j++, verts += sphere->unkA, flags += sphere->unkA) {
                if (face->unk0 == 4) {
                    flag = flags[face->unk1[0]] | flags[face->unk1[1]] | flags[face->unk1[2]] | flags[face->unk1[3]];
                    if ((flag & 1) || flag != 0xC0) {
                        continue;
                    }
                    z = verts[face->unk1[0]].out.unk4 <= verts[face->unk1[1]].out.unk4 ? verts[face->unk1[0]].out.unk4
                                                                                       : verts[face->unk1[1]].out.unk4;
                    if (verts[face->unk1[2]].out.unk4 < z) {
                        z = verts[face->unk1[2]].out.unk4;
                    }
                    if (verts[face->unk1[3]].out.unk4 < z) {
                        z = verts[face->unk1[3]].out.unk4;
                    }
                    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                    setlen(&p->gt4, 12);
                    SET_COLOUR_N(&p->gt4, 0, SET_COLOUR_N(&p->gt4, 2, (upper & 0xFFFFFF) | 0x3E000000));
                    SET_COLOUR_N(&p->gt4, 1, SET_COLOUR_N(&p->gt4, 3, lower));
                    SET_XY(&p->gt4, 0, verts[face->unk1[0]].out.unk0);
                    SET_XY(&p->gt4, 1, verts[face->unk1[1]].out.unk0);
                    SET_XY(&p->gt4, 3, verts[face->unk1[2]].out.unk0);
                    SET_XY(&p->gt4, 2, verts[face->unk1[3]].out.unk0);
                    SET_UV(&p->gt4, 0, 0);
                    SET_UV(&p->gt4, 1, (D_8009F9B8 << 16) | 1);
                    *(u16 *) &p->gt4.u2 = 0x101;
                    *(u16 *) &p->gt4.u3 = 0x100;
                } else {
                    flag = flags[face->unk1[0]] | flags[face->unk1[1]] | flags[face->unk1[2]];
                    if ((flag & 1) || flag != 0xC0) {
                        continue;
                    }
                    z = verts[face->unk1[0]].out.unk4 <= verts[face->unk1[1]].out.unk4 ? verts[face->unk1[0]].out.unk4
                                                                                       : verts[face->unk1[1]].out.unk4;
                    if (verts[face->unk1[2]].out.unk4 < z) {
                        z = verts[face->unk1[2]].out.unk4;
                    }
                    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                    setlen(&p->gt4, 9);
                    SET_COLOUR_N(&p->gt4, 0, (upper & 0xFFFFFF) | 0x36000000);
                    SET_COLOUR_N(&p->gt4, 1, SET_COLOUR_N(&p->gt4, 2, lower));
                    SET_XY(&p->gt4, 0, verts[face->unk1[0]].out.unk0);
                    SET_XY(&p->gt4, 1, verts[face->unk1[1]].out.unk0);
                    SET_XY(&p->gt4, 2, verts[face->unk1[2]].out.unk0);
                    SET_UV(&p->gt4, 0, 0);
                    SET_UV(&p->gt4, 1, (D_8009F9B8 << 16) | 0x101);
                    *(u16 *) &p->gt4.u2 = 1;
                }
                setaddr(&p->gt4, z - 0x100);
            }
        }
    }
}

void func_8006D520(UnkStruct_8006EB80 *obj) {
    s32 s;
    s32 c;
    s32 a;
    UnkStruct_8009AA38 *m;
    UnkStruct_8009AA38 *m2;
    UnkStruct_8002AD58 *src;

    if (obj->unk98 & 0x400) {
        m = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 1,
                          obj->unk0.unk1C, &obj->unk0.unk34);
        if (obj->unk98 & 0x200) {
            func_8001846C(0x100, &s, &c);
        } else {
            func_8001846C(0x200, &s, &c);
        }
        func_80041428(&m->unk24, obj->unk0.unk20->unk2E,
                      (obj->unk98 & 0x10 ? obj->unk0.unk12 + obj->unk70 * 2 : obj->unk0.unk12 + obj->unk70) * 16,
                      obj->unk0.unk12 * 16, &m->unk0.unk0[2], c,
                      obj->unk0.unk1C != NULL && obj->unk0.unk1C->unk38 == 0 ? obj->unk0.unk1C->unk4.unk1.unk0 : NULL);
    } else {
        m2 = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 0,
                          obj->unk0.unk1C, &obj->unk0.unk34);
        if (obj->unk0.unk10 & 8) {
            src = &D_8009FA58[0]->unk0;
        } else if (obj->unk0.unk10 & 0x10) {
            src = &D_8009FA58[1]->unk0;
        } else {
            if (obj->unk0.unk1C != NULL) {
                if (obj->unk0.unk1C->unk38 == 0) {
                    src = obj->unk0.unk1C->unk4.unk1.unk0;
                } else {
                    src = NULL;
                }
            } else {
                src = NULL;
            }
        }
        func_800413EC(&m2->unk24, obj->unk0.unk20->unk2E,
                      (obj->unk98 & 0x10 ? obj->unk0.unk12 + obj->unk70 * 2 : obj->unk0.unk12 + obj->unk70) * 16,
                      obj->unk9A * 16, src, obj->unk98 & 0x40 ? 2 : 0);
    }
    obj->unk9A = obj->unk0.unk12;
}

void func_8006D770(UnkStruct_8003C14C *list, s32 dt) {
    UnkStruct_8006EB80 *obj;
    s32 d;
    s32 left;
    s32 step;
    s16 n;
    u8 done;

    for (; list != NULL; list = list->unk0) {
        if (list->unkF & 8) {
            continue;
        }
        obj = (UnkStruct_8006EB80 *) list;
        if (obj == NULL) {
            continue;
        }
        if (!(obj->unk98 & 1) && obj->unk86 != 0) {
            d = (obj->unk86 * dt) >> 8;
            done = 0;
            if (obj->unk88.unk1[1] < d) {
                done |= 1;
                obj->unk88.unk1[1] = 0;
            } else {
                obj->unk88.unk1[1] -= d;
            }
            if (obj->unk88.unk1[2] < d) {
                done |= 2;
                obj->unk88.unk1[2] = 0;
            } else {
                obj->unk88.unk1[2] -= d;
            }
            if (obj->unk88.unk1[3] < d) {
                done |= 4;
                obj->unk88.unk1[3] = 0;
            } else {
                obj->unk88.unk1[3] -= d;
            }
            if (obj->unk8C.unk1[1] < d) {
                done |= 8;
                obj->unk8C.unk1[1] = 0;
            } else {
                obj->unk8C.unk1[1] -= d;
            }
            if (obj->unk8C.unk1[2] < d) {
                done |= 0x10;
                obj->unk8C.unk1[2] = 0;
            } else {
                obj->unk8C.unk1[2] -= d;
            }
            if (obj->unk8C.unk1[3] < d) {
                done |= 0x20;
                obj->unk8C.unk1[3] = 0;
            } else {
                obj->unk8C.unk1[3] -= d;
            }
            if (done == 0x3F) {
                if (obj->unk0.unk20->unk2E != 0) {
                    func_8006D520(obj);
                }
                obj->unk0.unkF |= 1;
            }
        }
        obj->unk76 -= dt;
        if (obj->unk76 <= 0) {
            obj->unk76 = -obj->unk76;
            /* fake: volatile stores. unk72 is read back from memory after each
               of its two stores, which a plain store (or a volatile field)
               doesn't give. */
            *(volatile s16 *) &obj->unk72 += obj->unk76 / 20 + 1;
            n = obj->unk72 % obj->unk74;
            left = n % obj->unk84;
            *(volatile s16 *) &obj->unk72 = n;
            step = obj->unk72 / obj->unk84;
            obj->unk76 = 20 - obj->unk76 % 20;
            obj->unk7C = obj->unk78 + left * obj->unk80;
            obj->unk7E = obj->unk7A + step * obj->unk82;
        }
        obj->unk0.unk12 += (obj->unk68 * dt) >> 8;
        if (obj->unk94 != 0 || obj->unk96 != 0) {
            obj->unk90 = (obj->unk90 + (s16) ((dt * obj->unk94) >> 8)) % 0x1000;
            obj->unk92 = (obj->unk92 + (s16) ((dt * obj->unk96) >> 8)) % 0x1000;
            func_800188D0(obj->unk90, 0x400 - obj->unk92, 0, &obj->unk0.unk34.unk0);
        }
        if (obj->unk6A > 0) {
            obj->unk68 -= (obj->unk6A * dt) >> 7;
            if (obj->unk68 < 0x1000) {
                obj->unk68 = 0x1000;
                obj->unk6A = 0;
            }
        }
        if (obj->unk0.unk20->unk2E != 0 && PER_FRAME(1) && (FRAME_COUNT & 3) == 3) {
            func_8006D520(obj);
        }
        if (obj->unk0.unk12 >= obj->unk6E) {
            if (obj->unk0.unk20->unk2E != 0 && obj->unk9A != obj->unk0.unk12) {
                func_8006D520(obj);
            }
            obj->unk0.unkF |= 1;
        }
    }
}

/* A vertex's place on the screen, x and y as one word. */
#define XY(v) (*(s32 *) &(v))

void func_8006DC24(UnkStruct_8006EB80 *obj, UnkStruct_80044610 *pos) {
    UnkStruct_8009AA38 mat;
    UnkStruct_8006DC24 flags;
    SVECTOR pts[6]; /* the corners, clockwise; the outer ring's two last */
    SVECTOR verts[8][6];
    UnkStruct_8001047C screen[6];
    UnkStruct_80044610 d;
    s32 s;
    s32 c;
    UnkStruct_8009F9F0 *p;
    UnkStruct_8009AA38 *m;
    s32 step;
    s32 parts;
    s32 part;
    s32 angle;
    s32 i;
    s32 j;
    s32 k;
    s32 first;
    u32 tex;
    u32 inner;
    u32 outer;
    s16 n;
    s16 steps;
    s32 count;
    s16 r1;
    s16 r2;
    s32 x;
    s32 y;
    s16 z;

    angle = 0;
    n = (s16) obj->unk64 >> 3;
    r1 = obj->unk0.unk12 + obj->unk70;
    if (obj->unk98 & 0x10) {
        r2 = obj->unk0.unk12 + (obj->unk70 << 1);
        count = 6;
    } else {
        count = 4;
    }
    m = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 1,
                      obj->unk0.unk1C, &obj->unk0.unk34);
    d.unk0 = m->unk24.unk0 - pos->unk0;
    d.unk4 = m->unk24.unk4 - pos->unk4;
    d.unk8 = m->unk24.unk8 - pos->unk8;
    if (func_8001A100(&d) - obj->unk0.unk12 * 16 > 0x1FFFF) {
        return;
    }
    d.unk0 = m->unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
    d.unk4 = m->unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
    d.unk8 = m->unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
    func_80010820(&D_8009F9E4->unk28.unk0);
    func_8001006C(&d, &mat.unk24, 1);
    if (obj->unk98 & 0x20) {
        first = obj->unk0.unk34.unk0.unk0[0].unk0;
        mat.unk0.unk0[0].unk4 = obj->unk0.unk34.unk0.unk0[0].unk4;
        mat.unk0.unk0[0].unk8 = obj->unk0.unk34.unk0.unk0[0].unk8;
        mat.unk0.unk0[1].unk0 = obj->unk0.unk34.unk0.unk0[1].unk0;
        mat.unk0.unk0[1].unk4 = obj->unk0.unk34.unk0.unk0[1].unk4;
        mat.unk0.unk0[1].unk8 = obj->unk0.unk34.unk0.unk0[1].unk8;
        mat.unk0.unk0[2].unk0 = obj->unk0.unk34.unk0.unk0[2].unk0;
        mat.unk0.unk0[2].unk4 = obj->unk0.unk34.unk0.unk0[2].unk4;
        mat.unk0.unk0[2].unk8 = obj->unk0.unk34.unk0.unk0[2].unk8;
        mat.unk0.unk0[0].unk0 = first;
    } else {
        func_80010820(&D_8009F9E4->unk28.unk0);
        func_8001006C(m->unk0.unk0, mat.unk0.unk0, 3);
    }
    func_80010750(&mat);
    step = 0x200 / n;
    parts = 8;
    if (obj->unk98 & 0x400) {
        parts = 2;
    }
    if (obj->unk98 & 0x200) {
        steps = n >> 1;
    } else {
        steps = n;
    }
    for (i = 0; i < steps; i++) {
        func_8001846C(angle, &s, &c);
        s >>= 4;
        c >>= 4;
        pts[0].vx = (obj->unk0.unk12 * s) >> 12;
        pts[0].vy = (obj->unk0.unk12 * c) >> 12;
        pts[1].vx = (r1 * s) >> 12;
        pts[1].vy = (r1 * c) >> 12;
        if (obj->unk98 & 0x10) {
            pts[4].vx = (r2 * s) >> 12;
            pts[4].vy = (r2 * c) >> 12;
        }
        if (i == n - 1) {
            angle = 0x200;
        } else {
            angle += step;
        }
        func_8001846C(angle, &s, &c);
        s >>= 4;
        c >>= 4;
        if (obj->unk98 & 0x10) {
            pts[5].vx = (r2 * s) >> 12;
            pts[5].vy = (r2 * c) >> 12;
        }
        pts[2].vx = (r1 * s) >> 12;
        pts[2].vy = (r1 * c) >> 12;
        pts[3].vx = (obj->unk0.unk12 * s) >> 12;
        pts[3].vy = (obj->unk0.unk12 * c) >> 12;
        k = obj->unk98 & 0x10 ? 6 : 4;
        for (part = 0; part < 8; part++) {
            for (j = 0; j < k; j++) {
                if (D_8009B214[part].unk2) {
                    y = pts[j].vx;
                    x = pts[j].vy;
                } else {
                    x = pts[j].vx;
                    y = pts[j].vy;
                }
                verts[part][j].vx = D_8009B214[part].unk0 ? -x : x;
                verts[part][j].vy = 0;
                verts[part][j].vz = D_8009B214[part].unk1 ? -y : y;
            }
            if (part == 1 && obj->unk98 & 0x400) {
                break;
            }
        }
        for (part = 0; part < parts; part++) {
            port_object_once(obj);
            func_8001047C(verts[part], screen, flags.unk0, count);
            if (flags.unk2[0] & 0x01010101) {
                continue;
            }
            if (obj->unk98 & 0x10 && flags.unk1[2] & 0x0101) {
                continue;
            }
            if (obj->unk98 & 1) {
                p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                setlen(&p->ft, 9);
                setcode(&p->g4, 0x2E);
                tex = D_800A8E80[5];
                setRGB0(&p->g4, 0x80, 0x80, 0x80);
                p->ft.unk1C.unk0[0] = p->ft.unk24.unk0[0] = obj->unk7C;
                p->ft.unkC.unk0[0] = p->ft.unk14.unk0[0] = obj->unk7C + obj->unk80 - 1;
                p->ft.unk1C.unk0[1] = p->ft.unkC.unk0[1] = obj->unk7E;
                p->ft.unk14.unk0[1] = p->ft.unk24.unk0[1] = obj->unk7E + obj->unk82 - 1;
                p->ft.unkE = tex >> 16;
                p->ft.unk16 = tex;
                {
                    s32 xy0 = XY(screen[0]);
                    s32 xy1 = XY(screen[1]);
                    s32 xy2 = XY(screen[2]);
                    s32 xy3 = XY(screen[3]);

                    p->ft.unk8 = xy0;
                    p->ft.unk10 = xy1;
                    p->ft.unk18 = xy3;
                    p->ft.unk20 = xy2;
                }
                setaddr(&p->ft, ((screen[0].unk4 + screen[1].unk4 + screen[2].unk4 + screen[3].unk4) >> 2) - 0x100);
                if (obj->unk98 & 0x10) {
                    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                    setlen(&p->ft, 9);
                    setcode(&p->g4, 0x2E);
                    tex = D_800A8E80[5];
                    setRGB0(&p->g4, 0x80, 0x80, 0x80);
                    p->ft.unk1C.unk0[0] = p->ft.unk24.unk0[0] = obj->unk7C;
                    p->ft.unkC.unk0[0] = p->ft.unk14.unk0[0] = obj->unk7C + obj->unk80 - 1;
                    p->ft.unk1C.unk0[1] = p->ft.unkC.unk0[1] = obj->unk7E;
                    p->ft.unk14.unk0[1] = p->ft.unk24.unk0[1] = obj->unk7E + obj->unk82 - 1;
                    p->ft.unkE = tex >> 16;
                    p->ft.unk16 = tex;
                    {
                        s32 xy1 = XY(screen[1]);
                        s32 xy2 = XY(screen[2]);
                        s32 xy4 = XY(screen[4]);
                        s32 xy5 = XY(screen[5]);

                        p->ft.unk8 = xy5;
                        p->ft.unk10 = xy2;
                        p->ft.unk18 = xy4;
                        p->ft.unk20 = xy1;
                    }
                    setaddr(&p->ft, ((screen[5].unk4 + screen[1].unk4 + screen[2].unk4 + screen[4].unk4) >> 2) - 0x100);
                }
            } else {
                inner = obj->unk88.unk0 >> 8;
                outer = obj->unk8C.unk0 >> 8;
                inner |= 0x3E000000;
                if (obj->unk98 & 0x10) {
                    z = screen[0].unk4;
                    if (screen[1].unk4 < z) {
                        z = screen[1].unk4;
                    }
                    if (screen[2].unk4 < z) {
                        z = screen[2].unk4;
                    }
                    if (screen[3].unk4 < z) {
                        z = screen[3].unk4;
                    }
                    if (screen[4].unk4 < z) {
                        z = screen[4].unk4;
                    }
                    if (screen[5].unk4 < z) {
                        z = screen[5].unk4;
                    }
                } else {
                    z = screen[0].unk4;
                    if (screen[1].unk4 < z) {
                        z = screen[1].unk4;
                    }
                    if (screen[2].unk4 < z) {
                        z = screen[2].unk4;
                    }
                    if (screen[3].unk4 < z) {
                        z = screen[3].unk4;
                    }
                }
                z -= 0x100;
                p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                setlen(&p->gt4, 12);
                SET_COLOUR_N(&p->gt4, 0, SET_COLOUR_N(&p->gt4, 2, inner));
                SET_COLOUR_N(&p->gt4, 1, SET_COLOUR_N(&p->gt4, 3, outer));
                {
                    s32 xy0 = screen[0].unk0;
                    s32 xy1 = screen[1].unk0;
                    s32 xy2 = screen[2].unk0;
                    s32 xy3 = screen[3].unk0;

                    SET_XY(&p->gt4, 0, xy0);
                    SET_XY(&p->gt4, 1, xy1);
                    SET_XY(&p->gt4, 2, xy3);
                    SET_XY(&p->gt4, 3, xy2);
                }
                SET_UV(&p->gt4, 0, 0);
                SET_UV(&p->gt4, 1, (D_8009F9B8 << 16) | 1);
                *(u16 *) &p->gt4.u2 = 0x101;
                *(u16 *) &p->gt4.u3 = 0x100;
                setaddr(&p->gt4, z);
                if (obj->unk98 & 0x10) {
                    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
                    setlen(&p->gt4, 12);
                    SET_COLOUR_N(&p->gt4, 0, SET_COLOUR_N(&p->gt4, 2, inner));
                    SET_COLOUR_N(&p->gt4, 1, SET_COLOUR_N(&p->gt4, 3, outer));
                    {
                        s32 xy1 = screen[1].unk0;
                        s32 xy2 = screen[2].unk0;
                        s32 xy4 = screen[4].unk0;
                        s32 xy5 = screen[5].unk0;

                        SET_XY(&p->gt4, 0, xy5);
                        SET_XY(&p->gt4, 1, xy2);
                        SET_XY(&p->gt4, 2, xy4);
                        SET_XY(&p->gt4, 3, xy1);
                    }
                    SET_UV(&p->gt4, 0, 0);
                    SET_UV(&p->gt4, 1, (D_8009F9B8 << 16) | 1);
                    *(u16 *) &p->gt4.u2 = 0x101;
                    *(u16 *) &p->gt4.u3 = 0x100;
                    setaddr(&p->gt4, z);
                }
            }
        }
    }
}

void func_8006E720(UnkStruct_8006EB80 *obj) {
    s32 inner;
    s32 outer;

    if (obj->unk86 < 0x10) {
        obj->unk86 = 0;
        return;
    }
    inner = obj->unk88.unk1[1] > obj->unk88.unk1[2] ? obj->unk88.unk1[1] : obj->unk88.unk1[2];
    if (inner < obj->unk88.unk1[3]) {
        inner = obj->unk88.unk1[3];
    }
    outer = obj->unk8C.unk1[1] > obj->unk8C.unk1[2] ? obj->unk8C.unk1[1] : obj->unk8C.unk1[2];
    if (outer < obj->unk8C.unk1[3]) {
        outer = obj->unk8C.unk1[3];
    }
    if (inner < outer) {
        inner = outer;
    }
    obj->unk86 = (((0x80000000 / ((((UnkStruct_8003C590 *) obj->unk0.unk20)->unk48 << 4) * 150)) >> 4) * inner) >> 4;
}

intptr_t func_8006E814(s32 msg, UnkStruct_8003C14C *arg1, uintptr_t arg2, s32 arg3) {
    u8 flags;

    if (func_8003C7B8(msg, arg1, arg2, arg3) != 0) {
        return 0;
    }
    switch ((u32) msg) {
    case 0:
        func_8006E720((UnkStruct_8006EB80 *) arg1);
        ((UnkStruct_8006EB80 *) arg1)->unk72 = 0;
        ((UnkStruct_8006EB80 *) arg1)->unk76 = 0x14;
        ((UnkStruct_8006EB80 *) arg1)->unk7C = ((UnkStruct_8006EB80 *) arg1)->unk78;
        ((UnkStruct_8006EB80 *) arg1)->unk7E = ((UnkStruct_8006EB80 *) arg1)->unk7A;
        ((UnkStruct_8006EB80 *) arg1)->unk9A = arg1->unk12;
        if (((UnkStruct_8006EB80 *) arg1)->unk98 & 0x40) {
            flags = 2;
            if (((UnkStruct_8006EB80 *) arg1)->unk98 & 0x100) {
                flags |= 0x10;
            }
            if (((UnkStruct_8006EB80 *) arg1)->unk98 & 0x80) {
                flags |= 1;
            }
            if (arg1->unk1A & 0x104) {
                flags |= 8;
            }
            ((UnkStruct_8006EB80 *) arg1)->unk9C = func_8006C84C(0x100, flags);
            if (((UnkStruct_8006EB80 *) arg1)->unk9C == NULL) {
                return 0;
            }
        }
        return 1;
    case 10:
        if (((UnkStruct_8006EB80 *) arg1)->unk98 & 0x40 && ((UnkStruct_8006EB80 *) arg1)->unk9C != NULL) {
            func_8006CA68(((UnkStruct_8006EB80 *) arg1)->unk9C);
        }
        func_800181D4(arg1);
        return 0;
    case 6:
        return ((UnkStruct_8006EB80 *) arg1)->unk86 == 0;
    default:
        return func_8003C980(msg, arg1, arg2, arg3);
    case 1:
    case 9:
        return 0;
    }
}

void func_8006E988(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos) {
    UnkStruct_80044610 d;
    UnkStruct_8006EB80 *obj;
    UnkStruct_8009AA38 *m;
    u8 own;

    for (; list != NULL; list = list->unk0) {
        if (list->unkF & 8) {
            continue;
        }
        obj = (UnkStruct_8006EB80 *) list;
        if (obj->unk98 & 0x40) {
            own = obj->unk0.unk1A & 4;
            m = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE,
                              own, obj->unk0.unk1C, &obj->unk0.unk34);
            d.unk0 = m->unk24.unk0 - pos->unk0;
            d.unk4 = m->unk24.unk4 - pos->unk4;
            d.unk8 = m->unk24.unk8 - pos->unk8;
            if (func_8001A100(&d) - obj->unk0.unk12 * 16 <= 0x1FFFF) {
                func_8006CB58(obj->unk9C, m, obj->unk0.unk12, obj->unk88.unk1[1], obj->unk88.unk1[2],
                              obj->unk88.unk1[3], obj->unk8C.unk1[1], obj->unk8C.unk1[2], obj->unk8C.unk1[3]);
            }
        } else {
            func_8006DC24(obj, pos);
        }
    }
}
