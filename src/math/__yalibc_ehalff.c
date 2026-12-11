/* __yalibc_ehalff: e^a/2 + sign · e^-a/2 for 2^-12 <= a <= 89.5, rounded once: e^a from __yalibc_expf_k as a
   pair, e^-a = sign/e^a a pair too (__yalibc_div_ff), so sinh's cancellation near 0.5 costs nothing;
   past 10.5, where e^-a is below 2^-30 of the result, e^a/2 alone, scaled once, overflowing with
   ERANGE (docs/libc.md § The float forms). */
#include "__math.h"

float __yalibc_ehalff(float a, float sign)
{
    union __yalibc_fbits p;
    struct __yalibc_ff y, f;
    float s, e;
    int n;

    y = __yalibc_expf_k(a, 0.0f, &n);
    if (a > 10.5f)
        return __yalibc_scaledf(y.hi, y.lo, n - 1, 1);
    p.u = (__yalibc_u32)(n + 127) << 23;
    y.hi *= p.f;
    y.lo *= p.f;
    f = __yalibc_div_ff(sign, 0.0f, y.hi, y.lo);
    __YALIBC_FTWO_SUM(s, e, y.hi, f.hi);
    return (s + (e + y.lo + f.lo)) * 0.5f;
}
