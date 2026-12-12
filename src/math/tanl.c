/* tanl: long double has double's format, so this is tan. */
#include <math.h>

long double tanl(long double x)
{
    return tan((double)x);
}
