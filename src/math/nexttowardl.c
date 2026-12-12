/* nexttowardl: long double has double's format, so this is nextafter. */
#include <math.h>

long double nexttowardl(long double x, long double y)
{
    return nextafter((double)x, (double)y);
}
