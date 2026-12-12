/* acosl: long double has double's format, so this is acos. */
#include <math.h>

long double acosl(long double x)
{
    return acos((double)x);
}
