/* ilogbl: long double has double's format, so this is ilogb. */
#include <math.h>
#include "__ldbl_is_dbl.h"

int ilogbl(long double x)
{
    return ilogb((double)x);
}
