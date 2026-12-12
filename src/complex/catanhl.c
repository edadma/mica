/* catanhl (C17 §7.3.6.3): long double is binary64, so this is catanh. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex catanhl(long double complex z)
{
    return catanh((double complex)z);
}
