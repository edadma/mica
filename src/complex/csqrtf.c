/* csqrtf (C11 §7.3.8.3): the square root in the right half-plane in float arithmetic, its real part
   never negative, the branch cut along the negative real axis giving +i sqrt|x| above it and
   -i sqrt|x| below, with Annex G.6.4.2's special values. With t = sqrt((|x| + |z|) / 2) the parts are
   t and y / 2t, the larger one t. A modulus that would overflow, or lose bits to underflow, is scaled
   by an even power of 2 first. */
#include <complex.h>
#include <math.h>

float complex csqrtf(float complex z)
{
    float x = crealf(z);
    float y = cimagf(z);
    float a, b, t;
    int k = 0;

    if (isinf(y))
        return CMPLXF(INFINITY, y);
    if (isinf(x)) {
        if (x > 0)
            return CMPLXF(x, isnan(y) ? y : copysignf(0.0f, y));
        if (isnan(y))
            return CMPLXF(y, INFINITY);
        return CMPLXF(0.0f, copysignf(INFINITY, y));
    }
    if (isnan(x) || isnan(y))
        return CMPLXF(x + y, x + y);
    if (x == 0 && y == 0)
        return CMPLXF(0.0f, y);

    a = fabsf(x);
    b = fabsf(y);
    if (a > 0x1p124f || b > 0x1p124f) {
        a *= 0x1p-2f;
        b *= 0x1p-2f;
        k = 1;
    } else if (a < 0x1p-100f && b < 0x1p-100f) {
        a *= 0x1p60f;
        b *= 0x1p60f;
        k = -30;
    }
    t = sqrtf((a + hypotf(a, b)) * 0.5f);
    b = b / (2 * t);
    t = scalbnf(t, k);
    b = scalbnf(b, k);
    if (x >= 0)
        return CMPLXF(t, copysignf(b, y));
    return CMPLXF(b, copysignf(t, y));
}
