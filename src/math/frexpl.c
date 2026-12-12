/* frexpl: long double has double's format, so this is frexp. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double frexpl(long double x, int *e)
{
    return frexp((double)x, e);
}
