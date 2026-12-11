/* csinh (C17 §7.3.6.5): sinh x cos y + i cosh x sin y for z = x + iy, with Annex G.6.2.5's special
   values. Where G leaves a sign open — csinh(±0 + i∞), csinh(±0 + iNaN), csinh(±∞ + i∞) and
   csinh(±∞ + iNaN) — the real part is x itself. */
#include <complex.h>
#include <math.h>
#include "__complex.h"

double complex csinh(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double n;

    if (isfinite(x) && isfinite(y)) {
        if (y == 0)
            return CMPLX(sinh(x), y);
        return __yalibc_ccosh_k(x, y, 1);
    }
    if (x == 0)
        return CMPLX(x, y - y);
    if (isinf(x)) {
        if (!isfinite(y))
            return CMPLX(x, y - y);
        if (y == 0)
            return CMPLX(x, y);
        return CMPLX(x * cos(y), HUGE_VAL * sin(y));
    }
    if (y == 0)
        return CMPLX(x, y);
    n = (x - x) * (y - y);
    return CMPLX(n, n);
}
