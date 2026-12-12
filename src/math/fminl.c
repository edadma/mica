/* fminl: long double has double's format, so this is fmin. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double fminl(long double x, long double y)
{
    return fmin((double)x, (double)y);
}
