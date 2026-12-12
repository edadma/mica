/* erfcl: long double has double's format, so this is erfc. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double erfcl(long double x)
{
    return erfc((double)x);
}
