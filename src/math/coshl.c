/* coshl: long double has double's format, so this is cosh. */
#include <math.h>

long double coshl(long double x)
{
    return cosh((double)x);
}
