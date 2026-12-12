/* truncl: long double has double's format, so this is trunc. */
#include <math.h>

long double truncl(long double x)
{
    return trunc((double)x);
}
