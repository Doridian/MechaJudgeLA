/* MechaJudgeLA: link.h's. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "link.h"

int nl_sim_parse(const char *text, NetSim *sim) {
    double v[5] = { 0, 0, 0, 0, 0 };
    int n = 0, i;
    const char *p = text;

    for (;;) {
        char *end;

        if (n == 5) {
            return 0;
        }
        v[n] = strtod(p, &end);
        if (end == p || !(v[n] >= 0) || (*end != ',' && *end != 0)) {
            return 0;
        }
        n++;
        if (*end == 0) {
            break;
        }
        p = end + 1;
    }
    for (i = 0; i < 2; i++) {
        if (v[i] > 10000 || v[2 + i] > 100) {
            return 0;
        }
    }
    if (n < 3 || v[4] > 4294967295.0) {
        return 0;
    }
    sim->latency = v[0] / 1000;
    sim->jitter = v[1] / 1000;
    sim->loss = v[2] / 100;
    sim->twice = v[3] / 100;
    sim->seed = (uint32_t) v[4];
    return 1;
}

#if defined(__EMSCRIPTEN__) || defined(_WIN32)
/* (a page has no UDP; Windows' sockets aren't written for) */
NetLink *nl_loopback(int is_host, int port, const NetSim *sim, char *err, size_t errlen) {
    (void) is_host;
    (void) port;
    (void) sim;
    snprintf(err, errlen, "this build has no link between two processes");
    return NULL;
}
void nl_close(NetLink *l) { (void) l; }
void nl_send(NetLink *l, const void *data, size_t size) { (void) l; (void) data; (void) size; }
size_t nl_receive(NetLink *l, uint8_t *buf) { (void) l; (void) buf; return 0; }
void nl_counts(const NetLink *l, unsigned long *came, unsigned long *lost) { (void) l; *came = *lost = 0; }

#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

/* a message that has come and isn't due yet */
typedef struct Late {
    struct Late *next;
    double due;
    size_t size;
    uint8_t data[NL_MESSAGE_MAX];
} Late;

struct NetLink {
    int fd;
    int known; /* the other's address */
    struct sockaddr_in to;
    NetSim sim;
    uint32_t random;
    Late *late; /* by when they are due */
    unsigned long came, lost;
};

static double now_s(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double) ts.tv_sec + (double) ts.tv_nsec * 1e-9;
}

/* 0 to 1 (xorshift32; nothing of the game's) */
static double chance(NetLink *l) {
    l->random ^= l->random << 13;
    l->random ^= l->random >> 17;
    l->random ^= l->random << 5;
    return l->random / 4294967296.0;
}

NetLink *nl_loopback(int is_host, int port, const NetSim *sim, char *err, size_t errlen) {
    NetLink *l = calloc(1, sizeof(*l));
    struct sockaddr_in at;

    if (!l) {
        snprintf(err, errlen, "out of memory");
        return NULL;
    }
    if (sim) {
        l->sim = *sim;
    }
    l->random = l->sim.seed ? l->sim.seed : (uint32_t) (uint64_t) (now_s() * 1e6) * 2 + 1;
    l->fd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&at, 0, sizeof(at));
    at.sin_family = AF_INET;
    at.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    at.sin_port = htons((uint16_t) port);
    l->to = at;
    l->known = !is_host;
    if (!is_host) {
        at.sin_port = 0;
    }
    if (l->fd < 0 || bind(l->fd, (struct sockaddr *) &at, sizeof(at)) != 0 || fcntl(l->fd, F_SETFL, O_NONBLOCK) != 0) {
        snprintf(err, errlen, "127.0.0.1:%d: %s", port, strerror(errno));
        nl_close(l);
        return NULL;
    }
    return l;
}

void nl_close(NetLink *l) {
    if (!l) {
        return;
    }
    while (l->late) {
        Late *m = l->late;

        l->late = m->next;
        free(m);
    }
    if (l->fd >= 0) {
        close(l->fd);
    }
    free(l);
}

void nl_send(NetLink *l, const void *data, size_t size) {
    if (l->known && size <= NL_MESSAGE_MAX) {
        /* (one that can't go is one lost) */
        (void) !sendto(l->fd, data, size, 0, (struct sockaddr *) &l->to, sizeof(l->to));
    }
}

static void keep(NetLink *l, const uint8_t *data, size_t size, double now) {
    Late *m = malloc(sizeof(*m)), **at = &l->late;

    if (!m) {
        return;
    }
    m->due = now + l->sim.latency + l->sim.jitter * chance(l);
    m->size = size;
    memcpy(m->data, data, size);
    while (*at && (*at)->due <= m->due) {
        at = &(*at)->next;
    }
    m->next = *at;
    *at = m;
}

size_t nl_receive(NetLink *l, uint8_t *buf) {
    uint8_t data[NL_MESSAGE_MAX];
    struct sockaddr_in from;
    double now = now_s();

    for (;;) {
        socklen_t len = sizeof(from);
        ssize_t n = recvfrom(l->fd, data, sizeof(data), 0, (struct sockaddr *) &from, &len);

        if (n < 0 && errno == ECONNREFUSED) {
            continue; /* (nobody was there yet for one sent before) */
        }
        if (n <= 0) {
            break;
        }
        if (!l->known) { /* (the first to speak is who joins) */
            l->to = from;
            l->known = 1;
        }
        if (from.sin_port != l->to.sin_port || from.sin_addr.s_addr != l->to.sin_addr.s_addr) {
            continue;
        }
        l->came++;
        if (chance(l) < l->sim.loss) {
            l->lost++;
            continue;
        }
        keep(l, data, (size_t) n, now);
        if (chance(l) < l->sim.twice) {
            keep(l, data, (size_t) n, now);
        }
    }
    if (l->late && l->late->due <= now) {
        Late *m = l->late;
        size_t size = m->size;

        l->late = m->next;
        memcpy(buf, m->data, size);
        free(m);
        return size;
    }
    return 0;
}

void nl_counts(const NetLink *l, unsigned long *came, unsigned long *lost) {
    *came = l->came;
    *lost = l->lost;
}
#endif
