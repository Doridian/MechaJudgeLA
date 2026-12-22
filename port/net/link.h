/* MechaJudgeLA: how a match's messages get to the other player
   (docs/NETPLAY.md, "The link"): whole messages, which may be lost, come
   late, twice or out of order.  What needs more than that repeats itself
   (session.c, netplay.c).

   So far there is one kind, for the tests: UDP between two processes of
   this machine (127.0.0.1 and nothing else).  --net-sim makes it as bad as
   an internet connection. */
#ifndef NET_LINK_H
#define NET_LINK_H

#include <stddef.h>
#include <stdint.h>

#define NL_MESSAGE_MAX 1200

typedef struct NetLink NetLink;

/* what is done to each message that arrives */
typedef struct NetSim {
    double latency; /* seconds it comes later */
    double jitter;  /* and up to so many more, each its own: so out of order too */
    double loss;    /* the part of them lost, 0 to 1 */
    double twice;   /* the part that comes twice */
    uint32_t seed;  /* which ones: 0, by the clock */
} NetSim;

/* "LATENCY,JITTER,LOSS[,TWICE[,SEED]]": milliseconds and per cent; 0 if it isn't */
int nl_sim_parse(const char *text, NetSim *sim);

/* the host's end, on 127.0.0.1:port, or the one that joins it there; NULL
   and why in err */
NetLink *nl_loopback(int is_host, int port, const NetSim *sim, char *err, size_t errlen);
void nl_close(NetLink *l);
/* (before the other's first message the host's has nowhere to go: lost) */
void nl_send(NetLink *l, const void *data, size_t size);
/* the next message, into buf (NL_MESSAGE_MAX bytes): its size, 0: none now */
size_t nl_receive(NetLink *l, uint8_t *buf);
/* the messages that came, and those --net-sim lost */
void nl_counts(const NetLink *l, unsigned long *came, unsigned long *lost);

#endif /* NET_LINK_H */
