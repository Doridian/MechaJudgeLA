/* MechaJudgeLA: for the libraries' tests, which have no host: no emulator's
   timing is followed (port/include/port.h). */
#include "port.h"

int port_timing_following(void) {
    return 0;
}

int port_timing_call(int hook, char kind, long key, uint32_t *value) {
    (void) hook;
    (void) kind;
    (void) key;
    (void) value;
    return 0;
}

void port_timing_set_callback(int hook, void (*fn)(uint32_t a0, uint32_t a1)) {
    (void) hook;
    (void) fn;
}
