/* MechaJudgeLA: the sound a little faster or slower: 16 input frames under
   a Kaiser-windowed sinc for each output frame, its 256 phases a table
   with the ones between on a line */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "drift.h"

#define TAPS 16
#define PHASES 256

struct Drift {
    float sinc[PHASES + 1][TAPS];
    float in[TAPS * 2]; /* the last TAPS frames in, the oldest first */
    double at;          /* where the next output is: 0 to 1 between the middle two */
};

static double bessel(double x) {
    double sum = 1, term = 1;
    int k;

    for (k = 1; k < 30; k++) {
        term *= (x / 2 / k) * (x / 2 / k);
        sum += term;
    }
    return sum;
}

Drift *drift_create(void) {
    const double pi = 3.14159265358979323846, beta = 7;
    Drift *d = calloc(1, sizeof(*d));
    int p, i;

    for (p = 0; d && p <= PHASES; p++) {
        double sum = 0;

        for (i = 0; i < TAPS; i++) {
            double x = i - (TAPS / 2 - 1) - (double) p / PHASES, r = x / (TAPS / 2);
            double v = x == 0 ? 1 : sin(pi * x) / (pi * x);

            v *= r * r < 1 ? bessel(beta * sqrt(1 - r * r)) / bessel(beta) : 0;
            d->sinc[p][i] = (float) v;
            sum += v;
        }
        for (i = 0; i < TAPS; i++) {
            d->sinc[p][i] /= (float) sum;
        }
    }
    return d;
}

static int16_t cut(float v) {
    return (int16_t) (v <= -32768 ? -32768 : v >= 32767 ? 32767 : lrintf(v));
}

size_t drift_run(Drift *d, const int16_t *in, size_t n, double step, int16_t *out, size_t max) {
    size_t made = 0;

    for (; n > 0; n--, in += 2) {
        memmove(d->in, d->in + 2, sizeof(d->in) - 2 * sizeof(d->in[0]));
        d->in[TAPS * 2 - 2] = in[0];
        d->in[TAPS * 2 - 1] = in[1];
        while (d->at < 1 && made < max) {
            float ph = (float) d->at * PHASES;
            int p = (int) ph, i;
            float f = ph - (float) p, l = 0, r = 0;

            if (p >= PHASES) {
                p = PHASES - 1;
                f = 1;
            }
            for (i = 0; i < TAPS; i++) {
                float c = d->sinc[p][i] + (d->sinc[p + 1][i] - d->sinc[p][i]) * f;

                l += c * d->in[i * 2];
                r += c * d->in[i * 2 + 1];
            }
            out[made * 2] = cut(l);
            out[made * 2 + 1] = cut(r);
            made++;
            d->at += step;
        }
        d->at -= 1;
    }
    return made;
}
