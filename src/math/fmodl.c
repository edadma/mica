/* fmodl: long double has double's format, so this is fmod. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double fmodl(long double x, long double y)
{
    return fmod((double)x, (double)y);
}
