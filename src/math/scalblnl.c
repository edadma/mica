/* scalblnl: long double has double's format, so this is scalbln. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double scalblnl(long double x, long n)
{
    return scalbln((double)x, n);
}
