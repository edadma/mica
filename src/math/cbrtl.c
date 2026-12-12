/* cbrtl: long double has double's format, so this is cbrt. */
#include <math.h>

long double cbrtl(long double x)
{
    return cbrt((double)x);
}
