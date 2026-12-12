/* sqrtl: long double has double's format, so this is sqrt. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double sqrtl(long double x)
{
    return sqrt((double)x);
}
