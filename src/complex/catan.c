/* catan (C17 §7.3.5.3): -i catanh(iz), as Annex G.6 defines it, so its special values and signs are
   catanh's at iz = -y + ix, turned back by -i; the branch cuts lie along the imaginary axis beyond ±i. */
#include <complex.h>

double complex catan(double complex z)
{
    double complex w = catanh(CMPLX(-cimag(z), creal(z)));

    return CMPLX(cimag(w), -creal(w));
}
