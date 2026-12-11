/* cexp (C11 §7.3.7.1): e^x (cos y + i sin y) for z = x + iy, with Annex G.6.3.1's special values.
   Where e^x alone would overflow but a part need not, e^(x/2) is applied twice. */
#include <complex.h>
#include <math.h>

double complex cexp(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double c, s, h;

    if (y == 0 && !isnan(x))
        return CMPLX(exp(x), y);
    if (isinf(x) && !isfinite(y)) {
        if (x < 0)
            return CMPLX(0.0, isnan(y) ? 0.0 : copysign(0.0, y));
        return CMPLX(x, y - y);
    }
    if (isnan(x))
        return CMPLX(x, y == 0 ? y : x);
    if (!isfinite(y))
        return CMPLX(y - y, y - y);

    c = cos(y);
    s = sin(y);
    if (isinf(x))
        return CMPLX(copysign(x < 0 ? 0.0 : x, c), copysign(x < 0 ? 0.0 : x, s));
    if (x > 709.78) {
        h = exp(x * 0.5);
        return CMPLX(c * h * h, s * h * h);
    }
    h = exp(x);
    return CMPLX(c * h, s * h);
}
