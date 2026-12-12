/* asinhl: long double has double's format, so this is asinh. */
#include <math.h>

long double asinhl(long double x)
{
    return asinh((double)x);
}
