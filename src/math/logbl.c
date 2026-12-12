/* logbl: long double has double's format, so this is logb. */
#include <math.h>

long double logbl(long double x)
{
    return logb((double)x);
}
