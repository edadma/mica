/* strtold: long double has double's format, so this is strtod. */
#include <stdlib.h>
#include "__ldbl_is_dbl.h"

long double strtold(const char *restrict s, char **restrict end)
{
    return strtod(s, end);
}
