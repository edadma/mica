/* ccosl (C17 §7.3.5.4): long double is binary64, so this is ccos. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex ccosl(long double complex z)
{
    return ccos((double complex)z);
}
