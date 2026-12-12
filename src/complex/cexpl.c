/* cexpl (C11 §7.3.7.1): long double is binary64, so this is cexp. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex cexpl(long double complex z)
{
    return cexp((double complex)z);
}
