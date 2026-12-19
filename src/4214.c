#include "common.h"
#include "psyq/libgte.h"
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

/* Two tables of 20 values from func_80019720, func_80019668's and
   func_800196C4's, and where each is. */
s32 D_8009F5A8;
s32 D_8009F5AC;
extern s32 D_800A0480[20];
extern s32 D_800A04D0[20];

/* func_80019828's table of 0x400 halfwords (A104's func_80019904 reads
   it). */
u16 *D_8009F5B0;

/* A874's (its .sdata): the state of func_80019720. */
s32 D_8009F214;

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

u32 func_800187C8(u32 value) {
    u32 root;
    u32 rem;
    u32 trial;
    s32 i;

    root = 0;
    rem = root;
    i = 23;
    do {
        rem = (rem << 2) | (value >> 30);
        root <<= 1;
        trial = (root << 1) + 1;
        value <<= 2;
        if (rem >= trial) {
            rem -= trial;
            root++;
        }
    } while (--i != -1);
    return root;
}

u32 func_80018818(u32 divisor) {
    u32 rem;
    u32 quot;
    u32 carry;
    s32 i;

    rem = 2;
    quot = 0;
    carry = quot;
    for (i = 32; i > 0; i--) {
        quot <<= 1;
        if (carry != 0 || divisor < rem) {
            rem -= divisor;
            quot |= 1;
        }
        carry = rem & 0x80000000;
        rem <<= 1;
    }
    return quot;
}

INCLUDE_ASM("asm/nonmatchings/4214", func_80018860);

INCLUDE_ASM("asm/nonmatchings/4214", func_800188D0);

INCLUDE_ASM("asm/nonmatchings/4214", func_80018DC0);

INCLUDE_ASM("asm/nonmatchings/4214", func_800192AC);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019310);

INCLUDE_ASM("asm/nonmatchings/4214", func_8001937C);

INCLUDE_ASM("asm/nonmatchings/4214", func_800193F8);

INCLUDE_ASM("asm/nonmatchings/4214", func_80019470);

UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2) {
    UnkStruct_800194DC *pool;
    void **block;
    void *prev;
    s32 total;

    size = (size + 3) & ~3;
    total = count * size + sizeof(UnkStruct_800194DC);
    pool = func_80017EBC(total, arg2);
    if (pool != NULL) {
        prev = NULL;
        block = (void **) (pool + 1);
        pool->unk8 = count;
        pool->unkC = count;
        pool->unk0 = size;
        pool->unk4 = (u8 *) (total + (uintptr_t) pool);
        while (count-- > 0) {
            *block = prev;
            prev = block;
            block = (void **) ((u8 *) prev + size);
        }
        pool->unk10 = prev;
    }
    return pool;
}

void func_80019584(UnkStruct_800194DC *pool) {
    func_800181D4(pool);
}

void *func_800195A4(UnkStruct_800194DC *pool) {
    void **block;

    block = pool->unk10;
    if (block != NULL) {
        pool->unk10 = *block;
        pool->unkC--;
    }
    return block;
}

void func_800195D0(UnkStruct_800194DC *pool, void *block) {
    *(void **) block = pool->unk10;
    pool->unk10 = block;
    pool->unkC++;
}

s32 func_800195F0(u32 value) {
    s32 count;

    count = 32;
    if ((value << 16) != 0) {
        value <<= 16;
        count = 16;
    }
    if ((value << 8) != 0) {
        value <<= 8;
        count -= 8;
    }
    if ((value << 4) != 0) {
        value <<= 4;
        count -= 4;
    }
    if ((value << 2) != 0) {
        value <<= 2;
        count -= 2;
    }
    if ((value << 1) != 0) {
        value <<= 1;
        count -= 1;
    }
    if (value != 0) {
        count -= 1;
    }
    return count;
}

s32 func_80019668(void) {
    s32 i;
    s32 j;

    i = D_8009F5A8 - 1;
    j = D_8009F5A8 + 2;
    if (i < 0) {
        i = 19;
    } else if (j >= 20) {
        j = D_8009F5A8 - 18;
    }
    D_8009F5A8 = i;
    return D_800A0480[i] += D_800A0480[j];
}

s32 func_800196C4(void) {
    s32 i;
    s32 j;

    i = D_8009F5AC - 1;
    j = D_8009F5AC + 2;
    if (i < 0) {
        i = 19;
    } else if (j >= 20) {
        j = D_8009F5AC - 18;
    }
    D_8009F5AC = i;
    return D_800A04D0[i] += D_800A04D0[j];
}

s32 func_80019720(void) {
    u32 hi;
    u32 lo;

    hi = ((u32) D_8009F214 >> 16) * 16807;
    lo = (D_8009F214 & 0xFFFF) * 16807;
    D_8009F214 = lo + ((hi & 0x7FFF) << 16) + (hi >> 15);
    if (D_8009F214 < 0) {
        D_8009F214 -= 0x7FFFFFFF;
    }
    return D_8009F214;
}

void func_800197A8(s32 seed) {
    s32 i;

    D_8009F214 = seed;
    D_8009F5A8 = 20;
    D_8009F5AC = 20;
    for (i = 0; i < 20; i++) {
        D_800A0480[i] = func_80019720();
    }
    for (i = 0; i < 20; i++) {
        D_800A04D0[i] = func_80019720();
    }
}

void func_80019828(void) {
    s32 i;
    s32 j;
    u32 x;
    s32 shift;

    D_8009F5B0 = func_80017EBC(0x400 * sizeof(u16), 2);
    for (i = 0, j = 0; j < 0x400; i++, j++) {
        x = func_800187C8(func_80018818(i));
        shift = 21;
        if (x != 0) {
            shift -= Lzc(x);
        }
        if (shift > 0) {
            x >>= shift;
        }
        x <<= 5;
        x |= shift;
        D_8009F5B0[j] = x;
    }
    func_800197A8(0x457);
}

void func_800198DC(void) {
    if (D_8009F5B0 != NULL) {
        func_800181D4(D_8009F5B0);
    }
}
