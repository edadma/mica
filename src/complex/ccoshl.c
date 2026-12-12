/* ccoshl (C17 §7.3.6.4): long double is binary64, so this is ccosh. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double complex ccoshl(long double complex z)
{
    return ccosh((double complex)z);
}
