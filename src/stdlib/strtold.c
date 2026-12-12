/* strtold: long double has double's format, so this is strtod. */
#include <stdlib.h>
#include "__ldbl_is_dbl.h"

long double strtold(const char *s, char **end)
{
    return strtod(s, end);
}
