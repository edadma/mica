/* cproj (C11 §7.3.9.5): z itself, but a value with an infinite part — whatever the other, a NaN
   included — is the one point at infinity, INFINITY + I * copysign(0.0, cimag(z)). */
#include <complex.h>
#include <math.h>

double complex cproj(double complex z)
{
    double x = creal(z);
    double y = cimag(z);

    if (isinf(x) || isinf(y))
        return CMPLX(INFINITY, copysign(0.0, y));
    return z;
}
