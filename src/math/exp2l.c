/* exp2l: long double has double's format, so this is exp2. */
#include <math.h>

long double exp2l(long double x)
{
    return exp2((double)x);
}
