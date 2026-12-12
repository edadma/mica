/* cacosf (C17 §7.3.5.1): cacos of the float argument, each part rounded once to float — every float
   is a double and every special value and sign survives the rounding, so it is cacos's in float. */
#include <complex.h>

float complex cacosf(float complex z)
{
    double complex w = cacos(CMPLX(crealf(z), cimagf(z)));

    return CMPLXF((float)creal(w), (float)cimag(w));
}
