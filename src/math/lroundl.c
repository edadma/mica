/* lroundl: long double has double's format, so this is lround. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long lroundl(long double x)
{
    return lround((double)x);
}
