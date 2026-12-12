/* fmal: long double has double's format, so this is fma. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double fmal(long double x, long double y, long double z)
{
    return fma((double)x, (double)y, (double)z);
}
