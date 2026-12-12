/* clogl (C11 §7.3.7.2): long double is binary64, so this is clog. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex clogl(long double complex z)
{
    return clog((double complex)z);
}
