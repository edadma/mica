/* j1f: j1 for a float — and, compiled with __YALIBC_BESSEL_DOUBLE, the small tier's j1 — over
   __yalibc_besself: odd, ±0 at ±0 and at an infinity (README.md § Bessel functions). */
#include <math.h>
#include "__math.h"

__YALIBC_BT __YALIBC_BN(j1)(__YALIBC_BT x)
{
    __YALIBC_BT r[2], a = x < 0 ? -x : x;

    if (x != x || x == 0)
        return x;
    if (a == __YALIBC_BV(HUGE_VAL, HUGE_VALF))
        return x < 0 ? -(__YALIBC_BT)0 : 0;
    __YALIBC_BK(a, 0, r);
    return x < 0 ? -r[1] : r[1];
}
