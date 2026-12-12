/* y1f: y1 for a float — and, compiled with __YALIBC_BESSEL_DOUBLE, the small tier's y1 — over
   __yalibc_besself: a NaN with EDOM for a negative x, the negative infinity with ERANGE at 0 and
   where -2/(π x) overflows, 0 at +∞ (README.md § Bessel functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

__YALIBC_BT __YALIBC_BN(y1)(__YALIBC_BT x)
{
    __YALIBC_BT r[2];

    if (x != x)
        return x;
    if (x < 0) {
        errno = EDOM;
        return NAN;
    }
    if (x == __YALIBC_BV(HUGE_VAL, HUGE_VALF))
        return 0;
    r[1] = -__YALIBC_BV(HUGE_VAL, HUGE_VALF);
    if (x != 0)
        __YALIBC_BK(x, 1, r);
    if (r[1] == -__YALIBC_BV(HUGE_VAL, HUGE_VALF))
        errno = ERANGE;
    return r[1];
}
