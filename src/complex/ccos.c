/* ccos (C17 §7.3.5.4): ccosh(iz), as Annex G.6 defines it, so its special values and signs are
   ccosh's at iz = -y + ix. */
#include <complex.h>

double complex ccos(double complex z)
{
    return ccosh(CMPLX(-cimag(z), creal(z)));
}
