/* ynf: yn for a float — and, compiled with __YALIBC_BESSEL_DOUBLE, the small tier's yn — in the
   type's own arithmetic: upward from Y0 and Y1 by the recurrence; a NaN with EDOM for a negative x,
   and an infinity with ERANGE where the result is too great, as at 0 (README.md § Bessel
   functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

#define T __YALIBC_BT
#define INF __YALIBC_BV(HUGE_VAL, HUGE_VALF)

T __YALIBC_BN(yn)(int n, T x)
{
    T r[2], inv, a, b, t;
    long m = n, k;
    int minus = 0;

    if (x != x)
        return x;
    if (x < 0) {
        errno = EDOM;
        return NAN;
    }
    if (m < 0) {
        m = -m;
        minus = (int)(m & 1);
    }
    if (m == 0)
        return __YALIBC_BN(y0)(x);
    if (m == 1) {
        b = __YALIBC_BN(y1)(x);
        return minus ? -b : b;
    }
    if (x == INF)
        return minus ? -(T)0 : 0;
    b = -INF;
    if (x != 0) {
        __YALIBC_BK(x, 1, r);
        inv = 2 / x;
        a = r[0];
        b = r[1];
        for (k = 1; k < m && b != -INF && b != INF; k++) {
            t = (T)k * inv * b - a;
            a = b;
            b = t;
        }
    }
    if (b == -INF || b == INF)
        errno = ERANGE;
    return minus ? -b : b;
}
