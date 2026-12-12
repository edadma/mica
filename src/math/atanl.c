/* atanl: long double has double's format, so this is atan. */
#include <math.h>

long double atanl(long double x)
{
    return atan((double)x);
}
