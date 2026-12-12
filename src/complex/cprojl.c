/* cprojl (C11 §7.3.9.5): long double is binary64, so this is cproj. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex cprojl(long double complex z)
{
    return cproj((double complex)z);
}
