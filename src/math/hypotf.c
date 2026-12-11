/* hypotf: sqrt(x^2 + y^2) without undue overflow or underflow (C99 §7.12.7.3, F.9.4.3). With a the
   larger magnitude and b the smaller, both are scaled by the power of two that brings a into [1, 2);
   a^2 + b^2 is then formed as a pair from exact products, its square root r corrected once by the
   remainder, and the sum scaled back and rounded once — exact when the remainder is 0. When b is
   below a by more than 2^30 the answer is a + b. hypotf(±∞, y) is +∞ even for a NaN y, hypotf(x, ±0)
   is |x|; overflow sets ERANGE, and underflow when the result is inexact (docs/libc.md § The float
   forms). */
#include <math.h>
#include "__math.h"

float hypotf(float x, float y)
{
    union __yalibc_fbits va, vb;
    struct __yalibc_ff pa, pb, p;
    float a, b, s, e, sh, sl, r, res;
    int k = 0, fa, fb;

    if (x == HUGE_VALF || x == -HUGE_VALF || y == HUGE_VALF || y == -HUGE_VALF)
        return HUGE_VALF;
    if (x != x || y != y)
        return x + y;
    a = x < 0.0f ? -x : x;
    b = y < 0.0f ? -y : y;
    if (a < b) {
        s = a;
        a = b;
        b = s;
    }
    if (a == 0.0f)
        return 0.0f;
    if (b == 0.0f)
        return a;
    va.f = a;
    vb.f = b;
    if (__YALIBC_FFIELD(va) - __YALIBC_FFIELD(vb) > 30)
        return a + b;
    if (a < 0x1p-60f) {
        va.f = a * 0x1p64f;
        vb.f = b * 0x1p64f;
        k = -64;
    }
    fa = __YALIBC_FFIELD(va);
    fb = __YALIBC_FFIELD(vb);
    k += fa - 127;
    va.u = (va.u & 0x7FFFFF) | 0x3F800000;
    vb.u = (vb.u & 0x7FFFFF) | (__yalibc_u32)(fb - fa + 127) << 23;
    pa = __yalibc_mul_ff(va.f, va.f);
    pb = __yalibc_mul_ff(vb.f, vb.f);
    __YALIBC_FTWO_SUM(s, e, pa.hi, pb.hi);
    __YALIBC_FFAST_TWO_SUM(sh, sl, s, (e + pa.lo) + pb.lo);
    r = sqrtf(sh);
    p = __yalibc_mul_ff(r, r);
    res = ((sh - p.hi) - p.lo) + sl;
    return __yalibc_scaledf(r, res * 0.5f / r, k, res != 0.0f);
}
