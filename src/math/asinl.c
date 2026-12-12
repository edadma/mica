/* asinl: long double has double's format, so this is asin. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double asinl(long double x)
{
    return asin((double)x);
}
