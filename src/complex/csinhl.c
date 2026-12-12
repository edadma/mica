/* csinhl (C17 §7.3.6.5): long double is binary64, so this is csinh. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex csinhl(long double complex z)
{
    return csinh((double complex)z);
}
