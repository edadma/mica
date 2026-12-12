/* tgammal: long double has double's format, so this is tgamma. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double tgammal(long double x)
{
    return tgamma((double)x);
}
