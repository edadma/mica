/* copysignl: long double has double's format, so this is copysign. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double copysignl(long double x, long double y)
{
    return copysign((double)x, (double)y);
}
