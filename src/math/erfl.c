/* erfl: long double has double's format, so this is erf. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double erfl(long double x)
{
    return erf((double)x);
}
