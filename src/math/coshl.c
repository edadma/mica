/* coshl: long double has double's format, so this is cosh. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double coshl(long double x)
{
    return cosh((double)x);
}
