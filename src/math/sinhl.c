/* sinhl: long double has double's format, so this is sinh. */
#include <math.h>

long double sinhl(long double x)
{
    return sinh((double)x);
}
