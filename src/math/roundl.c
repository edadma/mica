/* roundl: long double has double's format, so this is round. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double roundl(long double x)
{
    return round((double)x);
}
