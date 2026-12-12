/* copysignl: long double has double's format, so this is copysign. */
#include <math.h>

long double copysignl(long double x, long double y)
{
    return copysign((double)x, (double)y);
}
