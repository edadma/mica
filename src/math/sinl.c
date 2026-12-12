/* sinl: long double has double's format, so this is sin. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double sinl(long double x)
{
    return sin((double)x);
}
