/* atanhl: long double has double's format, so this is atanh. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double atanhl(long double x)
{
    return atanh((double)x);
}
