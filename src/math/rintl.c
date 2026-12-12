/* rintl: long double has double's format, so this is rint. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double rintl(long double x)
{
    return rint((double)x);
}
