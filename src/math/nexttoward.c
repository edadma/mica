/* nexttoward: long double has double's format, so this is nextafter. */
#include <math.h>
#include "__ldbl_is_dbl.h"

double nexttoward(double x, long double y)
{
    return nextafter(x, (double)y);
}
