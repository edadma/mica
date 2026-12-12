/* catanl (C17 §7.3.5.3): long double is binary64, so this is catan. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex catanl(long double complex z)
{
    return catan((double complex)z);
}
