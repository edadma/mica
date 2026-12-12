/* casinhf (C17 §7.3.6.2): casinh of the float argument, each part rounded once to float — every float
   is a double and every special value and sign survives the rounding, so it is casinh's in float. */
#include <complex.h>

float complex casinhf(float complex z)
{
    double complex w = casinh(CMPLX(crealf(z), cimagf(z)));

    return CMPLXF((float)creal(w), (float)cimag(w));
}
