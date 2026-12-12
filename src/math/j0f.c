/* j0f: j0 for a float — and, compiled with __YALIBC_BESSEL_DOUBLE, the small tier's j0 — over
   __yalibc_besself: even, 1 at 0 and 0 at an infinity (README.md § Bessel functions). */
#include <math.h>
#include "__math.h"

__YALIBC_BT __YALIBC_BN(j0)(__YALIBC_BT x)
{
    __YALIBC_BT r[2];

    if (x != x)
        return x;
    if (x < 0)
        x = -x;
    if (x == __YALIBC_BV(HUGE_VAL, HUGE_VALF))
        return 0;
    if (x == 0)
        return 1;
    __YALIBC_BK(x, 0, r);
    return r[0];
}
