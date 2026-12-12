/* casinl (C17 §7.3.5.2): long double is binary64, so this is casin. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex casinl(long double complex z)
{
    return casin((double complex)z);
}
