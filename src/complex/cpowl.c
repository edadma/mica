/* cpowl (C11 §7.3.8.2): long double is binary64, so this is cpow. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex cpowl(long double complex x, long double complex y)
{
    return cpow((double complex)x, (double complex)y);
}
