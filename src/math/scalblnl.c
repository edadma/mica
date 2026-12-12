/* scalblnl: long double has double's format, so this is scalbln. */
#include <math.h>

long double scalblnl(long double x, long n)
{
    return scalbln((double)x, n);
}
