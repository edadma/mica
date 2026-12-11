/* conjf (C11 §7.3.9.4): the imaginary part's sign reversed, nothing else touched — a NaN's sign too. */
#include <complex.h>

float complex conjf(float complex z)
{
    return CMPLXF(crealf(z), -cimagf(z));
}
