/* cacosh (C17 §7.3.6.1): the inverse hyperbolic cosine, its real part never negative and its
   imaginary part in [-π, π], the branch cut along the real axis below 1 — y = +0 gives the upper side,
   -0 the lower. cacosh(conj z) = conj(cacosh z), so the imaginary part takes y's sign; for finite z
   the parts are acosh A and atan2(d, x) of __yalibc_casin_k(|x|, |y|) — cacos z's imaginary and real
   parts, cacosh being ±i cacos. A real z is +0 ± i acos x inside [-1, 1] and acosh |x| ± i(0 or π)
   beyond it, the zero or π taking y's sign. Annex G.6.2.1's special values; cacosh(±0 + iNaN) is NaN + iπ/2,
   as cacos(±0 + iNaN) = π/2 + iNaN implies, the sign G leaves open taken as +. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

double complex cacosh(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double complex k;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return fabs(x) <= 1 ? CMPLX(0.0, copysign(acos(x), y)) :
                CMPLX(acosh(fabs(x)), copysign(x < 0 ? 0x1.921fb54442d18p+1 : 0.0, y));
        k =__yalibc_casin_k(fabs(x), fabs(y));
        return CMPLX(cimag(k), copysign(atan2(creal(k), x), y));
    }
    if (isinf(y)) {
        if (isnan(x))
            return CMPLX(INFINITY, x);
        if (isinf(x))
            return CMPLX(INFINITY, copysign(x < 0 ? 0x1.2d97c7f3321d2p+1 : 0x1.921fb54442d18p-1, y));
        return CMPLX(INFINITY, copysign(0x1.921fb54442d18p+0, y));
    }
    if (isinf(x)) {
        if (isnan(y))
            return CMPLX(INFINITY, y);
        return CMPLX(INFINITY, copysign(x < 0 ? 0x1.921fb54442d18p+1 : 0.0, y));
    }
    if (x == 0)
        return CMPLX(y, 0x1.921fb54442d18p+0);
    return CMPLX(x + y, x + y);
}
