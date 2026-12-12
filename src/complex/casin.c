/* casin (C17 §7.3.5.2): -i casinh(iz), as Annex G.6 defines it, so its special values and signs are
   casinh's at iz = -y + ix, turned back by -i; the branch cuts lie along the real axis beyond ±1. */
#include <complex.h>

double complex casin(double complex z)
{
    double complex w = casinh(CMPLX(-cimag(z), creal(z)));

    return CMPLX(cimag(w), -creal(w));
}
