/* ldexpl: long double has double's format and FLT_RADIX is 2, so this is scalbn. */
#include <math.h>

long double ldexpl(long double x, int n)
{
    return scalbn((double)x, n);
}
