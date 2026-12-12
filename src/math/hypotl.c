/* hypotl: long double has double's format, so this is hypot. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double hypotl(long double x, long double y)
{
    return hypot((double)x, (double)y);
}
