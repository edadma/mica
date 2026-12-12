/* fdiml: long double has double's format, so this is fdim. */
#include <math.h>

long double fdiml(long double x, long double y)
{
    return fdim((double)x, (double)y);
}
