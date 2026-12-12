/* powl: long double has double's format, so this is pow. */
#include <math.h>

long double powl(long double x, long double y)
{
    return pow((double)x, (double)y);
}
