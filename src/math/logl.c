/* logl: long double has double's format, so this is log. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double logl(long double x)
{
    return log((double)x);
}
