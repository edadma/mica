/* conjl (C11 §7.3.9.4): long double is binary64, so this is conj. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex conjl(long double complex z)
{
    return conj((double complex)z);
}
