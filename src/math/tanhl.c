/* tanhl: long double has double's format, so this is tanh. */
#include <math.h>

long double tanhl(long double x)
{
    return tanh((double)x);
}
