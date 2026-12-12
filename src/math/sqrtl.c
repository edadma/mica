/* sqrtl: long double has double's format, so this is sqrt. */
#include <math.h>

long double sqrtl(long double x)
{
    return sqrt((double)x);
}
