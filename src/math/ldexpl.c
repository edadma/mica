/* ldexpl: long double has double's format and FLT_RADIX is 2, so this is scalbn. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double ldexpl(long double x, int n)
{
    return scalbn((double)x, n);
}
