/* acoshl: long double has double's format, so this is acosh. */
#include <math.h>

long double acoshl(long double x)
{
    return acosh((double)x);
}
