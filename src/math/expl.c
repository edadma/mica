/* expl: long double has double's format, so this is exp. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double expl(long double x)
{
    return exp((double)x);
}
