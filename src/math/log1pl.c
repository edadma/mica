/* log1pl: long double has double's format, so this is log1p. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double log1pl(long double x)
{
    return log1p((double)x);
}
