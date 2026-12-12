/* llroundl: long double has double's format, so this is llround. */
#include <math.h>

long long llroundl(long double x)
{
    return llround((double)x);
}
