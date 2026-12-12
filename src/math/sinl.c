/* sinl: long double has double's format, so this is sin. */
#include <math.h>

long double sinl(long double x)
{
    return sin((double)x);
}
