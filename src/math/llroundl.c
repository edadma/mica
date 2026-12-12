/* llroundl: long double has double's format, so this is llround. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long long llroundl(long double x)
{
    return llround((double)x);
}
