/* clogf (C11 §7.3.7.2): log |z| + i arg z in float arithmetic, the imaginary part atan2f's, in
   [-π, π], so the branch cut along the negative real axis gives π above it and -π below. Annex
   G.6.3.2's special values are hypotf's, logf's and atan2f's own. Where |z|^2 lies in [1/4, 4],
   log |z| is log1pf(x^2 + y^2 - 1) / 2, the squares exact as pairs (fmaf) and summed without losing
   what cancels; beyond it, a modulus that would overflow or lose bits to underflow is scaled by a
   power of 2 first. */
#include <complex.h>
#include <math.h>

float complex clogf(float complex z)
{
    float x = crealf(z);
    float y = cimagf(z);
    float a = fabsf(x), b = fabsf(y), t, re;

    if (b > a) {
        t = a;
        a = b;
        b = t;
    }
    if (a < 2.0f && a * a + b * b >= 0.25f) {
        float aa = a * a, ae = fmaf(a, a, -aa);
        float bb = b * b, be = fmaf(b, b, -bb);
        float s1 = aa - 1.0f, v1 = s1 - aa, e1 = (aa - (s1 - v1)) + (-1.0f - v1);
        float s2 = s1 + bb, v2 = s2 - s1, e2 = (s1 - (s2 - v2)) + (bb - v2);

        re = 0.5f * log1pf(s2 + (e1 + e2 + ae + be));
    } else if (a > 0x1p120f)
        re = logf(hypotf(x * 0x1p-8f, y * 0x1p-8f)) + 8 * 0.693147182f;
    else if (a < 0x1p-120f && a > 0)
        re = logf(hypotf(x * 0x1p60f, y * 0x1p60f)) - 60 * 0.693147182f;
    else
        re = logf(hypotf(x, y));
    return CMPLXF(re, atan2f(y, x));
}
