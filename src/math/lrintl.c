/* lrintl: long double has double's format, so this is lrint. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long lrintl(long double x)
{
    return lrint((double)x);
}
