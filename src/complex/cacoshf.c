/* cacoshf (C17 §7.3.6.1): cacosh of the float argument, each part rounded once to float — every float
   is a double and every special value and sign survives the rounding, so it is cacosh's in float. */
#include <complex.h>

float complex cacoshf(float complex z)
{
    double complex w = cacosh(CMPLX(crealf(z), cimagf(z)));

    return CMPLXF((float)creal(w), (float)cimag(w));
}
