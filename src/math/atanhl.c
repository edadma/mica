/* atanhl: long double has double's format, so this is atanh. */
#include <math.h>

long double atanhl(long double x)
{
    return atanh((double)x);
}
