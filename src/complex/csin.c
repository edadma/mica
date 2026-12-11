/* csin (C17 §7.3.5.5): -i csinh(iz), as Annex G.6 defines it, so its special values and signs are
   csinh's at iz = -y + ix, turned back by -i. */
#include <complex.h>

double complex csin(double complex z)
{
    double complex w = csinh(CMPLX(-cimag(z), creal(z)));

    return CMPLX(cimag(w), -creal(w));
}
