/* cbrtl: long double has double's format, so this is cbrt. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double cbrtl(long double x)
{
    return cbrt((double)x);
}
