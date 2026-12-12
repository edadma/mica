/* log2l: long double has double's format, so this is log2. */
#include <math.h>

long double log2l(long double x)
{
    return log2((double)x);
}
