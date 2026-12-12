/* ldexp: x times 2 to the n; FLT_RADIX is 2, so this is scalbn. */
#include <math.h>

double ldexp(double x, int n)
{
    return scalbn(x, n);
}
