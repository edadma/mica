/* cargl (C11 §7.3.9.1): long double is binary64, so this is carg. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double cargl(long double complex z)
{
    return carg((double complex)z);
}
