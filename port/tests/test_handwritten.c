/* MechaJudgeLA: the game's handwritten functions in C (port/standins/
   handwritten.c) and LIBGTE's (port/gte/libgte.c) against the original's
   own instructions, run by an interpreter (r3000.c) from the player's
   executable, on the same pseudo-random arguments: the same results, the
   same memory, the same GTE registers.

   usage: test_handwritten EXECUTABLE SYMBOLS (nm's output of the link, for
   where the functions are).  77, which ctest takes as skipped, when either
   isn't there: a tree without a disc. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "game/model.h"
#include "game/object.h"
#include "30BD0.h"
#include "34A60.h"
#include "4214.h"
#include "548D8.h"
#include "A104.h"
#include "A7CC.h"
#include "550BC.h"
#include "54EBC.h"
#include "text0.h"
#include "gte_macros.h"
#include "libgte_port.h"
#include "port.h"
#include "r3000.h"

/* what the C under test reads of the game */
s32 port_wide; /* (0: the original's own view) */
/* (0: no pictures between the frames here) */
s32 port_interp;
void port_interp_points(const void *in, s32 n, s32 still) { (void) in, (void) n, (void) still; }
void port_interp_object(const void *object, s32 calls) { (void) object, (void) calls; }
void port_interp_flat(void) {}
s32 port_full; /* (0, too) */
s32 D_8009FA0C;
u16 *D_8009F5B0;
UnkStruct_80017994 *D_8009F9E4;
UnkStruct_8009FA90 *D_8009FA90, *D_8009F9C0;
static UnkStruct_8009AA38 place; /* func_8003D9C4's answer */
static s32 distance;             /* func_8001A100's */

UnkStruct_8009AA38 *func_8003D9C4(UnkStruct_8003C14C *obj) { return &place; }
s32 func_8001A100(UnkStruct_80044610 *d) { return distance; }
void func_8003F4A0(s32 dt) {}
s32 func_80055988(struct UnkStruct_80047088 *obj, s32 dt, s32 arg2, s32 *flags) {
    return 0;
}
void port_log(const char *fmt, ...) {}

static R3000 cpu;
static int failures, checks;

/* ---- the symbols ---- */
static char *symbols;

static uint32_t sym(const char *name) {
    const char *p = symbols;
    size_t n = strlen(name);

    while ((p = strstr(p, name)) != NULL) {
        if (p > symbols && p[-1] == ' ' && (p[n] == '\n' || p[n] == '\r' || p[n] == '\0')) {
            while (p > symbols && p[-1] != '\n') {
                p--;
            }
            return (uint32_t) strtoul(p, NULL, 16);
        }
        p += n;
    }
    fprintf(stderr, "no %s in the symbols\n", name);
    exit(1);
}

static char *slurp(const char *path, uint32_t *size) {
    FILE *f = path ? fopen(path, "rb") : NULL;
    char *p;
    long n;

    if (!f) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    rewind(f);
    p = calloc(1, (size_t) n + 1);
    if (fread(p, 1, (size_t) n, f) != (size_t) n) {
        exit(1);
    }
    fclose(f);
    *size = (uint32_t) n;
    return p;
}

/* ---- pseudo-random numbers ---- */
static uint64_t seed = 0x9E3779B97F4A7C15ull;

static uint32_t rnd(void) {
    seed ^= seed << 13;
    seed ^= seed >> 7;
    seed ^= seed << 17;
    return (uint32_t) (seed >> 16);
}

static s32 bits(int n) { /* signed, n bits, small ones as often as large */
    int k = 1 + (int) (rnd() % (unsigned) n);

    return (s32) (rnd() << (32 - k)) >> (32 - k);
}

/* ---- memory on both sides ---- */
#define A0 0x80180000u /* three areas of the interpreter's RAM, past the executable */
#define A1 0x80188000u
#define A2 0x80190000u

static void put(uint32_t addr, const void *p, size_t n) { memcpy(r3000_at(&cpu, addr), p, n); }

static void check(const char *what, const void *mine, const void *theirs, size_t n) {
    checks++;
    if (memcmp(mine, theirs, n) != 0) {
        const uint8_t *a = mine, *b = theirs;
        size_t i = 0;

        while (a[i] == b[i]) {
            i++;
        }
        if (failures++ < 20) {
            printf("%s: differs at byte 0x%zX of 0x%zX: %02X, the original %02X\n", what, i, n, a[i], b[i]);
        }
    }
}

static void check_mem(const char *what, const void *mine, uint32_t addr, size_t n) {
    check(what, mine, r3000_at(&cpu, addr), n);
}

static void check_word(const char *what, uint32_t mine, uint32_t theirs) { check(what, &mine, &theirs, 4); }

/* the GTE the same on both sides: a random but plausible state */
static void gte_random(void) {
    PsxGte *g = port_gte();
    int i;

    for (i = 0; i < 32; i++) {
        psx_gte_write_ctrl(g, (unsigned) i, rnd());
    }
    for (i = 0; i < 5; i++) {
        psx_gte_write_ctrl(g, (unsigned) i, ((u32) bits(13) & 0xFFFF) | (u32) bits(13) << 16);
        psx_gte_write_ctrl(g, (unsigned) i + 8, ((u32) bits(13) & 0xFFFF) | (u32) bits(13) << 16);
    }
    for (i = 5; i < 8; i++) {
        psx_gte_write_ctrl(g, (unsigned) i, (u32) bits(18));
    }
    psx_gte_write_ctrl(g, 7, rnd() % 0x4000);
    psx_gte_write_ctrl(g, 24, (rnd() % 0x140) << 16);
    psx_gte_write_ctrl(g, 25, (rnd() % 0xF0) << 16);
    psx_gte_write_ctrl(g, 26, 0x100 + rnd() % 0x200);
    psx_gte_write_ctrl(g, 27, (u32) bits(10));
    psx_gte_write_ctrl(g, 28, (u32) bits(20));
    for (i = 0; i < 28; i++) {
        psx_gte_write_data(g, (unsigned) i, rnd());
    }
    cpu.gte = *g;
}

/* the registers after, but for V0-V2 (handwritten.c says why) */
static void gte_same(const char *what) {
    char name[80];
    unsigned i;

    for (i = 6; i < 32; i++) {
        snprintf(name, sizeof(name), "%s: the GTE's data register %u", what, i);
        check_word(name, psx_gte_read_data(port_gte(), i), psx_gte_read_data(&cpu.gte, i));
    }
    for (i = 0; i < 32; i++) {
        snprintf(name, sizeof(name), "%s: the GTE's control register %u", what, i);
        check_word(name, psx_gte_read_ctrl(port_gte(), i), psx_gte_read_ctrl(&cpu.gte, i));
    }
}

static uint32_t call(const char *name, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    uint32_t args[4] = { a, b, c, d };

    return r3000_call(&cpu, sym(name), 4, args);
}

/* ---- the tests ---- */

#define MAXN 9
static SVECTOR sv[MAXN + 1], svout[MAXN + 1];
static UnkStruct_80044610 v3[MAXN + 1], v3out[MAXN + 1];
static UnkStruct_8001047C scr[MAXN + 1];
static u8 flags[MAXN + 1];

static void random_svectors(void) {
    int i;

    for (i = 0; i <= MAXN; i++) {
        sv[i].vx = bits(14);
        sv[i].vy = bits(14);
        sv[i].vz = bits(14);
        sv[i].pad = rnd();
    }
    put(A0, sv, sizeof(sv));
}

static void fill_out(void *p, size_t n) {
    memset(p, 0xA5, n);
    memset(r3000_at(&cpu, A1), 0xA5, n);
}

static void test_svectors(const char *name, void (*fn)(SVECTOR *, SVECTOR *, s32)) {
    s32 n = rnd() % (MAXN + 1);

    gte_random();
    random_svectors();
    fill_out(svout, sizeof(svout));
    call(name, A0, A1, (u32) n, 0);
    fn(sv, svout, n);
    check_mem(name, svout, A1, sizeof(svout));
    gte_same(name);
}

static void test_text0(void) {
    s32 n, a, b, c, i;
    s32 player;
    s32 r;
    UnkStruct_8009AA38 m;

    /* the offsets and the screen's distance */
    gte_random();
    s32 xy[3];

    a = bits(12), b = bits(12), c = bits(12);
    call("func_80010030", (u32) a, (u32) b, (u32) c, 0);
    func_80010030(a, b, c);
    gte_same("func_80010030");

    /* vectors */
    gte_random();
    n = rnd() % (MAXN + 1);
    for (i = 0; i <= MAXN; i++) {
        v3[i].unk0 = bits(22);
        v3[i].unk4 = bits(22);
        v3[i].unk8 = bits(22);
    }
    put(A0, v3, sizeof(v3));
    fill_out(v3out, sizeof(v3out));
    call("func_8001006C", A0, A1, (u32) n, 0);
    func_8001006C(v3, v3out, n);
    check_mem("func_8001006C", v3out, A1, sizeof(v3out));
    gte_same("func_8001006C");

    test_svectors("func_8001010C", func_8001010C);
#if VERSION_EU
    test_svectors("func_8001016C_eu", func_8001016C_eu);
#elif VERSION_DE
    test_svectors("func_8001016C_de", func_8001016C_de);
#endif
    test_svectors("func_800101D4", func_800101D4);

    gte_random();
    random_svectors();
    fill_out(v3out, sizeof(v3out));
    call("func_80010234", A0, A1, (u32) n, 0);
    func_80010234(sv, v3out, n);
    check_mem("func_80010234", v3out, A1, sizeof(v3out));
    gte_same("func_80010234");

    /* onto the screen */
    gte_random();
    random_svectors();
    player = 1 + rnd() % 2;
    D_8009FA0C = player;
    r3000_sw(&cpu, sym("D_8009FA0C"), (u32) player);
    fill_out(scr, sizeof(scr));
    memset(flags, 0xA5, sizeof(flags));
    memset(r3000_at(&cpu, A2), 0xA5, sizeof(flags));
    r = call("func_8001047C", A0, A1, A2, (u32) n);
    check_word("func_8001047C's result", (u32) func_8001047C(sv, scr, flags, n), (u32) r);
    check_mem("func_8001047C", scr, A1, sizeof(scr));
    check_mem("func_8001047C's flags", flags, A2, sizeof(flags));
    gte_same("func_8001047C");

    fill_out(svout, sizeof(svout));
    r = call("func_80010704", A0, A1, 0, 0);
    check_word("func_80010704's result", (u32) func_80010704(sv, svout), (u32) r);
    check_mem("func_80010704", svout, A1, sizeof(svout));
    gte_same("func_80010704");

    fill_out(svout, sizeof(svout));
    r = call("func_800640D8", A0, A1, 0, 0);
    check_word("func_800640D8's result", (u32) func_800640D8(sv, svout), (u32) r);
    check_mem("func_800640D8", svout, A1, sizeof(svout));
    gte_same("func_800640D8");

    /* matrices */
    for (i = 0; i < (s32) (sizeof(m) / 4); i++) {
        ((s32 *) &m)[i] = i < 9 ? bits(18) : bits(26);
    }
    put(A0, &m, sizeof(m));
    call("func_80010750", A0, 0, 0, 0);
    func_80010750(&m);
    gte_same("func_80010750");
    call("func_80010820", A0, 0, 0, 0);
    func_80010820(&m.unk0);
    gte_same("func_80010820");

    fill_out(v3out, sizeof(v3out));
    put(A0, v3, sizeof(v3));
    call("func_80010974", A0, A0 + 12, A1, 0);
    func_80010974(&v3[0], &v3[1], v3out);
    check_mem("func_80010974", v3out, A1, sizeof(v3out));
    gte_same("func_80010974");

    call("func_80013ECC", A0, 0, 0, 0);
    func_80013ECC(&v3[0]);
    gte_same("func_80013ECC");

    gte_random();
    for (i = 0; i < 3; i++) {
        xy[i] = rnd();
    }
    r = call("func_800648BC", (u32) xy[0], (u32) xy[1], (u32) xy[2], 0);
    check_word("func_800648BC", (u32) func_800648BC(xy[0], xy[1], xy[2]), (u32) r);
    gte_same("func_800648BC");
}

static void test_numbers(void) {
    static u16 table[0x400];
    VECTOR v;
    s32 vec[2];
    s32 x, y;

    /* (sums the original can add: its `add` stops at an overflow) */
    v.vx = bits(23), v.vy = bits(23), v.vz = bits(23), v.pad = 0;
    put(A0, &v, sizeof(v));
    check_word("func_80019FCC", (u32) func_80019FCC(&v), call("func_80019FCC", A0, 0, 0, 0));
    vec[0] = v.vx, vec[1] = v.vy;
    check_word("func_8001A030", (u32) func_8001A030(vec), call("func_8001A030", A0, 0, 0, 0));

    for (x = 0; x < 0x400; x++) {
        table[x] = rnd();
    }
    put(A1, table, sizeof(table));
    D_8009F5B0 = table;
    r3000_sw(&cpu, cpu.r[28] = 0x80100000, 0);
    /* ($gp: where the function's own instruction finds the table) */
    {
        uint32_t pc = sym("func_80019904");
        s16 offset;

        while ((r3000_lw(&cpu, pc) & 0xFFFF0000) != 0x8F8B0000) {
            pc += 4;
        }
        offset = (s16) r3000_lw(&cpu, pc);
        r3000_sw(&cpu, cpu.r[28] + (u32) offset, A1);
    }
    x = bits(32) & 0x7FFFFFFF;
    check_word("func_80019904", (u32) func_80019904(x), call("func_80019904", (u32) x, 0, 0, 0));

    /* LIBGTE */
    check_word("SquareRoot12", (u32) SquareRoot12(x), call("SquareRoot12", (u32) x, 0, 0, 0));
    y = bits(32);
    check_word("Lzc", (u32) Lzc(y), call("Lzc", (u32) y, 0, 0, 0));
    x = bits(20), y = bits(20);
    check_word("ratan2", (u32) ratan2(y, x), call("ratan2", (u32) y, (u32) x, 0, 0));
}

static void test_colour_matrix(void) {
    MATRIX m;
    int i;

    gte_random();
    for (i = 0; i < 9; i++) {
        m.m[i / 3][i % 3] = rnd();
    }
    put(A0, &m, sizeof(m.m));
    r3000_sw(&cpu, A0 + 0x10, (u32) (u16) m.m[2][2]);
    call("SetColorMatrix", A0, 0, 0, 0);
    SetColorMatrix(&m);
    gte_same("SetColorMatrix");
}

/* a tile's heights */
static void test_tile(void) {
    static UnkStruct_8006429C tile;
    static UnkStruct_8009FA08 out[17 * 17 * 3];
    UnkStruct_80064678 at;
    u32 mask = rnd() & rnd() & 0xFFFF0000;
    int i;

    gte_random();
    psx_gte_write_ctrl(port_gte(), 7, 0x1000 + rnd() % 0x4000);
    cpu.gte = *port_gte();
    for (i = 0; i < (int) sizeof(tile.unkC); i++) {
        tile.unkC[0][i] = rnd() % 5 == 0 ? -0x80 : (s8) rnd();
    }
    at.unk0.vx = bits(13), at.unk0.vy = bits(12), at.unk0.vz = bits(13), at.unk0.pad = 0;
    put(A0 + 0xC, tile.unkC, sizeof(tile.unkC));
    put(A2, &at, sizeof(at));
    fill_out(out, sizeof(out));
    call("func_800646BC", A0, A1, A2, mask);
    func_800646BC(&tile, out, &at, mask);
    check_mem("func_800646BC", out, A1, sizeof(out));
    gte_same("func_800646BC");
}

/* An object's particles into primitives.  The structures have pointers:
   each side has its own, laid out here for the original's. */
#define PARTS 12
#define PRIMS 64
#define FIRST (2 * PARTS) /* (a full buffer's refused ones are given back all the same) */
static int hooked(R3000 *c, uint32_t pc) {
    static uint32_t place_fn, distance_fn;

    if (!place_fn) {
        place_fn = sym("func_8003D9C4");
        distance_fn = sym("func_8001A100");
    }
    if (pc == place_fn) {
        c->r[2] = A2;
        return 1;
    }
    if (pc == distance_fn) {
        c->r[2] = (u32) distance;
        return 1;
    }
    return 0;
}

static void random_matrix(UnkStruct_8009AA38 *m) {
    int i;

    for (i = 0; i < 9; i++) {
        ((s32 *) m)[i] = bits(17);
    }
    for (; i < 12; i++) {
        ((s32 *) m)[i] = bits(18);
    }
}

static void test_particles(void) {
    static UnkStruct_80043430 obj;
    static UnkStruct_80042764 parts[PARTS];
    static UnkStruct_80017994 view;
    static UnkStruct_8009FA90 prims[PRIMS];
    UnkStruct_80044610 pos;
    u32 o = A0, vw = A0 + 0x400, ps = A0 + 0x800, pr = A1, from = A2 + 0x100;
    int n = rnd() % (PARTS + 1), room = rnd() % (PRIMS - FIRST), i;
    static const u8 modes[5] = { 0, 8, 0x10, 0x20, 0x30 };

    gte_random();
    memset(&obj, 0, sizeof(obj));
    memset(&view, 0, sizeof(view));
    memset(prims, 0, sizeof(prims));
    memset(r3000_at(&cpu, pr), 0, PRIMS * 0x1C);
    obj.unk0.unk1A = rnd() & 0x100;
    obj.unk8D = modes[rnd() % 5];
    obj.unk0.unk28.unk0 = bits(18), obj.unk0.unk28.unk4 = bits(18), obj.unk0.unk28.unk8 = bits(18);
    random_matrix(&view.unk28);
    random_matrix(&view.unk58);
    random_matrix(&place);
    distance = rnd() % 0x22000;
    pos.unk0 = bits(18), pos.unk4 = bits(18), pos.unk8 = bits(18);
    obj.unk68 = n ? parts : NULL;
    for (i = 0; i < n; i++) {
        parts[i].unk0 = i + 1 < n ? &parts[i + 1] : NULL;
        parts[i].unk4.vx = bits(12), parts[i].unk4.vy = bits(12), parts[i].unk4.vz = rnd() % 0x2000;
        parts[i].unk14 = rnd(), parts[i].unk15 = rnd(), parts[i].unk16 = rnd(), parts[i].unk17 = rnd();
        parts[i].unk18 = rnd();
        r3000_sw(&cpu, ps + 0x1C * i, i + 1 < n ? ps + 0x1C * (i + 1) : 0);
        put(ps + 0x1C * i + 4, &parts[i].unk4, 0x18);
    }
    D_8009F9E4 = &view;
    D_8009FA90 = &prims[FIRST];
    D_8009F9C0 = &prims[FIRST + room];
    /* the original's */
    memset(r3000_at(&cpu, o), 0, 0xAC);
    *(u16 *) r3000_at(&cpu, o + 0x1A) = obj.unk0.unk1A;
    *(u8 *) r3000_at(&cpu, o + 0x8D) = obj.unk8D;
    put(o + 0x28, &obj.unk0.unk28, 12);
    r3000_sw(&cpu, o + 0x68, n ? ps : 0);
    put(vw + 0x28, &view.unk28, 0x30);
    put(vw + 0x58, &view.unk58, 0x30);
    put(A2, &place, sizeof(place));
    put(from, &pos, sizeof(pos));
    r3000_sw(&cpu, sym("D_8009F9E4"), vw);
    r3000_sw(&cpu, sym("D_8009FA90"), pr + 0x1C * FIRST);
    r3000_sw(&cpu, sym("D_8009F9C0"), pr + 0x1C * (u32) (D_8009F9C0 - prims));

    cpu.hook = hooked;
    call("func_80044260", o, from, 0, 0);
    cpu.hook = NULL;
    func_80044260(&obj.unk0, &pos);
    gte_same("func_80044260");
    check_word("func_80044260: where the primitives end", (u32) (D_8009FA90 - prims),
               (r3000_lw(&cpu, sym("D_8009FA90")) - pr) / 0x1C);
    for (i = 0; i < PRIMS; i++) {
        /* (a primitive as the PlayStation has it: its tag, then its words) */
        u32 mine[4];

        mine[0] = (u32) getlen(&prims[i]) << 24 | ((u32) (uintptr_t) ((OTTag *) &prims[i])->addr & 0xFFFFFF);
        memcpy(&mine[1], (u8 *) &prims[i] + sizeof(OTTag), 12);
        check_mem("func_80044260's primitives", mine, pr + 0x1C * i, sizeof(mine));
    }
}

int main(int argc, char **argv) {
    uint32_t size, n;
    char *exe = slurp(argc > 1 ? argv[1] : NULL, &size);
    int i;

    symbols = slurp(argc > 2 ? argv[2] : NULL, &n);
    if (!exe || !symbols) {
        printf("no executable (%s) or no symbols: skipped\n", argc > 1 ? argv[1] : "none given");
        return 77;
    }
    if (!r3000_load(&cpu, (uint8_t *) exe, size)) {
        printf("%s: not a PS-X EXE\n", argv[1]);
        return 1;
    }
    if (port_libgte_load_tables(exe, size) != 0) {
        printf("no ratan2 table in the executable\n");
        failures++;
    }
    for (i = 0; i < 4000; i++) {
        test_text0();
        test_numbers();
        test_colour_matrix();
        test_particles();
    }
    for (i = 0; i < 200; i++) {
        test_tile();
    }
    free(exe);
    free(symbols);
    printf("%d checks, %d failures\n", checks, failures);
    return failures != 0;
}
