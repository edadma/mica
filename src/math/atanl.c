/* atanl: long double has double's format, so this is atan. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double atanl(long double x)
{
    return atan((double)x);
}
