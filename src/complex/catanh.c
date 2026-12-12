/* catanh (C17 §7.3.6.3): the inverse hyperbolic tangent, its imaginary part in [-π/2, π/2], the branch
   cuts along the real axis beyond ±1 — y = +0 gives the upper side, -0 the lower. catanh is odd and
   catanh(conj z) = conj(catanh z), so the parts take x's and y's signs and are computed for
   a = |x|, b = |y|:
   - the real part is log|1 + z|/|1 - z| / 2: log1p(4a / ((1 - a)^2 + b^2)) / 4 where that denominator
     is at least 1/4, and (log hypot(1 + a, b) - log hypot(1 - a, b)) / 2 where it is smaller, so a z
     near 1 with a tiny b — whose square would underflow — keeps its bits;
   - the imaginary part is atan2(2b, 1 - a^2 - b^2) / 2, the squares summed as pairs below 2, so a
     modulus near 1 loses nothing to cancellation;
   - a real z inside (-1, 1) is atanh x + iy, and ±0 + iy is ±0 + i atan y;
   - from |z| = 2^27, catanh z is iπ/2 + 1/z to a relative 2^-54: a/|z|^2 + i(π/2 - b/|z|^2).
   Annex G.6.2.3's special values; catanh(±1 ± i0) is ±∞ ± i0 through log's pole, which raises
   divide-by-zero. Where G leaves the real part's sign open, catanh(NaN ± i∞) is +0 ± iπ/2. */
#include <complex.h>
#include <math.h>

double complex catanh(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double a = fabs(x), b = fabs(y), t, h, re, s;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0 && a < 1)
            return CMPLX(atanh(x), y);
        if (x == 0)
            return CMPLX(x, atan(y));
        if (a >=0x1p27 || b >= 0x1p27) {
            h = hypot(a * 0x1p-2, b * 0x1p-2);
            re = a * 0x1p-2 / h / h * 0x1p-2;
            return CMPLX(copysign(re, x), copysign(0x1.921fb54442d18p+0 - b * 0x1p-2 / h / h * 0x1p-2, y));
        }
        t = 1 - a;
        if (a < 0.5 || t * t + b * b >= 0.25)
            re = 0.25 * log1p(4 * a / (t * t + b * b));
        else
            re = 0.5 * (log(hypot(1 + a, b)) - log(hypot(t, b)));
        if (a < 2 && b < 2) {
            double aa = a * a, ae = fma(a, a, -aa);
            double bb = b * b, be = fma(b, b, -bb);
            double s1 = aa - 1.0, v1 = s1 - aa, e1 = (aa - (s1 - v1)) + (-1.0 - v1);
            double s2 = s1 + bb, v2 = s2 - s1, e2 = (s1 - (s2 - v2)) + (bb - v2);

            s = -(s2 + (e1 + e2 + ae + be));
        } else
            s = t * (1 + a) - b * b;
        if (s == 0)
            s = 0.0;
        return CMPLX(copysign(re, x), copysign(0.5 * atan2(2 * b, s), y));
    }
    if (isinf(y))
        return CMPLX(isnan(x) ? 0.0 : copysign(0.0, x), copysign(0x1.921fb54442d18p+0, y));
    if (isinf(x))
        return CMPLX(copysign(0.0, x), isnan(y) ? y : copysign(0x1.921fb54442d18p+0, y));
    if (x == 0)
        return CMPLX(x, y);
    return CMPLX(x + y, x + y);
}
