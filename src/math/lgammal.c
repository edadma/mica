/* lgammal: long double has double's format, so this is lgamma. */
#include <math.h>

long double lgammal(long double x)
{
    return lgamma((double)x);
}
