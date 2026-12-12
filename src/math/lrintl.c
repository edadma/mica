/* lrintl: long double has double's format, so this is lrint. */
#include <math.h>

long lrintl(long double x)
{
    return lrint((double)x);
}
