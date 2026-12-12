/* nanl: long double has double's format, so this is nan. */
#include <math.h>

long double nanl(const char *tag)
{
    return nan(tag);
}
