/* MechaJudgeLA: the sound a little faster or slower (audio.c): a stereo
   resampler whose rate may change at each call, for rates near 1 */
#ifndef HOST_DRIFT_H
#define HOST_DRIFT_H

#include <stddef.h>
#include <stdint.h>

typedef struct Drift Drift;

Drift *drift_create(void);
/* n frames in (left, right), step of them for each frame out (0.98 to
   1.02): how many came out, at most max.  The sound comes 8 frames late. */
size_t drift_run(Drift *d, const int16_t *in, size_t n, double step, int16_t *out, size_t max);

#endif /* HOST_DRIFT_H */
