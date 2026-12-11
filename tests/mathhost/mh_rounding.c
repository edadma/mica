/* __yalibc_integralf's modes, whose masks are 32-bit words, and the functions that round to long and
   long long on it: halfway cases of both signs, values just below a half, the last fractional binade,
   zeros, subnormals and integers already; modff beside them. (nearbyintf is a port's second name for
   rintf, so the host runner would bind the host's.) */
#include "fb_prelude.h"

int main(void)
{
    static const float x[] = {
        2.5f, -2.5f, 0.5f, -0.5f, 1.5f, 0.49999997f, -0.0f, 0x1p-149f, 0x1.fffffep+22f, -8388607.5f,
        1e10f, 3.0f,
    };
    float ip;
    unsigned i;

    for (i = 0; i < sizeof x / sizeof x[0]; i++) {
        printf("x %u\n", i);
        T(truncf(x[i]));
        T(floorf(x[i]));
        T(ceilf(x[i]));
        T(roundf(x[i]));
        T(rintf(x[i]));
        if (x[i] < 1e9f && x[i] > -1e9f)
            printf("  %ld %ld %lld %lld\n", lrintf(x[i]), lroundf(x[i]), llrintf(x[i]), llroundf(x[i]));
        T(modff(x[i], &ip));
        T(ip);
    }
    return 0;
}
