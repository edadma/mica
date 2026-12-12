/* nearbyintl: long double has double's format and there is no floating-point environment for rint
   to raise anything in, so this is rint. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double nearbyintl(long double x)
{
    return rint((double)x);
}
