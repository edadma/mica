/* erfcl: long double has double's format, so this is erfc. */
#include <math.h>

long double erfcl(long double x)
{
    return erfc((double)x);
}
