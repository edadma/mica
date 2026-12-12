/* floorl: long double has double's format, so this is floor. */
#include <math.h>

long double floorl(long double x)
{
    return floor((double)x);
}
