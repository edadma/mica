/* cexpf (C11 §7.3.7.1): e^x (cos y + i sin y) for z = x + iy, in float arithmetic, with Annex
   G.6.3.1's special values. Where e^x alone would overflow but a part need not, e^(x/2) is applied
   twice. */
#include <complex.h>
#include <math.h>

float complex cexpf(float complex z)
{
    float x = crealf(z);
    float y = cimagf(z);
    float c, s, h;

    if (y == 0 && !isnan(x))
        return CMPLXF(expf(x), y);
    if (isinf(x) && !isfinite(y)) {
        if (x < 0)
            return CMPLXF(0.0f, isnan(y) ? 0.0f : copysignf(0.0f, y));
        return CMPLXF(x, y - y);
    }
    if (isnan(x))
        return CMPLXF(x, y == 0 ? y : x);
    if (!isfinite(y))
        return CMPLXF(y - y, y - y);

    c = cosf(y);
    s = sinf(y);
    if (isinf(x))
        return CMPLXF(copysignf(x < 0 ? 0.0f : x, c), copysignf(x < 0 ? 0.0f : x, s));
    if (x > 88.72f) {
        h = expf(x * 0.5f);
        return CMPLXF(c * h * h, s * h * h);
    }
    h = expf(x);
    return CMPLXF(c * h, s * h);
}
