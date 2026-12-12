/* csqrtl (C11 §7.3.8.3): long double is binary64, so this is csqrt. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex csqrtl(long double complex z)
{
    return csqrt((double complex)z);
}
