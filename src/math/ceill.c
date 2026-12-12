/* ceill: long double has double's format, so this is ceil. */
#include <math.h>

long double ceill(long double x)
{
    return ceil((double)x);
}
