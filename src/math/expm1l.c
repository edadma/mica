/* expm1l: long double has double's format, so this is expm1. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double expm1l(long double x)
{
    return expm1((double)x);
}
