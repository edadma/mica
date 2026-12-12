/* llrintl: long double has double's format, so this is llrint. */
#include <math.h>

long long llrintl(long double x)
{
    return llrint((double)x);
}
