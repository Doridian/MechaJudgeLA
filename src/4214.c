#include "common.h"
#include "4214.h"
#include "CA7C.h"
#include "EB18.h"

/* Commons (gp-relative here, defined by whichever object). */
s32 *D_8009FA9C;
s32 D_8009F9E8;
UnkStruct_800194DC *D_8009F9D0;
UnkStruct_800194DC *D_8009FA4C;
UnkStruct_800194DC *D_8009FAAC;

/* The allocator's (func_80017EBC): the boundaries of the free ranges in
   D_8009FA9C's block, the ranges being [D_8009F590[i], D_8009F590[i + 1])
   for odd i; how many boundaries there are, where the last search
   ended, room for how many, and how many make it full. */
s32 *D_8009F590;
s32 D_8009F594;
s32 D_8009F598;
s32 D_8009F59C;
s32 D_8009F5A0;

INCLUDE_ASM("asm/nonmatchings/4214", func_80013A14);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013AA0);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013AB4);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013AF0);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013BD8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013C80);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013CB8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013ECC);

INCLUDE_ASM("asm/nonmatchings/4214", func_80013F08);

INCLUDE_ASM("asm/nonmatchings/4214", func_80014164);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001428C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80014490);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001484C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80014C64);

INCLUDE_ASM("asm/nonmatchings/4214", func_80015830);

INCLUDE_ASM("asm/nonmatchings/4214", func_80015AF4);

INCLUDE_ASM("asm/nonmatchings/4214", func_80015B68);

INCLUDE_ASM("asm/nonmatchings/4214", func_80015F14);

INCLUDE_ASM("asm/nonmatchings/4214", func_80015F38);

INCLUDE_ASM("asm/nonmatchings/4214", func_800164F4);

INCLUDE_ASM("asm/nonmatchings/4214", func_80016A64);

INCLUDE_ASM("asm/nonmatchings/4214", func_80016C88);

INCLUDE_ASM("asm/nonmatchings/4214", func_80016E6C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017058);

INCLUDE_ASM("asm/nonmatchings/4214", func_800172A8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017508);

INCLUDE_ASM("asm/nonmatchings/4214", func_800175A0);

INCLUDE_ASM("asm/nonmatchings/4214", func_800175F8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017668);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001774C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017764);

INCLUDE_ASM("asm/nonmatchings/4214", func_800177AC);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017860);

INCLUDE_ASM("asm/nonmatchings/4214", func_800178DC);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017994);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017B28);

INCLUDE_ASM("asm/nonmatchings/4214", func_80017B60);

s32 func_80017B88(void) {
    return D_8009F594 >= D_8009F5A0;
}

void func_80017BA0(void) {
    if (D_8009FA9C != NULL) {
        func_8001E2C0(D_8009FA9C);
    }
    if (D_8009F590 != NULL) {
        func_8001E2C0(D_8009F590);
    }
    D_8009FA9C = NULL;
    D_8009F590 = NULL;
}

void func_80017BE8(void) {
    D_8009F59C = 0x203;
    D_8009FA9C = NULL;
    D_8009F590 = NULL;
    D_8009F5A0 = 0x182;
    D_8009F590 = func_8001E240(0x810, 3);
    D_8009F9E8 = 0x15A000;
    for (D_8009FA9C = func_8001E240(D_8009F9E8, 3); D_8009FA9C == NULL; D_8009FA9C = func_8001E240(D_8009F9E8, 3)) {
        D_8009F9E8 -= 0x1000;
    }
}

void func_80017C68(s32 size0, s32 count0, s32 size1, s32 count1, s32 size2, s32 count2) {
    s32 *ranges;
    s32 base;
    s32 size;

    size = D_8009F9E8;
    ranges = D_8009F590;
    D_8009F594 = 3;
    base = (s32) D_8009FA9C;
    D_8009F598 = 1;
    ranges[0] = base;
    ranges[1] = base;
    ranges[2] = base + size;
    ranges[3] = base + size;
    D_8009F9D0 = func_800194DC(count0, size0, 2);
    D_8009FA4C = func_800194DC(count2, size2, 2);
    D_8009FAAC = func_800194DC(count1, size1, 2);
}

void func_80017D20(void) {
    func_800181D4(D_8009FA4C);
    func_800181D4(D_8009FAAC);
    func_800181D4(D_8009F9D0);
}

s32 func_80017D5C(s32 size) {
    s32 i;
    s32 *range;

    range = &D_8009F590[D_8009F598];
    for (i = D_8009F598; i < D_8009F594; i += 2, range += 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    range = &D_8009F590[1];
    for (i = 1; i < D_8009F598; i += 2, range += 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    return -1;
}

s32 func_80017E0C(s32 size) {
    s32 i;
    s32 *range;

    range = &D_8009F590[D_8009F598 - 2];
    for (i = D_8009F598 - 2; i > 0; i -= 2, range -= 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    range = &D_8009F590[D_8009F594 - 2];
    for (i = D_8009F594 - 2; i >= D_8009F598; i -= 2, range -= 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    return -1;
}

void *func_80017EBC(s32 size, s32 kind) {
    s32 *block;
    s32 retry;
    s32 i;
    UnkStruct_800194DC *pool;

    if (size == 0) {
        return NULL;
    }
    block = NULL;
    retry = 1;
    for (;;) {
        switch (kind) {
            case 0:
                block = func_8001E240(size, 0);
                if (block != NULL || !retry) {
                    return block;
                }
                kind = 2;
                retry = 0;
                continue;
            case 2:
                size += 7;
                size &= ~3;
                i = func_80017D5C(size);
                if (i < 0) {
                    goto fail;
                }
                block = (s32 *) D_8009F590[i];
                D_8009F598 = i;
                *block++ = size;
                if ((D_8009F590[i] += size) == D_8009F590[i + 1]) {
                    if (D_8009F594 >= 4) {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * 4);
                        D_8009F594 -= 2;
                    }
                }
                return block;
            case 1:
                size += 7;
                size &= ~3;
                i = func_80017E0C(size);
                if (i < 0) {
                fail:
                    size -= 4;
                    kind = 0;
                    retry = 0;
                    continue;
                }
                block = (s32 *) (D_8009F590[i + 1] -= size);
                *block++ = size;
                if (D_8009F590[i] == D_8009F590[i + 1]) {
                    if (D_8009F594 >= 4) {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * 4);
                        D_8009F594 -= 2;
                        if (D_8009F598 >= i + 2) {
                            D_8009F598 -= 2;
                        }
                    }
                }
                return block;
            case 3:
                if (D_8009FA4C->unk0 >= size && D_8009FA4C->unkC > 0) {
                    pool = D_8009FA4C;
                } else if (D_8009FAAC->unk0 >= size && D_8009FAAC->unkC > 0) {
                    pool = D_8009FAAC;
                } else if (D_8009F9D0->unkC > 0) {
                    pool = D_8009F9D0;
                } else {
                    kind = 1;
                    continue;
                }
                block = func_800195A4(pool);
                break;
        }
        return block;
    }
}

s32 func_8001814C(s32 addr) {
    s32 lo;
    s32 hi;
    s32 mid;
    s32 *ranges;

    hi = D_8009F594 - 1;
    ranges = D_8009F590;
    lo = 0;
    while (hi - lo >= 2) {
        mid = (lo + hi) / 2;
        if (addr < ranges[mid]) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    if (addr >= ranges[hi]) {
        return hi;
    }
    return lo;
}

void func_800181D4(void *block) {
    s32 *start;
    s32 end;
    s32 i;
    s32 old;
    s32 count;

    if (((s32) block >= (s32) D_8009FA4C && (s32) block < (s32) D_8009FA4C->unk4)) {
        func_800195D0(D_8009FA4C, block);
    } else if (((s32) block >= (s32) D_8009F9D0 && (s32) block < (s32) D_8009F9D0->unk4)) {
        func_800195D0(D_8009F9D0, block);
    } else if (((s32) block >= (s32) D_8009FAAC && (s32) block < (s32) D_8009FAAC->unk4)) {
        func_800195D0(D_8009FAAC, block);
    } else if ((s32) block >= D_8009F590[0] && (s32) block < D_8009F590[D_8009F594]) {
        block = (s32 *) block - 1;
        start = block;
        i = func_8001814C((s32) start);
        end = (s32) start + *start;
        if ((s32) start == D_8009F590[i]) {
            if (end == D_8009F590[i + 1]) {
                if (i != 0) {
                    if (i == D_8009F594 - 1) {
                        D_8009F590[i] = end;
                    } else {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * 4);
                        D_8009F594 -= 2;
                        if (D_8009F598 >= i) {
                            D_8009F598 -= 2;
                        }
                    }
                } else {
                    D_8009F590[1] = (s32) start;
                }
            } else if (i > 0) {
                D_8009F590[i] = end;
            } else {
                func_8001E44C(D_8009F590 + 3, D_8009F590 + 1, D_8009F594 * 4);
                D_8009F590[1] = (s32) start;
                D_8009F590[2] = end;
                D_8009F594 += 2;
                D_8009F598 += 2;
            }
        } else if (end == D_8009F590[i + 1]) {
            count = D_8009F594;
            if (i + 1 < count) {
                D_8009F590[i + 1] = (s32) start;
            } else {
                old = D_8009F590[count];
                D_8009F590[count] = (s32) start;
                D_8009F590[count + 1] = end;
                D_8009F594 = count + 2;
                D_8009F590[count + 2] = old;
            }
        } else {
            func_8001E44C(D_8009F590 + i + 3, D_8009F590 + i + 1, (D_8009F594 - i) * 4);
            D_8009F594 += 2;
            if (i < D_8009F598) {
                D_8009F598 += 2;
            }
            D_8009F590[i + 1] = (s32) start;
            D_8009F590[i + 2] = end;
        }
    } else {
        func_8001E2C0(block);
    }
}

INCLUDE_ASM("asm/nonmatchings/4214", func_80018460);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001846C);

INCLUDE_ASM("asm/nonmatchings/4214", func_80018534);

INCLUDE_ASM("asm/nonmatchings/4214", func_80018580);

INCLUDE_ASM("asm/nonmatchings/4214", func_800187C8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80018818);

INCLUDE_ASM("asm/nonmatchings/4214", func_80018860);

INCLUDE_ASM("asm/nonmatchings/4214", func_800188D0);

INCLUDE_ASM("asm/nonmatchings/4214", func_80018DC0);

INCLUDE_ASM("asm/nonmatchings/4214", func_800192AC);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019310);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001937C);

INCLUDE_ASM("asm/nonmatchings/4214", func_800193F8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019470);

INCLUDE_ASM("asm/nonmatchings/4214", func_800194DC);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019584);

INCLUDE_ASM("asm/nonmatchings/4214", func_800195A4);

INCLUDE_ASM("asm/nonmatchings/4214", func_800195D0);

INCLUDE_ASM("asm/nonmatchings/4214", func_800195F0);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019668);

INCLUDE_ASM("asm/nonmatchings/4214", func_800196C4);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019720);

INCLUDE_ASM("asm/nonmatchings/4214", func_800197A8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019828);

INCLUDE_ASM("asm/nonmatchings/4214", func_800198DC);
