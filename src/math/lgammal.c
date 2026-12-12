/* lgammal: long double has double's format, so this is lgamma. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double lgammal(long double x)
{
    return lgamma((double)x);
}
