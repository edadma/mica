/* ctan (C17 §7.3.5.6): -i ctanh(iz), as Annex G.6 defines it, so its special values and signs are
   ctanh's at iz = -y + ix, turned back by -i. */
#include <complex.h>

double complex ctan(double complex z)
{
    double complex w = ctanh(CMPLX(-cimag(z), creal(z)));

    return CMPLX(cimag(w), -creal(w));
}
