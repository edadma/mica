/* log10l: long double has double's format, so this is log10. */
#include <math.h>

long double log10l(long double x)
{
    return log10((double)x);
}
