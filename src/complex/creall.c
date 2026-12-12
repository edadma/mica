/* creall (C11 §7.3.9.6): long double is binary64, so this is creal. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double creall(long double complex z)
{
    return creal((double complex)z);
}
