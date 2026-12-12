/* catanhf (C17 §7.3.6.3): catanh of the float argument, each part rounded once to float — every float
   is a double and every special value and sign survives the rounding, so it is catanh's in float. */
#include <complex.h>

float complex catanhf(float complex z)
{
    double complex w = catanh(CMPLX(crealf(z), cimagf(z)));

    return CMPLXF((float)creal(w), (float)cimag(w));
}
