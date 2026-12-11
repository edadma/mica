/* __yalibc_ccosh_k: cosh x cos y + i sinh x sin y (odd 0, ccosh's) or sinh x cos y + i cosh x sin y
   (odd 1, csinh's), for finite x and y. Below |x| = 22 each part is a product of yalibc's cosh, sinh,
   cos and sin; from there cosh x and sinh x are ±e^|x|/2 to well under an ulp, and e^|x| is
   (e^(|x|/2))^2, e^(|x|/2) a pair from __yalibc_expk, so a part overflows only where its value does —
   to |x| = 1460, past which every nonzero part does — and each part is rounded once by
   __yalibc_scaled. */
#include <complex.h>
#include <math.h>
#include "../math/__math.h"
#include "__complex.h"

/* v · (e.hi + e.lo) · 2^k, rounded once, for a nonzero v: the sine or cosine of a nonzero y. */
static double part(double v, struct __yalibc_dd e, int k)
{
    struct __yalibc_dd p;

    if (fabs(v) < 0x1p-900) {
        v *= 0x1p600;
        k -= 600;
    }
    p = __yalibc_mul_dd(v, e.hi);
    return __yalibc_scaled(p.hi + (p.lo + v * e.lo), k, 1);
}

double complex __yalibc_ccosh_k(double x, double y, int odd)
{
    struct __yalibc_dd h, e;
    double a = fabs(x), c = cos(y), s = sin(y), re, im;
    int n;

    if (a < 22) {
        if (odd)
            return CMPLX(sinh(x) * c, cosh(a) * s);
        return CMPLX(cosh(a) * c, sinh(x) * s);
    }
    if (a > 1460)
        a = 1460;
    h = __yalibc_expk(0.5 * a, 0, &n);
    e = __yalibc_mul_dd(h.hi, h.hi);
    e.lo += 2 * h.hi * h.lo;
    re = part(c, e, 2 * n - 1);
    im = part(s, e, 2 * n - 1);
    if (x < 0) {
        if (odd)
            re = -re;
        else
            im = -im;
    }
    return CMPLX(re, im);
}
