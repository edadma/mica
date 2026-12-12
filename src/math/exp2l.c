/* exp2l: long double has double's format, so this is exp2. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double exp2l(long double x)
{
    return exp2((double)x);
}
