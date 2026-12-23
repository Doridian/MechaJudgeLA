/* MechaJudgeLA: the OpenGL renderer in the window (--renderer gl,
   docs/PORT.md, "The renderers"): an OpenGL 3.3 core context (SDL;
   headless, its offscreen driver's), and port/gpu's GL renderer (gpu_gl.h)
   fed everything the software one is.  What the game reads back from VRAM
   is the software renderer's, so nothing the options here do can reach it.
   From FutureTankSR's port/host/video_gl.c (the same author: NOTICES.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"

int host_gl_unasked, host_gl_picture_unasked;
int host_gl_scale = 1;
int host_gl_msaa;
int host_gl_no_dither;
int host_gl_perspective;
int host_gl_no_wobble;
int host_gl_bilinear;
double host_gl_aspect = 4.0 / 3.0;
int host_view_check;
int host_gl_check;
const char *host_gl_shots;

#if defined(PORT_HAVE_SDL) && defined(PORT_HAVE_GL)
#include <SDL.h>

#include "gl_api.h"
#include "gpu_gl.h"
#include "libgpu_port.h"
#include "overlay.h"

static SDL_Window *win;
static PsxGl *gl;
static int overlay_made = -1; /* which of overlay.c's words the texture has; -1: there is no texture */

/* ---- both renderers at once ---- */

static PsxRenderer two[2]; /* the software one, the GL one */

static void tee_polygon(void *ctx, const PsxPrim *p) {
    two[0].polygon(two[0].ctx, p);
    two[1].polygon(two[1].ctx, p);
}

static void tee_line(void *ctx, const PsxPrim *p) {
    two[0].line(two[0].ctx, p);
    two[1].line(two[1].ctx, p);
}

static void tee_rect(void *ctx, const PsxPrim *p) {
    two[0].rect(two[0].ctx, p);
    two[1].rect(two[1].ctx, p);
}

static void tee_fill(void *ctx, int x, int y, int w, int h, uint16_t color) {
    two[0].fill(two[0].ctx, x, y, w, h, color);
    two[1].fill(two[1].ctx, x, y, w, h, color);
}

static void tee_write(void *ctx, int x, int y, int w, int h, const uint16_t *data, uint16_t set, uint16_t check) {
    two[0].vram_write(two[0].ctx, x, y, w, h, data, set, check);
    two[1].vram_write(two[1].ctx, x, y, w, h, data, set, check);
}

static void tee_read(void *ctx, int x, int y, int w, int h, uint16_t *out) {
    two[0].vram_read(two[0].ctx, x, y, w, h, out);
}

static void tee_copy(void *ctx, int sx, int sy, int dx, int dy, int w, int h, uint16_t set, uint16_t check) {
    two[0].vram_copy(two[0].ctx, sx, sy, dx, dy, w, h, set, check);
    two[1].vram_copy(two[1].ctx, sx, sy, dx, dy, w, h, set, check);
}

static PsxDisplay shown;

static void tee_display(void *ctx, const PsxDisplay *d) {
    two[0].display(two[0].ctx, d);
    two[1].display(two[1].ctx, d);
    if (d->x != shown.x || d->y != shown.y) {
        shown = *d;
        host_interp_flip();
    }
}

/* ---- the window ---- */

/* the scale --scale 0 asks for: the window's height over the picture's (a
   240-line picture in a 720-line window: 3) */
static int window_scale(void) {
    int dw = 0, dh = 0, w = 0, h = 0, s;

    SDL_GL_GetDrawableSize(win, &dw, &dh);
    psxgpu_display_size(&libgpu_port_gpu()->disp, &w, &h);
    if (h < 200) {
        h = 240;
    }
    s = (dh + h - 1) / h;
    return s < 1 ? 1 : s;
}

/* ---- the wide picture (--aspect; wide.c builds what it shows) ---- */

/* the picture's shape: --aspect's, or the window's (0) */
static void set_aspect(void) {
    double a = host_gl_aspect;
    int dw, dh;

    if (a <= 0) {
        SDL_GL_GetDrawableSize(win, &dw, &dh);
        a = dh > 0 ? (double) dw / dh : 0;
    }
    psxgl_set_aspect(gl, a, host_view != 0 || host_interpolate);
}

int host_gl_wide_columns(void) {
    return gl ? psxgl_wide_off(gl, 320) : 0;
}

int host_gl_view(void) {
    return gl && psxgl_has_wide(gl);
}

/* 1, 3: this list is a wide view (3: 320 columns of it); 2: the next has
   one of its own */
static int own_next;

void host_gl_wide_own(void) {
    own_next = 2;
}

void host_gl_wide_draw(const void *ot, int narrow) {
    PsxRenderer r = psxgl_wide_renderer(gl);

    own_next = narrow ? 3 : 1;
    libgpu_port_draw_alt(ot, &r, NULL);
    own_next = 2;
}

static void draw_hook(int begin) {
    if (begin) {
        if (own_next == 2) {
            psxgl_wide_own(gl, 1);
        } else {
            psxgl_wide_begin(gl, own_next == 3 ? PSXGL_WORLD_NARROW : own_next);
        }
    } else if (own_next == 2) {
        psxgl_wide_own(gl, 0);
        own_next = 0;
    } else {
        psxgl_wide_end(gl);
    }
}

/* a new window's, 720 high: the picture's shape; 16:9 if it is to be the window's */
static int window_width(void) {
    double a = host_gl_aspect <= 0 ? 16.0 / 9.0 : host_gl_aspect < 32.0 / 9.0 ? host_gl_aspect : 32.0 / 9.0;

    return (int) (720 * a + 0.5);
}

/* the renderer as the options have it; 0: it can't run here */
static int make_renderer(void) {
    PsxGlOptions o;
    PsxGlEnhance e;

    o.scale = host_gl_scale > 0 ? host_gl_scale : host_headless ? 1 : window_scale();
    o.msaa = host_gl_msaa;
    o.dither = !host_gl_no_dither;
    gl = psxgl_create(&o);
    if (!gl) {
        return 0;
    }
    e.subpixel = host_gl_no_wobble;
    e.perspective = host_gl_perspective;
    e.filter = host_gl_bilinear ? PSXGL_FILTER_BILINEAR : PSXGL_FILTER_NEAREST;
    e.true_color = host_gl_no_dither;
    psxgl_set_enhance(gl, &e);
    two[1] = psxgl_renderer(gl);
    return 1;
}

/* it is made anew, with what the software one has in its VRAM: after the
   browser took the context's memory away and gave it back, or with other
   options (web.c) */
static int again;

void host_gl_again(void) {
    again = 1;
}

static void remake(const PsxSoft *soft) {
    PsxGl *was = gl;

    again = 0;
    if (!make_renderer()) {
        gl = was;
        two[1] = psxgl_renderer(gl);
        port_log("the OpenGL renderer can't be made again here\n");
        return;
    }
    psxgl_destroy(was);
    two[1].vram_write(gl, 0, 0, PSXGPU_VRAM_W, PSXGPU_VRAM_H, soft->vram, 0, 0);
    two[1].display(gl, &libgpu_port_gpu()->disp);
    host_interp_renderer(gl);
    set_aspect();
    overlay_made = -1;
    port_log("OpenGL: made again; scale %d, msaa %d\n", psxgl_scale(gl), host_gl_msaa);
}

int host_gl_lighter(void) {
    if (!gl) {
        return 0;
    }
    if (host_gl_msaa > 1 || host_gl_scale <= 0 || host_gl_scale > 2) {
        host_gl_msaa = 0;
        host_gl_scale = host_gl_scale == 1 ? 1 : 2;
        again = 1;
        return 1;
    }
    if (host_gl_aspect <= 0 || host_gl_aspect > 1.334) {
        host_gl_aspect = 4.0 / 3.0;
        again = 1;
        return 2;
    }
    if (host_gl_scale > 1) {
        host_gl_scale = 1;
        again = 1;
        return 3;
    }
    return 0;
}

/* an OpenGL that the processor draws (Mesa's, Windows' and so on) */
static int by_processor(void) {
    static const char *const names[] = { "llvmpipe", "softpipe", "swrast", "lavapipe", "SwiftShader", "Software", "Basic Render" };
    const char *name = (const char *) glGetString(GL_RENDERER);
    size_t i;

    for (i = 0; name && i < sizeof(names) / sizeof(names[0]); i++) {
        if (strstr(name, names[i])) {
            port_log("the OpenGL here is the processor's (%s)\n", name);
            return 1;
        }
    }
    return 0;
}

void *host_gl_init(PsxSoft *soft) {
    SDL_GLContext ctx;
    PsxRenderer tee = { NULL,     tee_polygon, tee_line, tee_rect,   tee_fill,
                        tee_write, tee_read,   tee_copy, tee_display };

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
#ifdef PORT_WEB /* WebGL 2 */
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
#else
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
#endif
#ifdef __APPLE__
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#endif
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    win = SDL_CreateWindow("MechaJudgeLA", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, host_headless ? 64 : window_width(),
                           host_headless ? 64 : 720,
                           SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI |
                               (host_headless ? SDL_WINDOW_HIDDEN : SDL_WINDOW_RESIZABLE));
    ctx = win ? SDL_GL_CreateContext(win) : NULL;
    if (!ctx) {
        port_log("no OpenGL 3.3 here: %s\n", SDL_GetError());
        if (win) {
            SDL_DestroyWindow(win);
        }
        return NULL;
    }
    if (host_gl_unasked && !host_headless && by_processor()) {
        if (!host_view) {
            SDL_GL_DeleteContext(ctx);
            SDL_DestroyWindow(win);
            return NULL;
        }
        /* (a player's own view is OpenGL's alone: as cheap as it gets) */
        host_gl_scale = 1;
        host_gl_msaa = host_interpolate = 0;
        host_gl_aspect = 4.0 / 3.0;
    }
    SDL_GL_SetSwapInterval(host_vsync && !host_no_pace ? 1 : 0);
    if (!make_renderer()) {
        port_log("the OpenGL renderer can't run here\n");
        SDL_GL_DeleteContext(ctx);
        SDL_DestroyWindow(win);
        return NULL;
    }
    port_log("OpenGL: %s, %s; scale %d%s, msaa %d\n", (const char *) glGetString(GL_RENDERER),
             (const char *) glGetString(GL_VERSION), psxgl_scale(gl), host_gl_scale > 0 ? "" : " (the window's)",
             host_gl_msaa);
    if (host_gl_no_wobble || host_gl_perspective || host_gl_bilinear) {
        host_precise_attach(gl);
    }
    two[0] = psxsoft_renderer(soft);
    libgpu_port_init(&tee);
    if (host_interpolate) {
        host_interp_attach(gl, host_gl_aspect > 0 && host_gl_aspect <= 1.334 && !host_view);
    }
    if (host_gl_aspect <= 0 || host_gl_aspect > 1.334 || host_view || host_interpolate) {
        libgpu_port_set_draw_hook(draw_hook);
        set_aspect();
    }
    return win;
}

void host_gl_set_view(int view) {
    host_view = view;
    if (gl) {
        set_aspect();
    }
}

/* overlay.c's words over the window */
static void overlay_show(int dw, int dh) {
    static GLuint tex, fbo;
    int w, h, which, x, y, scale;
    const uint32_t *words = host_overlay_picture(&w, &h, &which);

    if (!words) {
        return;
    }
    if (!tex || overlay_made < 0) {
        glGenTextures(1, &tex);
        glGenFramebuffers(1, &fbo);
    }
    if (which != overlay_made) {
        glActiveTexture(GL_TEXTURE3); /* (gpu_gl.c: a unit no program samples) */
        glBindTexture(GL_TEXTURE_2D, tex);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, words);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
        overlay_made = which;
    }
    host_overlay_place(dw, dh, w, h, &x, &y, &scale);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    /* (its first row is the top one, and the window's the bottom one) */
    glBlitFramebuffer(0, 0, w, h, x, dh - y, x + w * scale, dh - y - h * scale, GL_COLOR_BUFFER_BIT, GL_NEAREST);
}

/* the picture to the window, in its shape, in the middle */
static void present(void (*show)(PsxGl *gl, unsigned fb, int x, int y, int w, int h)) {
    int dw, dh, w, h;
    double aspect;

    if (host_gl_scale <= 0) {
        psxgl_set_scale(gl, window_scale());
    }
    SDL_GL_GetDrawableSize(win, &dw, &dh);
    w = dw;
    aspect = psxgl_aspect(gl);
    h = (int) (dw / aspect + 0.5);
    if (h > dh) {
        h = dh;
        w = (int) (dh * aspect + 0.5);
    }
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glDisable(GL_SCISSOR_TEST);
    glViewport(0, 0, dw, dh);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    show(gl, 0, (dw - w) / 2, (dh - h) / 2, w, h);
    overlay_show(dw, dh);
    SDL_GL_SwapWindow(win);
    if (host_gl_aspect <= 0) {
        set_aspect(); /* (the window may have another shape now) */
    }
}

double host_gl_shape(void) {
    return psxgl_aspect(gl);
}

void host_gl_present(void) {
    present(psxgl_present);
}

void host_gl_between_present(void) {
    present(psxgl_between_present);
}

static uint32_t hash(const uint32_t *px, int w, int h) {
    uint32_t v = 2166136261u;
    int i;

    for (i = 0; px && i < w * h; i++) {
        v = (v ^ px[i]) * 16777619u;
    }
    return v;
}

const uint32_t *host_gl_picture(int between, int *w, int *h) {
    return between ? psxgl_between_rgba(gl, w, h) : psxgl_display_rgba(gl, w, h);
}

uint32_t host_gl_between_hash(void) {
    int w = 0, h = 0;
    const uint32_t *px = psxgl_between_rgba(gl, &w, &h);

    return hash(px, w, h);
}

uint32_t host_gl_hash(void) {
    int w = 0, h = 0;
    const uint32_t *px = psxgl_display_rgba(gl, &w, &h);

    return hash(px, w, h);
}

/* RGBA bytes as a BMP */
static void shot(const char *path, const uint32_t *px, int w, int h) {
    uint32_t *out = px && w > 0 && h > 0 ? malloc(sizeof(*out) * (size_t) w * (size_t) h) : NULL;
    int i;

    for (i = 0; out && i < w * h; i++) {
        const uint8_t *c = (const uint8_t *) &px[i];

        out[i] = (uint32_t) c[0] << 16 | (uint32_t) c[1] << 8 | c[2];
    }
    if (out) {
        host_bmp_write(path, out, w, h);
    }
    free(out);
}

void host_gl_between_shot(const char *path) {
    int w = 0, h = 0;
    const uint32_t *px = psxgl_between_rgba(gl, &w, &h);

    shot(path, px, w, h);
}

/* ---- --gl-check, --gl-shots ---- */

static struct {
    unsigned long frames, differ, pixels;
    uint32_t worst_frame;
    int worst;
} chk;

void host_gl_check_report(void) {
    fprintf(stderr, "gl-check: %lu frames compared, %lu differ, %lu pixels in all (most in frame %u: %d)\n", chk.frames,
            chk.differ, chk.pixels, chk.worst_frame, chk.worst);
}

void host_gl_frame(const PsxSoft *soft) {
    static uint32_t mine[PSXGPU_DISPLAY_MAX_W * PSXGPU_DISPLAY_MAX_H];
    const uint32_t *his;
    int w = 0, h = 0, gw = 0, gh = 0, i, n = 0;

    if (again) {
        remake(soft);
    }
    if (!host_gl_check && !host_gl_shots) {
        psxgl_flush(gl);
        return;
    }
    his = psxgl_display_rgba(gl, &gw, &gh);
    if (host_gl_shots && port_vblanks % host_shot_every == 0) {
        char path[1024];

        snprintf(path, sizeof(path), "%s/%06u.bmp", host_gl_shots, port_vblanks);
        shot(path, his, gw, gh);
    }
    if (!host_gl_check) {
        return;
    }
    if (psxgl_has_wide(gl)) {
        his = psxgl_display_rgba_narrow(gl, &gw, &gh); /* (the 4:3 picture is still drawn beside) */
    }
    if (chk.frames++ == 0) {
        atexit(host_gl_check_report);
    }
    if (!psxsoft_display_rgba(soft, mine, &w, &h)) {
        w = h = 0;
    }
    if (w == 0 && !his) {
        return;
    }
    if (w != gw || h != gh) {
        n = w > 0 ? w * h : gw * gh;
    } else {
        for (i = 0; i < w * h; i++) {
            n += (mine[i] ^ his[i]) != 0;
        }
    }
    if (n) {
        chk.differ++;
        chk.pixels += (unsigned long) n;
        if (n > chk.worst) {
            chk.worst = n;
            chk.worst_frame = port_vblanks;
        }
    }
}

#else

struct PsxSoft;

void *host_gl_init(struct PsxSoft *soft) {
    port_log("this build has no OpenGL renderer (PORT_GL)\n");
    return NULL;
}

void host_gl_present(void) {}

double host_gl_shape(void) {
    return 4.0 / 3;
}

void host_gl_between_present(void) {}

void host_gl_between_shot(const char *path) {}

const uint32_t *host_gl_picture(int between, int *w, int *h) {
    return NULL;
}

uint32_t host_gl_between_hash(void) {
    return 0;
}

uint32_t host_gl_hash(void) {
    return 0;
}

void host_gl_set_view(int view) {
    host_view = view;
}

void host_gl_again(void) {}

int host_gl_lighter(void) {
    return 0;
}

int host_gl_wide_columns(void) {
    return 0;
}

int host_gl_view(void) {
    return 0;
}

void host_gl_wide_own(void) {}

void host_gl_wide_draw(const void *ot, int narrow) {}

void host_gl_frame(const struct PsxSoft *soft) {}

void host_gl_check_report(void) {}

#endif
