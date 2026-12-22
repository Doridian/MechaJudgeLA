/* MechaJudgeLA: the player's disc image (a .cue and its .bin files, or a
   single .bin of the data track), read as the PlayStation's CD drive would:
   sectors by their absolute position (150 = 00:02:00, the first track's
   start), the data track's ISO 9660 tree for files by name (CdSearchFile's,
   port/psyq/libcd.c), SYSTEM.CNF for the executable's name, which says the
   version.  A zip is unpacked first, once, into the user's cache directory
   (zip.c).  The image's sha1 is checked against the three original discs'
   (fc.<v>.sha1, through the build's gen/disc_sums.h).  Nothing of the disc
   is in the port: the player gives it. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

#include "disc_sums.h"
#include "host.h"
#include "port.h"
#include "sha1.h"
#include "web.h"

#define RAW 2352
#define MAX_TRACKS 99

typedef struct Track {
    FILE *f;         /* its .bin */
    int web;         /* or the page's file (web.c) */
    long base;       /* its INDEX 01 in the .bin, in bytes */
    uint32_t start;  /* its INDEX 01, an absolute sector */
    uint32_t count;  /* sectors from INDEX 01 to the .bin's end */
    int audio;
    int mode1;       /* MODE1/2352 (data at 16), else MODE2/2352 (form 1: at 24) */
} Track;

static Track tracks[MAX_TRACKS + 1];
static int ntracks;
static char exe_name[32];
static char version[4];
static char disc_err[2400]; /* why the image was refused, for the player */
static char *bin_path;      /* the first track's .bin */
static char *opened;        /* the .cue or .bin opened */

#define NEEDS "the disc's image: its .cue and .bin, or the zip they come in"

static uint32_t msf(const char *s) {
    unsigned m = 0, sec = 0, f = 0;

    sscanf(s, "%u:%u:%u", &m, &sec, &f);
    return (m * 60 + sec) * 75 + f;
}

static long file_size(FILE *f) {
    long n;

    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    return n;
}

/* a .bin: its size in sectors, -1 if it can't be opened */
static long bin_open(Track *tr, const char *path) {
#ifdef PORT_WEB
    double size;

    tr->web = host_web_file_open(path, &size);
    if (tr->web) {
        if (!bin_path) {
            bin_path = strdup(path);
        }
        return (long) (size / RAW);
    }
#endif
    tr->f = fopen(path, "rb");
    if (tr->f && !bin_path) {
        bin_path = strdup(path);
    }
    return tr->f ? file_size(tr->f) / RAW : -1;
}

static int bin_read(const Track *tr, long off, void *buf, size_t n) {
#ifdef PORT_WEB
    if (tr->web) {
        return host_web_file_read(tr->web, off, buf, (int) n);
    }
#endif
    return tr->f && fseek(tr->f, off, SEEK_SET) == 0 && fread(buf, 1, n, tr->f) == n;
}

/* a .cue: each FILE its .bin (relative to the .cue), each TRACK's INDEX 01;
   with one .bin per track (Redump's), each track starts where the ones
   before it end, pregaps (INDEX 00) included */
static int load_cue(const char *path) {
    FILE *cue = fopen(path, "r");
    char line[1024];
    char dir[1024];
    const char *slash;
    Track cur = { 0 };
    int have = 0;
    long cur_sectors = 0;
    uint32_t file_start = 150; /* the current .bin's first sector */
    int t = 0;

    if (!cue) {
        return 0;
    }
    slash = strrchr(path, '/');
#ifdef _WIN32
    if (strrchr(path, '\\') > slash) {
        slash = strrchr(path, '\\');
    }
#endif
    snprintf(dir, sizeof(dir), "%.*s", slash ? (int) (slash - path + 1) : 0, path);
    while (fgets(line, sizeof(line), cue)) {
        char *p = line;

        while (isspace((unsigned char) *p)) {
            p++;
        }
        if (strncmp(p, "FILE", 4) == 0) {
            char *q = strchr(p, '"');
            char *e = q ? strchr(q + 1, '"') : NULL;
            char full[2048];

            if (!q || !e) {
                snprintf(disc_err, sizeof(disc_err), "%s isn't a disc's .cue (a FILE line without a quoted name)", path);
                break;
            }
            *e = '\0';
            if (have) {
                file_start += (uint32_t) cur_sectors;
            }
            snprintf(full, sizeof(full), "%s%s", dir, q + 1);
            cur_sectors = bin_open(&cur, full);
            if (cur_sectors < 0) {
                snprintf(disc_err, sizeof(disc_err), "%s belongs to the .cue, and can't be opened: keep the .cue and its .bin together, with their names", full);
                break;
            }
            have = 1;
        } else if (strncmp(p, "TRACK", 5) == 0) {
            t = atoi(p + 5);
            if (t < 1 || t > MAX_TRACKS || !have) {
                snprintf(disc_err, sizeof(disc_err), "%s isn't a disc's .cue (track %d)", path, t);
                break;
            }
            tracks[t] = cur;
            tracks[t].audio = strstr(p, "AUDIO") != NULL;
            tracks[t].mode1 = strstr(p, "MODE1") != NULL;
            if (t > ntracks) {
                ntracks = t;
            }
        } else if (strncmp(p, "INDEX 01", 8) == 0 && t > 0) {
            uint32_t idx = msf(p + 9);

            tracks[t].base = (long) idx * RAW;
            tracks[t].start = file_start + idx;
            tracks[t].count = (uint32_t) cur_sectors - idx;
        }
    }
    fclose(cue);
    if (*disc_err) {
        return 0;
    }
    if (ntracks == 0) {
        snprintf(disc_err, sizeof(disc_err), "%s isn't a disc's .cue", path);
    }
    return ntracks > 0;
}

/* sector `lba` (absolute), raw: the track it is in */
static Track *track_of(uint32_t lba, long *off) {
    int t;

    for (t = 1; t <= ntracks; t++) {
        Track *tr = &tracks[t];

        if (tr->count && lba >= tr->start && lba < tr->start + tr->count) {
            *off = tr->base + (long) (lba - tr->start) * RAW;
            return tr;
        }
    }
    return NULL;
}

int port_disc_read_raw(uint32_t lba, void *buf, uint32_t n) {
    uint8_t *dst = buf;
    uint32_t i;

    for (i = 0; i < n; i++) {
        long off;
        Track *tr;

        tr = track_of(lba + i, &off);
        if (!tr || !bin_read(tr, off, dst, RAW)) {
            return 0;
        }
        dst += RAW;
    }
    return 1;
}

int port_disc_read(uint32_t lba, void *buf, uint32_t n) {
    uint8_t raw[RAW];
    uint8_t *dst = buf;
    uint32_t i;

    for (i = 0; i < n; i++) {
        long off;
        Track *tr = track_of(lba + i, &off);

        if (!tr || tr->audio || !port_disc_read_raw(lba + i, raw, 1)) {
            return 0;
        }
        memcpy(dst, raw + (tr->mode1 ? 16 : 24), 2048);
        dst += 2048;
    }
    return 1;
}

int port_disc_tracks(void) {
    return ntracks;
}

uint32_t port_disc_track_start(int track) {
    return track >= 1 && track <= ntracks ? tracks[track].start : 0;
}

uint32_t port_disc_track_end(int track) {
    return track >= 1 && track <= ntracks ? tracks[track].start + tracks[track].count : 0;
}

int port_disc_track_audio(int track) {
    return track >= 1 && track <= ntracks && tracks[track].audio;
}

/* ---- ISO 9660 (the first track's) ---- */

static uint32_t le32(const uint8_t *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t) p[3] << 24);
}

/* the entry `name` (up to `len` characters, ";1" or not, any case) in the
   directory at `extent` of `size` bytes */
static int dir_find(uint32_t extent, uint32_t size, const char *name, size_t len, uint32_t *out_extent,
                    uint32_t *out_size) {
    uint8_t sec[2048];
    uint32_t s;

    for (s = 0; s < (size + 2047) / 2048; s++) {
        uint32_t o = 0;

        if (!port_disc_read(tracks[1].start + extent + s, sec, 1)) {
            return 0;
        }
        while (o < 2048 && sec[o] != 0) {
            const uint8_t *r = &sec[o];
            size_t nl = r[32];
            const char *n = (const char *) &r[33];
            int same;

            /* "FOO.BIN;1" against "FOO.BIN" too */
            if (memchr(name, ';', len) == NULL) {
                const char *semi = memchr(n, ';', nl);

                if (semi) {
                    nl = (size_t) (semi - n);
                }
            }
            same = nl == len && strncasecmp(n, name, len) == 0;
            if (same) {
                *out_extent = le32(&r[2]);
                *out_size = le32(&r[10]);
                return 1;
            }
            o += r[0];
        }
    }
    return 0;
}

int port_disc_find(const char *name, uint32_t *lba, uint32_t *size) {
    uint8_t pvd[2048];
    uint32_t extent;
    uint32_t sz;
    const char *p = name;

    if (!port_disc_read(tracks[1].start + 16, pvd, 1) || memcmp(pvd + 1, "CD001", 5) != 0) {
        return 0;
    }
    extent = le32(&pvd[156 + 2]);
    sz = le32(&pvd[156 + 10]);
    if (strncmp(p, "cdrom:", 6) == 0) {
        p += 6;
    }
    while (*p) {
        const char *e;

        while (*p == '\\' || *p == '/') {
            p++;
        }
        e = p;
        while (*e && *e != '\\' && *e != '/') {
            e++;
        }
        if (e == p) {
            break;
        }
        if (!dir_find(extent, sz, p, (size_t) (e - p), &extent, &sz)) {
            return 0;
        }
        p = e;
    }
    *lba = tracks[1].start + extent;
    *size = sz;
    return 1;
}

/* the whole of a file, malloc'd; NULL if it isn't there */
uint8_t *host_disc_load(const char *name, uint32_t *size) {
    uint32_t lba;
    uint8_t *buf;

    if (!port_disc_find(name, &lba, size)) {
        return NULL;
    }
    buf = malloc(((*size + 2047) & ~2047u) + 1);
    if (!buf || !port_disc_read(lba, buf, (*size + 2047) / 2048)) {
        free(buf);
        return NULL;
    }
    return buf;
}

const char *port_disc_exe_name(void) {
    return exe_name;
}

const char *port_disc_version(void) {
    return version;
}

/* the image's files closed, nothing open */
static void disc_close(void) {
    int t;

    for (t = 0; t <= MAX_TRACKS; t++) {
        /* (a .bin shared by several tracks closed once) */
        if (tracks[t].f) {
            int u;

            fclose(tracks[t].f);
            for (u = t + 1; u <= MAX_TRACKS; u++) {
                if (tracks[u].f == tracks[t].f) {
                    tracks[u].f = NULL;
                }
            }
        }
    }
    free(bin_path);
    free(opened);
    bin_path = opened = NULL;
    memset(tracks, 0, sizeof(tracks));
    ntracks = 0;
    exe_name[0] = version[0] = '\0';
}

/* the original discs (gen/disc_sums.h) */
static const struct {
    const char *version, *exe, *name, *sha1;
} discs[] = {
    { "us", "SLUS_007.39", "American (SLUS-00739)", DISC_SHA1_us },
    { "eu", "SLES_014.49", "European (SLES-01449, English and French)", DISC_SHA1_eu },
    { "de", "SLES_014.82", "German (SLES-01482)", DISC_SHA1_de },
};
#define NDISCS (int) (sizeof(discs) / sizeof(discs[0]))

static const char *disc_name(const char *v) {
    int i;

    for (i = 0; i < NDISCS; i++) {
        if (strcmp(discs[i].version, v) == 0) {
            return discs[i].name;
        }
    }
    return "?";
}

static int ends(const char *path, const char *ext) {
    size_t n = strlen(path), m = strlen(ext);

    return n > m && strcasecmp(path + n - m, ext) == 0;
}

static int wrong_version(const char *path, const char *v) {
    char mine[80];

    snprintf(mine, sizeof(mine), "%s", disc_name(PORT_VERSION_NAME));
    snprintf(disc_err, sizeof(disc_err),
             "%s is Future Cop's %s disc. This program is built for the %s one, and needs that disc", path,
             disc_name(v), mine);
    return 0;
}

/* the image (a .cue, or one .bin of the data track), then SYSTEM.CNF's BOOT
   line: SLUS_007.39 is us, SLES_014.49 eu, SLES_014.82 de.  1 when it is
   Future Cop's disc of a version that can be played here; else 0, nothing
   kept open, and disc_err says why */
static int image_open(const char *path) {
    static const uint8_t sync[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    uint8_t head[12] = { 0 };
    uint8_t *cnf;
    uint32_t size;
    const char *boot;
    int i;

    if (ends(path, ".cue")) {
        if (!load_cue(path)) {
            if (!*disc_err) {
                snprintf(disc_err, sizeof(disc_err), "can't open %s", path);
            }
            return 0;
        }
    } else {
        long sectors = bin_open(&tracks[1], path);

        if (sectors < 0) {
            snprintf(disc_err, sizeof(disc_err), "can't open %s", path);
            return 0;
        }
        tracks[1].start = 150;
        tracks[1].count = (uint32_t) sectors;
        ntracks = 1;
    }
    if (bin_read(&tracks[1], tracks[1].base, head, 12) && memcmp(head, sync, 12) != 0) {
        char id[6] = "";

        if (bin_read(&tracks[1], 16 * 2048 + 1, id, 5) && strcmp(id, "CD001") == 0) {
            snprintf(disc_err, sizeof(disc_err),
                     "%s has the disc's files only (an .iso), without the sectors its sound and movies need. "
                     "This program needs %s", path, NEEDS);
        } else {
            snprintf(disc_err, sizeof(disc_err), "%s isn't a disc image this program reads. It needs %s", path, NEEDS);
        }
        return 0;
    }
    cnf = host_disc_load("SYSTEM.CNF;1", &size);
    if (!cnf) {
        snprintf(disc_err, sizeof(disc_err), "%s isn't a PlayStation game's disc, or isn't whole", path);
        return 0;
    }
    cnf[size] = '\0';
    boot = strstr((char *) cnf, "BOOT");
    if (boot) {
        const char *s = strchr(boot, '\\');
        const char *e = s ? strchr(s, ';') : NULL;

        if (s && e && e - s - 1 < (long) sizeof(exe_name)) {
            snprintf(exe_name, sizeof(exe_name), "%.*s", (int) (e - s - 1), s + 1);
        }
    }
    free(cnf);
    for (i = 0; i < NDISCS; i++) {
        if (strcmp(exe_name, discs[i].exe) == 0) {
            strcpy(version, discs[i].version);
        }
    }
    if (!*version) {
        snprintf(disc_err, sizeof(disc_err), "%s is another game's disc (%s), not Future Cop: L.A.P.D.'s", path,
                 *exe_name ? exe_name : "no executable named");
        return 0;
    }
    if (!host_plays(version)) {
        return wrong_version(path, version);
    }
    opened = strdup(path);
    return 1;
}

static void hex(char out[41], const uint8_t sum[20]) {
    int i;

    for (i = 0; i < 20; i++) {
        snprintf(out + 2 * i, 3, "%02x", sum[i]);
    }
}

const char *host_disc_known(const uint8_t sum[20]) {
    char h[41];
    int i;

    hex(h, sum);
    for (i = 0; i < NDISCS; i++) {
        if (strcmp(h, discs[i].sha1) == 0) {
            return discs[i].version;
        }
    }
    return NULL;
}

static int changed(const char *path, const uint8_t sum[20]) {
    char h[41], want[41] = "";
    int i;

    hex(h, sum);
    for (i = 0; i < NDISCS; i++) {
        if (strcmp(discs[i].version, version) == 0) {
            snprintf(want, sizeof(want), "%s", discs[i].sha1);
        }
    }
    snprintf(disc_err, sizeof(disc_err),
             "%s isn't the original disc's image: it is damaged, or changed. Its sha1 is %s, the %s disc's %s. "
             "(--any-disc plays it all the same)", path, h, disc_name(version), want);
    return 0;
}

static int original(const uint8_t sum[20]) {
    const char *v = host_disc_known(sum);

    return v != NULL && strcmp(v, version) == 0;
}

#ifdef PORT_WEB
/* The image's sha1, which the page made when the player gave it and keeps
   with it (web.c). */
static int image_check(void) {
    uint8_t sum[20];

    if (!host_web_file_sum(tracks[1].web, sum)) {
        snprintf(disc_err, sizeof(disc_err), "%s wasn't checked: choose it again", bin_path);
        return 0;
    }
    return original(sum) || changed(bin_path, sum);
}
#else
/* The image's sha1.  An image found right is noted (its path, size and
   time) in disc-checked.txt in the cache directory, and not read whole
   again while they stay the same. */
static int image_check(void) {
    char *list = host_path_in(host_cache_dir(), "disc-checked.txt");
    char line[2400], mine[2400] = "";
    char *full;
    uint8_t sum[20];
    uint8_t *buf;
    struct stat st;
    FILE *f;
    Sha1 s;
    size_t n;

#ifdef _WIN32
    full = _fullpath(NULL, bin_path, 0);
#else
    full = realpath(bin_path, NULL);
#endif
    if (full && stat(full, &st) == 0) {
        snprintf(mine, sizeof(mine), "%s %lld %lld %s\n", version, (long long) st.st_size,
                 (long long) st.st_mtime, full);
    }
    free(full);
    f = list ? fopen(list, "r") : NULL;
    if (f) {
        while (fgets(line, sizeof(line), f)) {
            if (*mine && strcmp(line, mine) == 0) {
                fclose(f);
                free(list);
                return 1;
            }
        }
        fclose(f);
    }
    port_log("checking %s\n", bin_path);
    buf = malloc(1 << 20);
    f = fopen(bin_path, "rb");
    if (!f || !buf) {
        snprintf(disc_err, sizeof(disc_err), "can't read %s", bin_path);
        free(buf);
        free(list);
        return 0;
    }
    sha1_init(&s);
    while ((n = fread(buf, 1, 1 << 20, f)) != 0) {
        sha1_add(&s, buf, n);
    }
    sha1_end(&s, sum);
    fclose(f);
    free(buf);
    if (!original(sum)) {
        free(list);
        return changed(bin_path, sum);
    }
    if (list) {
        host_make_dirs(list);
        f = fopen(list, "a");
        if (f) {
            fputs(mine, f);
            fclose(f);
        }
        free(list);
    }
    return 1;
}
#endif

/* disc.<v><ext> in the cache directory, malloc'd */
static char *cached(const char *v, const char *ext) {
    char name[16];

    snprintf(name, sizeof(name), "disc.%s%s", v, ext);
    return host_path_in(host_cache_dir(), name);
}

/* the .bin unpacked before from a zip with this CRC and size (disc.<v>.txt
   has them, and whether its sha1 was the original disc's), malloc'd */
static char *unpacked(const char *v, const char *want, uint64_t size, int check) {
    char *bin = cached(v, ".bin");
    char *note = cached(v, ".txt");
    char have[64] = "";
    struct stat st;
    FILE *f = note ? fopen(note, "r") : NULL;

    if (f) {
        if (!fgets(have, sizeof(have), f)) {
            *have = '\0';
        }
        fclose(f);
    }
    free(note);
    if (bin && strncmp(have, want, strlen(want)) == 0 && stat(bin, &st) == 0 && (uint64_t) st.st_size == size &&
        (!check || strstr(have, " original"))) {
        return bin;
    }
    free(bin);
    return NULL;
}

/* a zip: its .bin unpacked into the cache directory as disc.<v>.bin, or
   the one unpacked before; its path, malloc'd, NULL: disc_err says why */
static char *zip_disc(const char *path, int check) {
    char *part = cached(PORT_VERSION_NAME, ".part");
    char *bin = NULL, *note = NULL;
    char want[64], why[1200], is[4] = "";
    uint32_t crc;
    uint64_t size;
    uint8_t sum[20];
    const char *v;
    FILE *f;
    int i;

    if (!part) {
        snprintf(disc_err, sizeof(disc_err), "no directory to unpack %s in: unpack it, and give the .cue", path);
        return NULL;
    }
    if (!host_zip_find(path, &crc, &size, why, sizeof(why))) {
        snprintf(disc_err, sizeof(disc_err), "%s", why);
        goto fail;
    }
    snprintf(want, sizeof(want), "%08x %llu", crc, (unsigned long long) size);
    for (i = 0; i < NDISCS; i++) {
        bin = host_plays(discs[i].version) ? unpacked(discs[i].version, want, size, check) : NULL;
        if (bin) {
            free(part);
            return bin;
        }
    }
    port_log("unpacking %s (%u MB) into %s\n", path, (unsigned) (size >> 20), part);
    host_make_dirs(part);
    if (!host_zip_unpack(path, part, sum, why, sizeof(why))) {
        snprintf(disc_err, sizeof(disc_err), "%s", why);
        goto fail;
    }
    v = host_disc_known(sum);
    if (v) {
        snprintf(is, sizeof(is), "%s", v);
        if (!host_plays(v)) {
            wrong_version(path, v);
        }
    } else if (image_open(part)) { /* (a changed one, or not even the game's) */
        snprintf(is, sizeof(is), "%s", version);
        if (check) {
            changed(path, sum);
        }
    } else if (strstr(disc_err, part) == disc_err) {
        char rest[1200];

        snprintf(rest, sizeof(rest), "%s", disc_err + strlen(part));
        snprintf(disc_err, sizeof(disc_err), "%s%s", path, rest);
    }
    disc_close();
    if (*disc_err) {
        remove(part);
        goto fail;
    }
    bin = cached(is, ".bin");
    note = cached(is, ".txt");
    if (bin && note) {
        remove(note);
        remove(bin);
    }
    if (!bin || !note || rename(part, bin) != 0) {
        snprintf(disc_err, sizeof(disc_err), "can't write %s", bin ? bin : part);
        remove(part);
        goto fail;
    }
    f = fopen(note, "w");
    if (f) {
        fprintf(f, "%s%s\n", want, v ? " original" : "");
        fclose(f);
    }
    free(part);
    free(note);
    return bin;
fail:
    free(bin);
    free(part);
    free(note);
    return NULL;
}

int host_disc_try(const char *path, int check) {
    int ok;

    disc_close();
    disc_err[0] = '\0';
    if (ends(path, ".zip")) {
        char *bin = zip_disc(path, check);

        ok = bin && image_open(bin);
        free(bin);
    } else if (ends(path, ".7z") || ends(path, ".rar") || ends(path, ".chd") || ends(path, ".ecm") ||
               ends(path, ".pbp") || ends(path, ".cso")) {
        snprintf(disc_err, sizeof(disc_err), "%s is packed in a way this program can't read. It needs %s", path, NEEDS);
        ok = 0;
    } else {
        ok = image_open(path) && (!check || image_check());
    }
    if (!ok) {
        disc_close();
    }
    return ok;
}

const char *host_disc_error(void) {
    return disc_err;
}

const char *host_disc_path(void) {
    return opened;
}
