/* lroundl: long double has double's format, so this is lround. */
#include <math.h>

long lroundl(long double x)
{
    return lround((double)x);
}
