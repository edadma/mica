/* __yalibc_ccoshf_k: __yalibc_ccosh_k in float arithmetic — cosh x cos y + i sinh x sin y (odd 0) or
   sinh x cos y + i cosh x sin y (odd 1) for finite x and y. Below |x| = 12 each part is a product of
   coshf, sinhf, cosf and sinf; from there cosh x and sinh x are ±e^|x|/2 to well under an ulp, and
   e^|x| is (e^(|x|/2))^2, e^(|x|/2) a pair from __yalibc_expf_k — its low part, up to some 4% of
   the high, first summed into it so the square's lo^2 is negligible — so a part overflows only where
   its value does — to |x| = 200, past which every nonzero part does — and each part is rounded once by
   __yalibc_scaledf. */
#include <complex.h>
#include <math.h>
#include "../math/__math.h"
#include "__complex.h"

/* v · (e.hi + e.lo) · 2^k, rounded once, for a nonzero v: the sine or cosine of a nonzero y. */
static float part(float v, struct __yalibc_ff e, int k)
{
    struct __yalibc_ff p;

    if (fabsf(v) < 0x1p-100f) {
        v *= 0x1p60f;
        k -= 60;
    }
    p = __yalibc_mul_ff(v, e.hi);
    return __yalibc_scaledf(p.hi, p.lo + v * e.lo, k, 1);
}

float complex __yalibc_ccoshf_k(float x, float y, int odd)
{
    struct __yalibc_ff h, e;
    float a = fabsf(x), c = cosf(y), s = sinf(y), re, im;
    int n;

    if (a < 12) {
        if (odd)
            return CMPLXF(sinhf(x) * c, coshf(a) * s);
        return CMPLXF(coshf(a) * c, sinhf(x) * s);
    }
    if (a > 200)
        a = 200;
    h = __yalibc_expf_k(0.5f * a, 0, &n);
    __YALIBC_FFAST_TWO_SUM(h.hi, h.lo, h.hi, h.lo);
    e = __yalibc_mul_ff(h.hi, h.hi);
    e.lo += 2 * h.hi * h.lo;
    re = part(c, e, 2 * n - 1);
    im = part(s, e, 2 * n - 1);
    if (x < 0) {
        if (odd)
            re = -re;
        else
            im = -im;
    }
    return CMPLXF(re, im);
}
