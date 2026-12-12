/* cacosl (C17 §7.3.5.1): long double is binary64, so this is cacos. */
#include <complex.h>

long double complex cacosl(long double complex z)
{
    return cacos((double complex)z);
}
