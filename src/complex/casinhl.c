/* casinhl (C17 §7.3.6.2): long double is binary64, so this is casinh. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex casinhl(long double complex z)
{
    return casinh((double complex)z);
}
