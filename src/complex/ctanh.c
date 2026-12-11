/* ctanh (C17 §7.3.6.6): for z = x + iy, (sinh x cosh x + i sin y cos y) / (sinh^2 x + cos^2 y) — the
   denominator a sum of squares, (cosh 2x + cos 2y)/2 without its cancellation — the products, the sum
   and the quotient carried as pairs. A real z is tanh x, an imaginary one i tan y; from |x| = 22 the
   real part is ±1 and the imaginary part 4 sin y cos y e^-2|x|, a signed zero once that underflows.
   Annex G.6.2.6's special values as C17 gives them (DR 471): ctanh(+0 + i∞) and ctanh(+0 + iNaN) are
   +0 + iNaN. Where G leaves a sign open, ctanh(±∞ + i∞) is ±1 + i0 with y's sign and
   ctanh(±∞ + iNaN) ±1 + i0. */
#include <complex.h>
#include <math.h>
#include "../math/__math.h"

double complex ctanh(double complex z)
{
    struct __yalibc_dd p, q, d, re, im;
    double x = creal(z);
    double y = cimag(z);
    double a, s, c, sh, n;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLX(tanh(x), y);
        if (x == 0)
            return CMPLX(x, tan(y));
        a = fabs(x);
        s = sin(y);
        c = cos(y);
        if (a >= 22)
            return CMPLX(copysign(1.0, x), s * c * (4 * exp(-2 * a)));
        sh = sinh(x);
        p = __yalibc_mul_dd(sh, sh);
        q = __yalibc_mul_dd(c, c);
        __YALIBC_TWO_SUM(d.hi, d.lo, p.hi, q.hi);
        d.lo += p.lo + q.lo;
        re = __yalibc_div_dd(__yalibc_mul_dd(sh, cosh(a)), d);
        im = __yalibc_div_dd(__yalibc_mul_dd(s, c), d);
        return CMPLX(re.hi + re.lo, im.hi + im.lo);
    }
    if (isinf(x)) {
        if (isfinite(y))
            return CMPLX(copysign(1.0, x), copysign(0.0, sin(y) * cos(y)));
        return CMPLX(copysign(1.0, x), isinf(y) ? copysign(0.0, y) : 0.0);
    }
    if (x == 0)
        return CMPLX(x, y - y);
    if (y == 0)
        return CMPLX(x, y);
    n = (x - x) * (y - y);
    return CMPLX(n, n);
}
