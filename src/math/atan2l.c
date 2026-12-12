/* atan2l: long double has double's format, so this is atan2. */
#include <math.h>

long double atan2l(long double y, long double x)
{
    return atan2((double)y, (double)x);
}
