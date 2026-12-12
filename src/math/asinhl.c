/* asinhl: long double has double's format, so this is asinh. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double asinhl(long double x)
{
    return asinh((double)x);
}
