/* ctanhf (C17 §7.3.6.6): ctanh in float arithmetic — (sinh x cosh x + i sin y cos y) /
   (sinh^2 x + cos^2 y), the products, the sum and the quotient carried as pairs; a real z is tanhf x,
   an imaginary one i tanf y; from |x| = 10 the real part is ±1 and the imaginary part
   4 sin y cos y e^-2|x|. Annex G.6.2.6's special values and the signs chosen as ctanh's. */
#include <complex.h>
#include <math.h>
#include "../math/__math.h"

float complex ctanhf(float complex z)
{
    struct __yalibc_ff p, q, d, nr, ni, re, im;
    float x = crealf(z);
    float y = cimagf(z);
    float a, s, c, sh, n;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLXF(tanhf(x), y);
        if (x == 0)
            return CMPLXF(x, tanf(y));
        a = fabsf(x);
        s = sinf(y);
        c = cosf(y);
        if (a >= 10)
            return CMPLXF(copysignf(1.0f, x), s * c * (4 * expf(-2 * a)));
        sh = sinhf(x);
        p = __yalibc_mul_ff(sh, sh);
        q = __yalibc_mul_ff(c, c);
        __YALIBC_FTWO_SUM(d.hi, d.lo, p.hi, q.hi);
        d.lo += p.lo + q.lo;
        nr = __yalibc_mul_ff(sh, coshf(a));
        ni = __yalibc_mul_ff(s, c);
        re = __yalibc_div_ff(nr.hi, nr.lo, d.hi, d.lo);
        im = __yalibc_div_ff(ni.hi, ni.lo, d.hi, d.lo);
        return CMPLXF(re.hi + re.lo, im.hi + im.lo);
    }
    if (isinf(x)) {
        if (isfinite(y))
            return CMPLXF(copysignf(1.0f, x), copysignf(0.0f, sinf(y) * cosf(y)));
        return CMPLXF(copysignf(1.0f, x), isinf(y) ? copysignf(0.0f, y) : 0.0f);
    }
    if (x == 0)
        return CMPLXF(x, y - y);
    if (y == 0)
        return CMPLXF(x, y);
    n = (x - x) * (y - y);
    return CMPLXF(n, n);
}
