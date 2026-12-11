/* csinhf (C17 §7.3.6.5): csinh in float arithmetic, with Annex G.6.2.5's special values and the
   signs chosen as csinh's. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

float complex csinhf(float complex z)
{
    float x = crealf(z);
    float y = cimagf(z);
    float n;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLXF(sinhf(x), y);
        return __yalibc_ccoshf_k(x, y, 1);
    }
    if (x == 0)
        return CMPLXF(x, y - y);
    if (isinf(x)) {
        if (!isfinite(y))
            return CMPLXF(x, y - y);
        if (y == 0)
            return CMPLXF(x, y);
        return CMPLXF(x * cosf(y), HUGE_VALF * sinf(y));
    }
    if (y == 0)
        return CMPLXF(x, y);
    n = (x - x) * (y - y);
    return CMPLXF(n, n);
}
