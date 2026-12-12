/* cimagl (C11 §7.3.9.2): long double is binary64, so this is cimag. */
#include <complex.h>
#include "__ldbl_is_dbl.h"

long double cimagl(long double complex z)
{
    return cimag((double complex)z);
}
