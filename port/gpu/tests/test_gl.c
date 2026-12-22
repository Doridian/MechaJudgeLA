/* MechaJudgeLA: the OpenGL renderer against the software one on primitives
   of every kind made at random (no game's): the same GP0 words to a front
   end for each, their VRAM compared.  In an offscreen context (SDL's
   offscreen driver, EGL: no display); without one, skipped (77). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL.h>

#include "gl_api.h"
#include "gpu.h"
#include "gpu_gl.h"
#include "gpu_soft.h"

static PsxGpu a, b;
static PsxSoft *soft;
static uint32_t seed = 1;

static uint32_t rnd(uint32_t n) {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return (seed >> 3) % n;
}

static void gp0(uint32_t w) {
    psxgpu_gp0(&a, w);
    psxgpu_gp0(&b, w);
}

static void gp1(uint32_t w) {
    psxgpu_gp1(&a, w);
    psxgpu_gp1(&b, w);
}

static uint32_t at(int x, int y) {
    return ((uint32_t) y & 0xFFFF) << 16 | ((uint32_t) x & 0xFFFF);
}

static uint32_t color(void) {
    return rnd(1 << 24);
}

/* a texture page and a CLUT, outside the drawing area: a primitive that
   samples what it draws itself is the one thing the OpenGL renderer can't
   do as the GPU does */
static uint32_t page(void) {
    uint32_t depth = rnd(3), wide = depth == 2 ? 3 : depth;

    return (7 + rnd(9 - wide)) | rnd(2) << 4 | rnd(4) << 5 | depth << 7;
}

static uint32_t clut(void) {
    return rnd(64) | (300 + rnd(212)) << 6;
}

static void polygon(int kind) {
    int n = kind & 8 ? 4 : 3, i;
    int big = rnd(8) == 0;
    int x = (int) rnd(340) - 10, y = (int) rnd(260) - 10, r = big ? 400 : 60;

    for (i = 0; i < n; i++) {
        uint32_t c = color();

        if (i == 0) {
            gp0((uint32_t) kind << 24 | c);
        } else if (kind & 0x10) {
            gp0(c);
        }
        gp0(at(x + (int) rnd((uint32_t) r) - r / 2, y + (int) rnd((uint32_t) r) - r / 2));
        if (kind & 4) {
            gp0((i == 0 ? clut() : i == 1 ? page() : 0) << 16 | rnd(256) << 8 | rnd(256));
        }
    }
}

static void rect(int kind) {
    gp0((uint32_t) kind << 24 | color());
    gp0(at((int) rnd(340) - 10, (int) rnd(260) - 10));
    if (kind & 4) {
        gp0(clut() << 16 | rnd(256) << 8 | rnd(256));
    }
    if ((kind & 0x18) == 0) {
        gp0(at((int) rnd(120), (int) rnd(120)));
    }
}

static void line(int kind) {
    int n = kind & 8 ? 2 + (int) rnd(4) : 2, i;

    for (i = 0; i < n; i++) {
        uint32_t c = color();

        if (i == 0) {
            gp0((uint32_t) kind << 24 | c);
        } else if (kind & 0x10) {
            gp0(c);
        }
        gp0(at((int) rnd(340) - 10, (int) rnd(260) - 10));
    }
    if (kind & 8) {
        gp0(0x55555555);
    }
}

static void upload(int x, int y, int w, int h) {
    int i;

    gp0(0xA0000000);
    gp0(at(x, y));
    gp0(at(w, h));
    for (i = 0; i < (w * h + 1) / 2; i++) {
        gp0(rnd(1u << 16) << 16 ^ rnd(1u << 29));
    }
}

static void state(void) {
    switch (rnd(6)) {
        case 0: gp0(0xE1000000 | page() | rnd(2) << 9 | rnd(2) << 10); break;
        case 1: gp0(0xE2000000 | (rnd(3) ? 0 : rnd(1 << 20))); break;
        case 2:
            gp0(0xE3000000 | rnd(100) | rnd(100) << 10);
            gp0(0xE4000000 | (200 + rnd(200)) | (150 + rnd(120)) << 10);
            break;
        case 3: gp0(0xE5000000 | rnd(16) | rnd(16) << 11); break;
        case 4: gp0(0xE6000000 | (rnd(3) ? 0 : rnd(4))); break;
        default: gp0(0xE1000200 | page()); break;
    }
}

static long compare(PsxGl *gl, uint16_t *mine) {
    PsxRenderer r = psxgl_renderer(gl);
    long n = 0;
    int i;

    r.vram_read(r.ctx, 0, 0, 1024, 512, mine);
    for (i = 0; i < 1024 * 512; i++) {
        n += mine[i] != soft->vram[i];
    }
    return n;
}

/* a screen's copy (640x240, as a game with two pictures makes its second) at
   every scale: the picture shown is the software renderer's, enlarged */
static int copies(PsxGl *gl) {
    static uint32_t want[PSXGPU_DISPLAY_MAX_W * PSXGPU_DISPLAY_MAX_H];
    int scale, failed = 0;

    gp0(0xE6000000);
    gp1(0x03000000);
    gp1(0x05000000 | 256 << 10);
    gp1(0x06000000 | 0x260 | 0xC60 << 12);
    gp1(0x07000000 | 0x10 | 0x100 << 10);
    gp1(0x08000003);
    for (scale = 1; scale <= 8; scale++) {
        const uint32_t *px;
        int w = 0, h = 0, gw = 0, gh = 0, s, x, y;
        long n = 0;

        psxgl_set_scale(gl, scale);
        s = psxgl_scale(gl);
        if (s != scale) {
            break; /* (the biggest this machine has) */
        }
        upload(0, 0, 640, 240);
        gp0(0x80000000);
        gp0(at(0, 0));
        gp0(at(0, 256));
        gp0(at(640, 240));
        px = psxgl_display_rgba(gl, &gw, &gh);
        if (!px || !psxsoft_display_rgba(soft, want, &w, &h) || w != 640 || h != 240 || gw != w * s || gh != h * s) {
            printf("FAIL a screen's copy at scale %d: the picture is %dx%d, not %dx%d\n", scale, gw, gh, w * s, h * s);
            failed = 1;
            continue;
        }
        for (y = 0; y < gh; y++) {
            for (x = 0; x < gw; x++) {
                n += ((px[y * gw + x] ^ want[y / s * w + x / s]) & 0xFFFFFF) != 0;
            }
        }
        printf("%s a screen's copy at scale %d: %ld pixels differ\n", n ? "FAIL" : "ok  ", scale, n);
        failed |= n != 0;
    }
    return failed;
}

int main(void) {
    static const char *const names[] = { "polygons", "rectangles", "lines", "fills, copies and uploads", "everything" };
    uint16_t *mine = malloc(1024 * 512 * 2);
    PsxGlOptions o = { 1, 0, 1 };
    PsxRenderer r;
    SDL_Window *win;
    PsxGl *gl;
    int part, round, i, llvmpipe, failed = 0;

    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_VIDEODRIVER, "offscreen");
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    if (SDL_Init(SDL_INIT_VIDEO) != 0 ||
        !(win = SDL_CreateWindow("test", 0, 0, 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN)) ||
        !SDL_GL_CreateContext(win) || !(gl = psxgl_create(&o))) {
        printf("skipped: no OpenGL 3.3 without a display here (%s)\n", SDL_GetError());
        return 77;
    }
    printf("%s, %s\n", (const char *) glGetString(GL_RENDERER), (const char *) glGetString(GL_VERSION));
    /* (Mesa's software rasterizer gives a few pixels that an edge passes
       through exactly to the other side; graphics cards don't) */
    llvmpipe = strstr((const char *) glGetString(GL_RENDERER), "llvmpipe") != NULL;
    soft = calloc(1, sizeof(*soft));
    psxsoft_init(soft);
    r = psxsoft_renderer(soft);
    psxgpu_init(&a, &r);
    r = psxgl_renderer(gl);
    psxgpu_init(&b, &r);
    gp1(0x03000000);
    upload(0, 0, 1024, 512);
    for (part = 0; part < 5; part++) {
        long bad = 0;
        int rounds = 0;

        gp0(0xE1000000), gp0(0xE2000000), gp0(0xE3000000), gp0(0xE4000000 | 319 | 239 << 10), gp0(0xE5000000), gp0(0xE6000000);
        for (round = 0; round < 40; round++) {
            long n;

            for (i = 0; i < 100; i++) {
                int what = part < 4 ? part : (int) rnd(4);

                if (rnd(5) == 0) {
                    state();
                }
                if (what == 0) {
                    polygon(0x20 | (int) rnd(32));
                } else if (what == 1) {
                    rect(0x60 | (int) rnd(32));
                } else if (what == 2) {
                    line(0x40 | ((int) rnd(32) & 0x1A));
                } else if (rnd(10) == 0) {
                    upload((int) rnd(1024), (int) rnd(512), 1 + (int) rnd(80), 1 + (int) rnd(40));
                } else if (rnd(2)) {
                    gp0(0x02000000 | color());
                    gp0(at((int) rnd(1024), (int) rnd(512)));
                    gp0(at((int) rnd(200), (int) rnd(100)));
                } else {
                    gp0(0x80000000);
                    gp0(at((int) rnd(1024), (int) rnd(512)));
                    gp0(at((int) rnd(1024), (int) rnd(512)));
                    gp0(at((int) rnd(200), (int) rnd(100)));
                }
            }
            n = compare(gl, mine);
            if (n) {
                /* (one difference not to be counted again) */
                rounds++;
                bad += n;
                r = psxgl_renderer(gl);
                r.vram_write(r.ctx, 0, 0, 1024, 512, soft->vram, 0, 0);
            }
        }
        i = bad <= (llvmpipe && (part == 0 || part == 4) ? 1000 : 0);
        printf("%s %s: %ld pixels differ, in %d of 40 rounds of 100\n", i ? "ok  " : "FAIL", names[part], bad, rounds);
        failed += !i;
    }
    failed += copies(gl);
    psxgl_destroy(gl);
    free(soft);
    free(mine);
    return failed != 0;
}
