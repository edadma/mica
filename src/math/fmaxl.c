/* fmaxl: long double has double's format, so this is fmax. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double fmaxl(long double x, long double y)
{
    return fmax((double)x, (double)y);
}
