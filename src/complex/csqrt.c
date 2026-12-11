/* csqrt (C11 §7.3.8.3): the square root in the right half-plane, its real part never negative, the
   branch cut along the negative real axis giving +i sqrt|x| above it and -i sqrt|x| below (the
   imaginary part's sign is y's), with Annex G.6.4.2's special values. With t = sqrt((|x| + |z|) / 2)
   the parts are t and y / 2t, the larger one t: no subtraction, so neither part loses digits. A
   modulus that would overflow, or lose bits to underflow, is scaled by an even power of 2 first. */
#include <complex.h>
#include <math.h>

double complex csqrt(double complex z)
{
    double x = creal(z);
    double y = cimag(z);
    double a, b, t;
    int k = 0;

    if (isinf(y))
        return CMPLX(INFINITY, y);
    if (isinf(x)) {
        if (x > 0)
            return CMPLX(x, isnan(y) ? y : copysign(0.0, y));
        if (isnan(y))
            return CMPLX(y, INFINITY);
        return CMPLX(0.0, copysign(INFINITY, y));
    }
    if (isnan(x) || isnan(y))
        return CMPLX(x + y, x + y);
    if (x == 0 && y == 0)
        return CMPLX(0.0, y);

    a = fabs(x);
    b = fabs(y);
    if (a > 0x1p1020 || b > 0x1p1020) {
        a *= 0x1p-2;
        b *= 0x1p-2;
        k = 1;
    } else if (a < 0x1p-1000 && b < 0x1p-1000) {
        a *= 0x1p600;
        b *= 0x1p600;
        k = -300;
    }
    t = sqrt((a + hypot(a, b)) * 0.5);
    b = b / (2 * t);
    t = scalbn(t, k);
    b = scalbn(b, k);
    if (x >= 0)
        return CMPLX(t, copysign(b, y));
    return CMPLX(b, copysign(t, y));
}
