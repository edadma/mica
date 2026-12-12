/* tanhl: long double has double's format, so this is tanh. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double tanhl(long double x)
{
    return tanh((double)x);
}
