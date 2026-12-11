/* ccosh (C17 §7.3.6.4): cosh x cos y + i sinh x sin y for z = x + iy, with Annex G.6.2.4's special
   values. Where G leaves a sign open: ccosh(±0 + i∞) and ccosh(±0 + iNaN) are NaN + i0, the zero
   with x's sign times y's (a NaN's counting as +); ccosh(±∞ + i∞) is +∞ + iNaN; ccosh(NaN + i0) is
   NaN + i0 with y's sign. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

double complex ccosh(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double n;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLX(cosh(x), copysign(0.0, x) * y);
        return __yalibc_ccosh_k(x, y, 0);
    }
    if (x == 0)
        return CMPLX(y - y, copysign(0.0, x) * (y < 0 ? -1.0 : 1.0));
    if (isinf(x)) {
        if (!isfinite(y))
            return CMPLX(HUGE_VAL, y - y);
        if (y == 0)
            return CMPLX(HUGE_VAL, copysign(0.0, x) * y);
        return CMPLX(HUGE_VAL * cos(y), x * sin(y));
    }
    if (y == 0)
        return CMPLX(x, y);
    n = (x - x) * (y - y);
    return CMPLX(n, n);
}
