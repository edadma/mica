/* acoshl: long double has double's format, so this is acosh. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double acoshl(long double x)
{
    return acosh((double)x);
}
