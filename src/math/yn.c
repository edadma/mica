/* yn: the Bessel function of the second kind of order n (POSIX.1-2024, XSI); Y(-n) = (-1)^n Y(n).
   A negative x is a domain error (a NaN, EDOM). Orders 0 and 1 are y0 and y1; a greater one comes
   upward from Y0 and Y1 by the recurrence, in which Y dominates, in pairs — the values rescaled by
   2^-300 as they grow, so a result is rounded once, and one too great (as at 0, a pole) is ∓HUGE_VAL
   with ERANGE (README.md § Bessel functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

double yn(int n, double x)
{
    struct __yalibc_dd r[2], inv, a, b, t;
    long m = n, k;
    int minus = 0, e = 0;
    double v;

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
        return y0(x);
    if (m == 1) {
        v = y1(x);
        return minus ? -v : v;
    }
    if (x == HUGE_VAL)
        return minus ? -0.0 : 0.0;
    /* Below 2^-512 even Y2, some -(4/π) / x^2, overflows. */
    if (x < 0x1p-512)
        e = 4;
    else {
        __yalibc_bessel(x, 1, r);
        inv.hi = 2;
        inv.lo = 0;
        a.hi = x;
        a.lo = 0;
        inv = __yalibc_div_dd(inv, a);
        a = r[0];
        b = r[1];
        for (k = 1; k < m && e < 4; k++) {
            t = __yalibc_bessel_step(inv, k, b, a);
            a = b;
            b = t;
            if (b.hi > 0x1p300 || b.hi < -0x1p300) {
                a.hi *= 0x1p-300;
                a.lo *= 0x1p-300;
                b.hi *= 0x1p-300;
                b.lo *= 0x1p-300;
                e++;
            }
        }
    }
    if (e >= 4) {
        errno = ERANGE;
        return minus ? HUGE_VAL : -HUGE_VAL;
    }
    v = b.hi + b.lo;
    if (e)
        v = __yalibc_scaled(v, 300 * e, 0);
    return minus ? -v : v;
}
