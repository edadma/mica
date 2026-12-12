/* casinh (C17 §7.3.6.2): the inverse hyperbolic sine, its imaginary part in [-π/2, π/2], the branch
   cuts along the imaginary axis beyond ±i — x = +0 gives the right side, -0 the left. casinh is odd
   and casinh(conj z) = conj(casinh z), so the real part takes x's sign and the imaginary part y's; for
   finite z they are casin(|y| + i|x|)'s imaginary and real parts, acosh A and atan2(|y|, d) of
   __yalibc_casin_k(|y|, |x|) (casinh z = -i casin(iz), Annex G.6); a real z is asinh x + i y, and
   ±0 + iy for |y| <= 1 is ±0 + i asin y. Annex G.6.2.2's special values, and where G leaves the
   real part's sign open, casinh(NaN ± i∞) is +∞ + iNaN. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

double complex casinh(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double complex k;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLX(asinh(x), y);
        if (x == 0 && fabs(y) <= 1)
            return CMPLX(x, asin(y));
        k =__yalibc_casin_k(fabs(y), fabs(x));
        return CMPLX(copysign(cimag(k), x), copysign(atan2(fabs(y), creal(k)), y));
    }
    if (isinf(y)) {
        if (isnan(x))
            return CMPLX(INFINITY, x);
        return CMPLX(copysign(INFINITY, x), copysign(isinf(x) ? 0x1.921fb54442d18p-1 : 0x1.921fb54442d18p+0, y));
    }
    if (isinf(x))
        return CMPLX(x, isnan(y) ? y : copysign(0.0, y));
    if (isnan(x) && y == 0)
        return CMPLX(x, y);
    return CMPLX(x + y, x + y);
}
