/* conj (C11 §7.3.9.4): the imaginary part's sign reversed, nothing else touched — a NaN's sign too. */
#include <complex.h>

double complex conj(double complex z)
{
    return CMPLX(creal(z), -cimag(z));
}
