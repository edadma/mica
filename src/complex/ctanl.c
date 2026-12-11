/* ctanl (C17 §7.3.5.6): long double is binary64, so this is ctan. */
#include <complex.h>

long double complex ctanl(long double complex z)
{
    return ctan((double complex)z);
}
