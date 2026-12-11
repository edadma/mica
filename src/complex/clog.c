/* clog (C11 §7.3.7.2): log |z| + i arg z, the imaginary part atan2's, in [-π, π], so the branch cut
   along the negative real axis gives π above it and -π below. Annex G.6.3.2's special values are
   hypot's, log's and atan2's own. Where |z|^2 lies in [1/4, 4], log |z| is log1p(x^2 + y^2 - 1) / 2,
   the squares exact as pairs (fma) and summed without losing what cancels, so a modulus near 1 keeps
   its real part's digits; beyond it, a modulus that would overflow or lose bits to underflow is
   scaled by a power of 2 first. */
#include <complex.h>
#include <math.h>

double complex clog(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double a = fabs(x), b = fabs(y), t, re;

    if (b > a) {
        t = a;
        a = b;
        b = t;
    }
    if (a < 2.0 && a * a + b * b >= 0.25) {
        double aa = a * a, ae = fma(a, a, -aa);
        double bb = b * b, be = fma(b, b, -bb);
        double s1 = aa - 1.0, v1 = s1 - aa, e1 = (aa - (s1 - v1)) + (-1.0 - v1);
        double s2 = s1 + bb, v2 = s2 - s1, e2 = (s1 - (s2 - v2)) + (bb - v2);

        re = 0.5 * log1p(s2 + (e1 + e2 + ae + be));
    } else if (a > 0x1p1000)
        re = log(hypot(x * 0x1p-8, y * 0x1p-8)) + 8 * 0.6931471805599453;
    else if (a < 0x1p-1000 && a > 0)
        re = log(hypot(x * 0x1p600, y * 0x1p600)) - 600 * 0.6931471805599453;
    else
        re = log(hypot(x, y));
    return CMPLX(re, atan2(y, x));
}
