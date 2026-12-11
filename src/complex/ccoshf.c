/* ccoshf (C17 §7.3.6.4): ccosh in float arithmetic, with Annex G.6.2.4's special values and the
   signs chosen as ccosh's. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

float complex ccoshf(float complex z)
{
    float x = crealf(z);
    float y = cimagf(z);
    float n;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLXF(coshf(x), copysignf(0.0f, x) * y);
        return __yalibc_ccoshf_k(x, y, 0);
    }
    if (x == 0)
        return CMPLXF(y - y, copysignf(0.0f, x) * (y < 0 ? -1.0f : 1.0f));
    if (isinf(x)) {
        if (!isfinite(y))
            return CMPLXF(HUGE_VALF, y - y);
        if (y == 0)
            return CMPLXF(HUGE_VALF, copysignf(0.0f, x) * y);
        return CMPLXF(HUGE_VALF * cosf(y), x * sinf(y));
    }
    if (y == 0)
        return CMPLXF(x, y);
    n = (x - x) * (y - y);
    return CMPLXF(n, n);
}
