/* cabsl (C11 §7.3.8.1): long double is binary64, so this is cabs. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double cabsl(long double complex z)
{
    return cabs((double complex)z);
}
