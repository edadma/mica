/* modfl: long double has double's format, so this is modf, the integral part stored through a
   double of its own. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double modfl(long double x, long double *ip)
{
    double i, f = modf((double)x, &i);

    *ip = i;
    return f;
}
