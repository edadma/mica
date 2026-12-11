/* cprojf (C11 §7.3.9.5): z itself, but a value with an infinite part — whatever the other, a NaN
   included — is the one point at infinity, INFINITY + I * copysignf(0.0f, cimagf(z)). */
#include <complex.h>
#include <math.h>

float complex cprojf(float complex z)
{
    float x = crealf(z);
    float y = cimagf(z);

    if (isinf(x) || isinf(y))
        return CMPLXF(INFINITY, copysignf(0.0f, y));
    return z;
}
