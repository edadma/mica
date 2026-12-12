/* logbl: long double has double's format, so this is logb. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double logbl(long double x)
{
    return logb((double)x);
}
