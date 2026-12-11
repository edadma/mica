/* atanhf (C99 §7.12.5.3, F.9.2.3): sign · log((1 + |x|)/(1 - |x|))/2, numerator and denominator exact
   pairs, the quotient a pair (__yalibc_div_ff) and its logarithm __yalibc_logf_k's. ±0 and a tiny x are
   themselves, a subnormal one with ERANGE; ±1 is ±∞ with ERANGE (a pole); |x| > 1 is a NaN with EDOM
   (docs/libc.md § The float forms). */
#include <math.h>
#include <errno.h>
#include "__math.h"

float atanhf(float x)
{
    struct __yalibc_ff q;
    float a = x < 0.0f ? -x : x, nh, nl, dh, dl;

    if (x != x)
        return x + x;
    if (a > 1.0f) {
        errno = EDOM;
        return NAN;
    }
    if (a == 1.0f) {
        errno = ERANGE;
        return x < 0.0f ? -HUGE_VALF : HUGE_VALF;
    }
    if (a < 0x1p-12f)
        return __yalibc_tinyf(x);
    __YALIBC_FTWO_SUM(nh, nl, 1.0f, a);
    __YALIBC_FTWO_SUM(dh, dl, 1.0f, -a);
    q = __yalibc_div_ff(nh, nl, dh, dl);
    q = __yalibc_logf_k(q.hi, q.lo);
    a = (q.hi + q.lo) * 0.5f;
    return x < 0.0f ? -a : a;
}
