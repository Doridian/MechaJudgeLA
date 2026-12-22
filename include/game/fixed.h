/* The game's fixed-point helpers (docs/DECOMPILING.md, "Headers"). */
#ifndef GAME_FIXED_H
#define GAME_FIXED_H

#include "common.h"

/* (a * b) >> 16 from the 64-bit product: inline asm in the original, the
   same six instructions every time (mult; mflo $t0; mfhi $t1; the halves
   joined), with $t0 and $t1 whatever the code around uses (39C00's
   func_80049F4C; 1ADB4, 228E4, 280BC, 3F8F0, 41EA0, 48F14, ... have it).
   The operands go through locals of the macro: A874's vector helpers
   (func_8001AB00, func_8001AB78, ...) match only so, their product in
   another register than its operands.
   hi and lo aren't listed as clobbered: with them, GCC 2.7 can't compile
   a function that has other products around ("lo was spilled": 30BD0's
   func_800410BC), and it keeps nothing in them from one statement to the
   next. */
#if defined(TARGET_PC) || defined(M2CTX) || defined(PERMUTER)
#define MUL_FIXED16(a, b) ((s32) (((s64) (s32) (a) * (s32) (b)) >> 16))
#else
#define MUL_FIXED16(a, b)                                                           \
    ({                                                                              \
        s32 __r, __a = (a), __b = (b);                                              \
        __asm__("mult\t%1, %2\n\t"                                                  \
                "mflo\t$8\n\t"                                                      \
                "mfhi\t$9\n\t"                                                      \
                "sll\t$9, $9, 16\n\t"                                               \
                "srl\t$8, $8, 16\n\t"                                               \
                "or\t%0, $9, $8"                                                    \
                : "=r"(__r)                                                         \
                : "r"(__a), "r"(__b)                                                    \
                : "$8", "$9");                                          \
        __r;                                                                        \
    })
#endif

#ifdef TARGET_PC
/* What the original has for the second of
       x = MUL_FIXED16((c * a) >> 12, r);
       y = MUL_FIXED16((c * b) >> 12, r);
   where GCC has multiplied c * b before the first one's asm: that overwrites
   lo without saying so, and it is the first one's product that is shifted
   and multiplied again (5A31C's func_8006B23C, 8006B494 to 8006B4BC in us;
   48F14's func_8005F018, 8005F1C0 to 8005F1E8).  So a beam's end hardly
   leaves its target's middle up and down.  ca: the first one's c * a. */
#define MUL_FIXED16_LOST(ca, r) MUL_FIXED16((s32) ((u32) ((ca) >> 12) * (u32) (r)) >> 12, r)
#endif

/* The same with multu: the unsigned product's bits 16 to 47 (3D084's
   func_8004E5F0). */
#if defined(TARGET_PC) || defined(M2CTX) || defined(PERMUTER)
#define MULU_FIXED16(a, b) ((u32) (((u64) (u32) (a) * (u32) (b)) >> 16))
#else
#define MULU_FIXED16(a, b)                                                          \
    ({                                                                              \
        u32 __r, __a = (a), __b = (b);                                              \
        __asm__("multu\t%1, %2\n\t"                                                 \
                "mflo\t$8\n\t"                                                      \
                "mfhi\t$9\n\t"                                                      \
                "sll\t$9, $9, 16\n\t"                                               \
                "srl\t$8, $8, 16\n\t"                                               \
                "or\t%0, $9, $8"                                                    \
                : "=r"(__r)                                                         \
                : "r"(__a), "r"(__b)                                                    \
                : "$8", "$9");                                          \
        __r;                                                                        \
    })
#endif

/* (a << 16) / b, for a b of 2 or more: by b's reciprocal. */
#define DIVU_FIXED16(a, b) MULU_FIXED16(a, 0x80000000U / ((b) >> 1))
/* The same with signs (48F14's func_8005E624). */
#define DIV_FIXED16(a, b)                                                    \
    ((a) > 0 ? ((b) > 0 ? DIVU_FIXED16(a, b) : -DIVU_FIXED16(a, -(b)))       \
             : ((b) > 0 ? -DIVU_FIXED16(-(a), b) : DIVU_FIXED16(-(a), -(b))))

/* MUL_FIXED16 without the locals: a constant operand is loaded by GCC's
   reload, in the register it reloads hi into (41EA0's func_800564A8 and
   func_80052F54 match only so). */
#if defined(TARGET_PC) || defined(M2CTX) || defined(PERMUTER)
#define MUL_FIXED16_K(a, b) MUL_FIXED16(a, b)
#else
#define MUL_FIXED16_K(a, b)                                                         \
    ({                                                                              \
        s32 __r;                                                                    \
        __asm__("mult\t%1, %2\n\t"                                                  \
                "mflo\t$8\n\t"                                                      \
                "mfhi\t$9\n\t"                                                      \
                "sll\t$9, $9, 16\n\t"                                               \
                "srl\t$8, $8, 16\n\t"                                               \
                "or\t%0, $9, $8"                                                    \
                : "=r"(__r)                                                         \
                : "r"((s32) (a)), "r"((s32) (b))                                    \
                : "$8", "$9");                                                      \
        __r;                                                                        \
    })
#endif

/* The top bit x has set, 0 for 0 (Lzc: include psyq/libgte.h).  A macro in
   the original: A874's func_8001A180 matches only with its own variable,
   0 kept as a block of its own. */
#define LOG2(x)                                                                     \
    ({                                                                              \
        s32 __n = (x);                                                              \
        if (__n != 0) {                                                             \
            __n = 31 - Lzc(__n);                                                    \
        } else {                                                                    \
            __n = 0;                                                                \
        }                                                                           \
        __n;                                                                        \
    })

/* |x| without a branch. */
#define ABS_SHIFT(x) ((((x) >> 31) + (x)) ^ ((x) >> 31))

/* The length of (x, y), roughly (as A874's func_8001A074; 3F8F0, 280BC's
   func_80038A00). */
#if defined(PERMUTER) /* (its parser has no statement expressions) */
static inline s32 LENGTH2(s32 x, s32 y) {
    s32 s;

    if (x < 0) {
        x = -x;
    }
    if (y < 0) {
        y = -y;
    }
    if (x < y) {
        x ^= y;
        y ^= x;
        x ^= y;
    }
    if ((x >> 1) < y) {
        s = x + y;
        s = (s << 6) + (s << 3) + (s << 1) + x + (y << 5);
        y = x - y;
        x = s >> 7;
    }
    return x + (y >> 2) - (y >> 6);
}
#else
#define LENGTH2(x, y)                                                               \
    ({                                                                              \
        s32 __x, __y, __s;                                                          \
        __x = (x);                                                                  \
        if (__x < 0) {                                                              \
            __x = -__x;                                                             \
        }                                                                           \
        __y = (y);                                                                  \
        if (__y < 0) {                                                              \
            __y = -__y;                                                             \
        }                                                                           \
        if (__x < __y) {                                                            \
            __x ^= __y;                                                             \
            __y ^= __x;                                                             \
            __x ^= __y;                                                             \
        }                                                                           \
        if ((__x >> 1) < __y) {                                                     \
            __s = __x + __y;                                                        \
            __s = (__s << 6) + (__s << 3) + (__s << 1) + __x + (__y << 5);          \
            __y = __x - __y;                                                        \
            __x = __s >> 7;                                                         \
        }                                                                           \
        __x + (__y >> 2) - (__y >> 6);                                              \
    })
#endif

/* MULU_FIXED16 the same way (1ADB4's func_8002FA20). */
#if defined(TARGET_PC) || defined(M2CTX) || defined(PERMUTER)
#define MULU_FIXED16_K(a, b) MULU_FIXED16(a, b)
#else
#define MULU_FIXED16_K(a, b)                                                         \
    ({                                                                              \
        u32 __r;                                                                    \
        __asm__("multu\t%1, %2\n\t"                                                 \
                "mflo\t$8\n\t"                                                      \
                "mfhi\t$9\n\t"                                                      \
                "sll\t$9, $9, 16\n\t"                                               \
                "srl\t$8, $8, 16\n\t"                                               \
                "or\t%0, $9, $8"                                                    \
                : "=r"(__r)                                                         \
                : "r"((u32) (a)), "r"((u32) (b))                                    \
                : "$8", "$9");                                                      \
        __r;                                                                        \
    })
#endif

#endif /* GAME_FIXED_H */
