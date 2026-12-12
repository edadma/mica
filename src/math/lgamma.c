/* lgamma: log |Γ(x)| (C99 §7.12.8.3, F.9.5.3). Between -8 and 8 the logarithm of __yalibc_gamma_small's
   pair, so near the zeros at 1 and 2, where that pair is 1 plus a small part kept whole, the result
   keeps its relative precision; from 8, __yalibc_lgamma_big; past 2^1000, x (log x - 1) scaled once,
   overflowing with ERANGE; at or below -8, __yalibc_lgamma_neg. Near the zeros below -2 the error is
   small absolutely, not relatively. Below 2^-54 in magnitude it is -log |x|. lgamma 1 and 2 are +0,
   ±∞ +∞, and a non-positive integer +∞ with ERANGE (a pole) (docs/libc.md § Transcendental
   functions). signgam (POSIX.1-2024, XSI) is left the sign of Γ(x): -1 where x is negative and the
   integer below it odd, 1 everywhere else — a NaN, an infinity and a pole among them, where POSIX
   leaves it unspecified. */
#include <math.h>
#include <errno.h>
#include "__math.h"

double lgamma(double x)
{
    struct __yalibc_dd g, p;
    double a, s, e;

    signgam = 1;
    if (x != x)
        return x;
    if (x == HUGE_VAL || x == -HUGE_VAL)
        return HUGE_VAL;
    if (x <= 0 && x == floor(x)) {
        errno = ERANGE;
        return HUGE_VAL;
    }
    if (x < 0) {
        a = floor(x);
        if (a * 0.5 != floor(a * 0.5))
            signgam = -1;
    }
    a = x < 0 ? -x : x;
    if (a < 0x1p-54)
        return -__yalibc_log_dd(a, 0).hi;
    if (x >= 8) {
        if (x > 0x1p1000) {
            g = __yalibc_log_dd(x, 0);
            __YALIBC_TWO_SUM(s, e, g.hi, -1.0);
            p = __yalibc_mul_dd(x * 0x1p-64, s);
            return __yalibc_scaled(p.hi + (p.lo + x * 0x1p-64 * (e + g.lo)), 64, 1);
        }
        return __yalibc_lgamma_big(x).hi;
    }
    if (x > -8) {
        g = __yalibc_gamma_small(x);
        if (g.hi < 0) {
            g.hi = -g.hi;
            g.lo = -g.lo;
        }
        return __yalibc_log_dd(g.hi, g.lo).hi;
    }
    return __yalibc_lgamma_neg(x).hi;
}
