/* casinhl (C17 §7.3.6.2): long double is binary64, so this is casinh. */
#include <complex.h>

long double complex casinhl(long double complex z)
{
    return casinh((double complex)z);
}
