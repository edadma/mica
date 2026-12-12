/* scalbnl: long double has double's format, so this is scalbn. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double scalbnl(long double x, int n)
{
    return scalbn((double)x, n);
}
