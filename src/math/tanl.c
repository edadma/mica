/* tanl: long double has double's format, so this is tan. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double tanl(long double x)
{
    return tan((double)x);
}
