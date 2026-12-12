/* cacoshl (C17 §7.3.6.1): long double is binary64, so this is cacosh. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex cacoshl(long double complex z)
{
    return cacosh((double complex)z);
}
