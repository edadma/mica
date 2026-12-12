/* llrintl: long double has double's format, so this is llrint. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long long llrintl(long double x)
{
    return llrint((double)x);
}
