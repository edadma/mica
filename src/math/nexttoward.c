/* nexttoward: long double has double's format, so this is nextafter. */
#include <math.h>

double nexttoward(double x, long double y)
{
    return nextafter(x, (double)y);
}
