/* fabsl: long double has double's format, so this is fabs. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double fabsl(long double x)
{
    return fabs((double)x);
}
