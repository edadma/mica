/* remainderl: long double has double's format, so this is remainder. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double remainderl(long double x, long double y)
{
    return remainder((double)x, (double)y);
}
