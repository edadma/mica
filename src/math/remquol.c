/* remquol: long double has double's format, so this is remquo. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double remquol(long double x, long double y, int *quo)
{
    return remquo((double)x, (double)y, quo);
}
