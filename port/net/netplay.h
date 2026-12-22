/* MechaJudgeLA: an online match of two (docs/NETPLAY.md). */
#ifndef NET_NETPLAY_H
#define NET_NETPLAY_H

/* one of its options at argv[*i] (main.c's): 1, and *i at its last word */
int net_option(int argc, char **argv, int *i);
/* those that may be in the settings' file */
int net_setting(int argc, char **argv, int *i);
/* whether this run is a match's (the options read) */
int net_on(void);
/* this machine's player: 0 the host, 1 the guest */
int net_player(void);
/* before the cards are read */
void net_prepare(void);
/* the other player found and agreed with, before the game's main */
void net_init(void);
/* the run ends in order: the other gets what it lacks */
void net_finish(void);

#endif /* NET_NETPLAY_H */
