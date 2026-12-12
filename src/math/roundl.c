/* roundl: long double has double's format, so this is round. */
#include <math.h>

long double roundl(long double x)
{
    return round((double)x);
}
