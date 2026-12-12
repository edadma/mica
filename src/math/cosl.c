/* cosl: long double has double's format, so this is cos. */
#include <math.h>
#include "__ldbl_is_dbl.h"

long double cosl(long double x)
{
    return cos((double)x);
}
