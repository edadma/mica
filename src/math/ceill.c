/* ceill: long double has double's format, so this is ceil. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double ceill(long double x)
{
    return ceil((double)x);
}
