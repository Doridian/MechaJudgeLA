/* The PlayStation's pictures (tools/mdec.py): 8 by 8 blocks of DCT
   coefficients for its MDEC chip, their codes packed as Sony's libpress has
   them ("BS", version 2: MPEG-1's table B.14).

   A stream is halfwords, the first four its header: how much memory the
   unpacked codes take (32s of words, of 4 bytes), 0x3800, the quantiser's
   scale and the version.  Then macroblocks of 16 by 16, down each column in
   turn: Cr, Cb and four of Y; a block is its DC (10 bits), then the others
   along the zigzag as (zeros before it, level) and an end code.

   A movie says itself which code means what (its VLC0 chunk, 78EC8's
   func_80089A40): 224 values, zeros << 10 | level, in the order of the
   table here, each code's positive one then its negative, the end code
   (0xFE00) first and the escape (0x7C1F) after the 11th. */
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    uint16_t bits; /* without the sign that ends it */
    uint8_t length;
    uint8_t run;
    uint8_t level;
} Code;

/* ISO/IEC 11172-2, table B.14 */
static const Code CODES[] = {
    {3, 2, 0, 1}, {3, 3, 1, 1}, {4, 4, 0, 2}, {5, 4, 2, 1}, {5, 5, 0, 3}, {7, 5, 3, 1}, {6, 5, 4, 1},
    {6, 6, 1, 2}, {7, 6, 5, 1}, {5, 6, 6, 1}, {4, 6, 7, 1}, {6, 7, 0, 4}, {4, 7, 2, 2}, {7, 7, 8, 1},
    {5, 7, 9, 1}, {0x26, 8, 0, 5}, {0x21, 8, 0, 6}, {0x25, 8, 1, 3}, {0x24, 8, 3, 2}, {0x27, 8, 10, 1},
    {0x23, 8, 11, 1}, {0x22, 8, 12, 1}, {0x20, 8, 13, 1}, {0xA, 10, 0, 7}, {0xC, 10, 1, 4}, {0xB, 10, 2, 3},
    {0xF, 10, 4, 2}, {9, 10, 5, 2}, {0xE, 10, 14, 1}, {0xD, 10, 15, 1}, {8, 10, 16, 1}, {0x1D, 12, 0, 8},
    {0x18, 12, 0, 9}, {0x13, 12, 0, 10}, {0x10, 12, 0, 11}, {0x1B, 12, 1, 5}, {0x14, 12, 2, 4}, {0x1C, 12, 3, 3},
    {0x12, 12, 4, 3}, {0x1E, 12, 6, 2}, {0x15, 12, 7, 2}, {0x11, 12, 8, 2}, {0x1F, 12, 17, 1}, {0x1A, 12, 18, 1},
    {0x19, 12, 19, 1}, {0x17, 12, 20, 1}, {0x16, 12, 21, 1}, {0x1A, 13, 0, 12}, {0x19, 13, 0, 13},
    {0x18, 13, 0, 14}, {0x17, 13, 0, 15}, {0x16, 13, 1, 6}, {0x15, 13, 1, 7}, {0x14, 13, 2, 5}, {0x13, 13, 3, 4},
    {0x12, 13, 5, 3}, {0x11, 13, 9, 2}, {0x10, 13, 10, 2}, {0x1F, 13, 22, 1}, {0x1E, 13, 23, 1}, {0x1D, 13, 24, 1},
    {0x1C, 13, 25, 1}, {0x1B, 13, 26, 1}, {0x1F, 14, 0, 16}, {0x1E, 14, 0, 17}, {0x1D, 14, 0, 18},
    {0x1C, 14, 0, 19}, {0x1B, 14, 0, 20}, {0x1A, 14, 0, 21}, {0x19, 14, 0, 22}, {0x18, 14, 0, 23},
    {0x17, 14, 0, 24}, {0x16, 14, 0, 25}, {0x15, 14, 0, 26}, {0x14, 14, 0, 27}, {0x13, 14, 0, 28},
    {0x12, 14, 0, 29}, {0x11, 14, 0, 30}, {0x10, 14, 0, 31}, {0x18, 15, 0, 32}, {0x17, 15, 0, 33},
    {0x16, 15, 0, 34}, {0x15, 15, 0, 35}, {0x14, 15, 0, 36}, {0x13, 15, 0, 37}, {0x12, 15, 0, 38},
    {0x11, 15, 0, 39}, {0x10, 15, 0, 40}, {0x1F, 15, 1, 8}, {0x1E, 15, 1, 9}, {0x1D, 15, 1, 10}, {0x1C, 15, 1, 11},
    {0x1B, 15, 1, 12}, {0x1A, 15, 1, 13}, {0x19, 15, 1, 14}, {0x13, 16, 1, 15}, {0x12, 16, 1, 16},
    {0x11, 16, 1, 17}, {0x10, 16, 1, 18}, {0x14, 16, 6, 3}, {0x1A, 16, 11, 2}, {0x19, 16, 12, 2},
    {0x18, 16, 13, 2}, {0x17, 16, 14, 2}, {0x16, 16, 15, 2}, {0x15, 16, 16, 2}, {0x1F, 16, 27, 1},
    {0x1E, 16, 28, 1}, {0x1D, 16, 29, 1}, {0x1C, 16, 30, 1}, {0x1B, 16, 31, 1},
};
#define N_CODES (sizeof(CODES) / sizeof(CODES[0]))
#define N_VALUES (N_CODES * 2 + 2)
#define BEFORE_ESCAPE 11
#define ESCAPE 0x7C1F
#define END 0xFE00

/* libpress's default quantiser table, along the zigzag */
static const uint8_t QUANT[64] = {
    2,  16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27, 27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29,
    34, 34, 34, 29, 29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34, 35, 38, 38, 40, 40, 40, 48, 48,
    46, 46, 56, 56, 58, 69, 69, 83,
};
static const uint8_t ZIGZAG[64] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,
    7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63,
};
/* cos((2x + 1) u pi / 16) / 2, the first of each over sqrt 2: 4096ths */
static const int16_t COS[8][8] = {
    {1448, 1448, 1448, 1448, 1448, 1448, 1448, 1448},     {2009, 1703, 1138, 400, -400, -1138, -1703, -2009},
    {1892, 784, -784, -1892, -1892, -784, 784, 1892},     {1703, -400, -2009, -1138, 1138, 2009, 400, -1703},
    {1448, -1448, -1448, 1448, 1448, -1448, -1448, 1448}, {1138, -2009, 400, 1703, -1703, -400, 2009, -1138},
    {784, -1892, 1892, -784, -784, 1892, -1892, 784},     {400, -1138, 1703, -2009, 2009, -1703, 1138, -400},
};

static struct {
    uint16_t value;
    uint8_t length;
} lookup[1 << 17]; /* by the next 17 bits */
static uint16_t standard[N_VALUES], current[N_VALUES];
static uint8_t by_level[64][41]; /* CODES' index + 1 */
static int ready;

static void slot(uint32_t bits, int length, uint16_t value) {
    for (uint32_t k = 0; k < 1u << (17 - length); k++) {
        lookup[(bits << (17 - length)) + k].length = length;
        lookup[(bits << (17 - length)) + k].value = value;
    }
}

static void init(const uint16_t *values) {
    if (!ready) {
        uint16_t *p = standard;
        *p++ = END;
        for (size_t i = 0; i < N_CODES; i++) {
            if (i == BEFORE_ESCAPE) {
                *p++ = ESCAPE;
            }
            *p++ = CODES[i].run << 10 | CODES[i].level;
            *p++ = CODES[i].run << 10 | (-CODES[i].level & 0x3FF);
            by_level[CODES[i].run][CODES[i].level] = i + 1;
        }
    }
    if (values == NULL) {
        values = standard;
    }
    if (ready && memcmp(values, current, sizeof(current)) == 0) {
        return;
    }
    memcpy(current, values, sizeof(current));
    ready = 1;
    slot(2, 2, *values++);
    for (size_t i = 0; i < N_CODES; i++) {
        if (i == BEFORE_ESCAPE) {
            slot(1, 6, *values++);
        }
        slot(CODES[i].bits << 1, CODES[i].length + 1, *values++);
        slot(CODES[i].bits << 1 | 1, CODES[i].length + 1, *values++);
    }
}

static uint32_t halfword(const uint8_t *data, size_t size, size_t i) {
    return i * 2 + 1 < size ? data[i * 2] | data[i * 2 + 1] << 8 : 0;
}

static uint32_t peek(const uint8_t *data, size_t size, size_t bit, int n) {
    size_t i = bit / 16;
    uint32_t v = halfword(data, size, i) << 16 | halfword(data, size, i + 1);

    return v << bit % 16 >> (32 - n);
}

/* The coefficients of `blocks` blocks, 64 each along the zigzag, as they are
   packed (the DC signed).  Returns the bits read, header, end code and all, 0
   if they aren't what they should be.  codes: how many halfwords they unpack
   to.  values: the codes' meanings, NULL for the standard's. */
size_t mdec_unpack(const uint8_t *data, size_t size, size_t blocks, int16_t *out, uint32_t *codes,
                   const uint16_t *values) {
    size_t bit = 64;

    init(values);
    *codes = 0;
    memset(out, 0, blocks * 64 * sizeof(*out));
    for (; blocks; blocks--, out += 64) {
        int at = 0;
        out[0] = (int16_t) (peek(data, size, bit, 10) << 6) >> 6;
        bit += 10;
        for (;;) {
            uint32_t next = peek(data, size, bit, 17);
            int length = lookup[next].length, value = lookup[next].value;
            if (length == 0 || bit > size * 8) {
                return 0;
            }
            bit += length;
            ++*codes;
            if (value == END) {
                break;
            }
            if (value == ESCAPE) {
                value = peek(data, size, bit, 16);
                bit += 16;
            }
            int run = value >> 10, level = (int16_t) (value << 6) >> 6;
            at += run + 1;
            if (at > 63) {
                return 0;
            }
            out[at] = level;
        }
        ++*codes;
    }
    return peek(data, size, bit, 10) == 0x1FF ? bit + 10 : 0;
}

static void put(uint8_t *out, size_t size, size_t *bit, uint32_t v, int n) {
    for (; n; n--, ++*bit) {
        size_t o = *bit / 16 * 2 + (*bit % 16 < 8);
        if (o < size && v >> (n - 1) & 1) {
            out[o] |= 0x80 >> *bit % 8;
        }
    }
}

/* Packs them again after 8 bytes for the header: the bits, header and all
   (more than fit in size, if they don't). */
size_t mdec_pack(const int16_t *in, size_t blocks, uint8_t *out, size_t size, uint32_t *codes) {
    size_t bit = 64;

    init(NULL);
    *codes = 0;
    memset(out, 0, size);
    for (; blocks; blocks--, in += 64) {
        int run = 0;
        put(out, size, &bit, in[0] & 0x3FF, 10);
        for (int i = 1; i < 64; i++) {
            int level = in[i] < 0 ? -in[i] : in[i];
            if (level == 0) {
                run++;
                continue;
            }
            if (level <= 40 && by_level[run][level]) {
                const Code *c = &CODES[by_level[run][level] - 1];
                put(out, size, &bit, c->bits << 1 | (in[i] < 0), c->length + 1);
            } else {
                put(out, size, &bit, 1, 6);
                put(out, size, &bit, run << 10 | (in[i] & 0x3FF), 16);
            }
            ++*codes;
            run = 0;
        }
        put(out, size, &bit, 2, 2);
        *codes += 2;
    }
    put(out, size, &bit, 0x1FF, 10); /* the picture's end */
    return bit;
}

static int clamp(int v, int low, int high) {
    return v < low ? low : v > high ? high : v;
}

static void idct(const int32_t *in, int32_t *out) {
    int32_t t[64];

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            int64_t v = 0;
            for (int u = 0; u < 8; u++) {
                v += (int64_t) in[y * 8 + u] * COS[u][x];
            }
            t[y * 8 + x] = (v + 0x100) >> 9;
        }
    }
    for (int x = 0; x < 8; x++) {
        for (int y = 0; y < 8; y++) {
            int64_t v = 0;
            for (int u = 0; u < 8; u++) {
                v += (int64_t) t[u * 8 + x] * COS[u][y];
            }
            out[y * 8 + x] = (v + 0x4000) >> 15;
        }
    }
}

/* The picture, 24-bit RGB, w and h rounded up to 16s. */
void mdec_picture(const int16_t *in, int scale, int w, int h, uint8_t *rgb) {
    int32_t block[64], cr[64], cb[64], y[4][64];

    for (int mx = 0; mx < w; mx += 16) {
        for (int my = 0; my < h; my += 16) {
            for (int b = 0; b < 6; b++, in += 64) {
                memset(block, 0, sizeof(block));
                block[0] = in[0] * QUANT[0];
                for (int i = 1; i < 64; i++) {
                    block[ZIGZAG[i]] = (in[i] * QUANT[i] * scale) / 8;
                }
                idct(block, b == 0 ? cr : b == 1 ? cb : y[b - 2]);
            }
            for (int j = 0; j < 16; j++) {
                uint8_t *p = rgb + ((my + j) * w + mx) * 3;
                for (int i = 0; i < 16; i++) {
                    int l = y[j / 8 * 2 + i / 8][j % 8 * 8 + i % 8] + 128;
                    int r = cr[j / 2 * 8 + i / 2], b = cb[j / 2 * 8 + i / 2];
                    *p++ = clamp(l + ((r * 5743 + 2048) >> 12), 0, 255);
                    *p++ = clamp(l - ((b * 1410 + r * 2925 + 2048) >> 12), 0, 255);
                    *p++ = clamp(l + ((b * 7258 + 2048) >> 12), 0, 255);
                }
            }
        }
    }
}

static void dct(const int32_t *in, int16_t *out, int scale) {
    int64_t t[64];

    for (int y = 0; y < 8; y++) {
        for (int u = 0; u < 8; u++) {
            t[y * 8 + u] = 0;
            for (int x = 0; x < 8; x++) {
                t[y * 8 + u] += (int64_t) in[y * 8 + x] * COS[u][x];
            }
        }
    }
    for (int i = 0; i < 64; i++) {
        int64_t v = 0, q = i == 0 ? QUANT[0] * 8 : QUANT[i] * scale;
        for (int y = 0; y < 8; y++) {
            v += t[y * 8 + ZIGZAG[i] % 8] * COS[ZIGZAG[i] / 8][y];
        }
        /* v is the coefficient << 24; in 8ths over q */
        q <<= 21;
        out[i] = clamp((v + (v < 0 ? -q / 2 : q / 2)) / q, -512, 511);
    }
}

/* A picture's coefficients at a quantiser's scale. */
void mdec_analyse(const uint8_t *rgb, int w, int h, int scale, int16_t *out) {
    for (int mx = 0; mx < w; mx += 16) {
        for (int my = 0; my < h; my += 16) {
            int32_t cr[64] = {0}, cb[64] = {0}, y[4][64];
            for (int j = 0; j < 16; j++) {
                const uint8_t *p = rgb + ((my + j) * w + mx) * 3;
                for (int i = 0; i < 16; i++, p += 3) {
                    y[j / 8 * 2 + i / 8][j % 8 * 8 + i % 8] =
                        ((p[0] * 1225 + p[1] * 2404 + p[2] * 467 + 2048) >> 12) - 128;
                    cr[j / 2 * 8 + i / 2] += p[0] * 2048 - p[1] * 1715 - p[2] * 333;
                    cb[j / 2 * 8 + i / 2] += p[2] * 2048 - p[0] * 691 - p[1] * 1357;
                }
            }
            for (int i = 0; i < 64; i++) {
                cr[i] = (cr[i] + 8192) >> 14;
                cb[i] = (cb[i] + 8192) >> 14;
            }
            dct(cr, out, scale);
            dct(cb, out + 64, scale);
            for (int b = 0; b < 4; b++) {
                dct(y[b], out + 128 + b * 64, scale);
            }
            out += 6 * 64;
        }
    }
}
