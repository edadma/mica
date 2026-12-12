/* asinl: long double has double's format, so this is asin. */
#include <math.h>

long double asinl(long double x)
{
    return asin((double)x);
}
