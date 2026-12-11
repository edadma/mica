/* ctanhl (C17 §7.3.6.6): long double is binary64, so this is ctanh. */
#include <complex.h>

long double complex ctanhl(long double complex z)
{
    return ctanh((double complex)z);
}
