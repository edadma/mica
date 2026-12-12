/* jnf: jn for a float — and, compiled with __YALIBC_BESSEL_DOUBLE, the small tier's jn — in the
   type's own arithmetic, by jn's method: upward from J0 and J1 for an order no greater than x/2
   (nearer x the recurrence loses a few bits, which this arithmetic has not to spare), Miller's
   algorithm downward for a greater one (rescaled as the values grow), and (x/2)^n / n! for a tiny x; a result too small for the type is 0 with ERANGE (README.md § Bessel functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

#define T __YALIBC_BT
#define GROWTH __YALIBC_BV(0x1p62, 0x1p32f)
#define TINY __YALIBC_BV(0x1p-28, 0x1p-13f)
#define LARGE __YALIBC_BV(0x1p500, 0x1p60f)
#define SCALE __YALIBC_BV(500, 60)
#define LEAST __YALIBC_BV(0x1p-1022, 0x1p-126f)

T __YALIBC_BN(jn)(int n, T x)
{
    T r[2], inv, a, b, t, fm = 0, p, v;
    long m = n, k, top;
    int minus = 0, e = 0;

    if (x != x)
        return x;
    if (m < 0) {
        m = -m;
        x = -x;
    }
    if (x < 0) {
        x = -x;
        minus = (int)(m & 1);
    }
    if (m == 0)
        return __YALIBC_BN(j0)(x);
    if (m == 1) {
        v = __YALIBC_BN(j1)(x);
        return minus ? -v : v;
    }
    if (x == 0 || x == __YALIBC_BV(HUGE_VAL, HUGE_VALF))
        return minus ? -(T)0 : 0;
    if (x < TINY) {
        v = 1;
        for (k = 1; k <= m && v != 0; k++)
            v *= x * (T)0.5 / (T)k;
    } else {
        __YALIBC_BK(x, 0, r);
        inv = 2 / x;
        if ((T)m <= x * (T)0.5) {
            a = r[0];
            b = r[1];
            for (k = 1; k < m; k++) {
                t = (T)k * inv * b - a;
                a = b;
                b = t;
            }
            return minus ? -b : b;
        }
        top = (T)m > x ? m : (long)x;
        p = 1;
        do {
            top++;
            p *= (T)top / x;
        } while (p < GROWTH);
        a = 0;
        b = 1;
        /* b is f(k) and a f(k+1). */
        for (k = top; k > 0; k--) {
            if (k == m) {
                fm = b;
                e = 0;
            }
            t = (T)k * inv * b - a;
            a = b;
            b = t;
            if (b > LARGE || b < -LARGE) {
                a /= LARGE;
                b /= LARGE;
                e++;
            }
        }
        if ((r[0] < 0 ? -r[0] : r[0]) >= (r[1] < 0 ? -r[1] : r[1]))
            v = fm / b * r[0];
        else
            v = fm / a * r[1];
        if (e)
            v = e > 4 ? 0 : __YALIBC_BN(scalbn)(v, -SCALE * e);
    }
    if (v < LEAST && v > -LEAST)
        errno = ERANGE;
    return minus ? -v : v;
}
