/* csinl (C17 §7.3.5.5): long double is binary64, so this is csin. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex csinl(long double complex z)
{
    return csin((double complex)z);
}
