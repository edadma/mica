/* fdimf: x - y in float when x > y, else +0; a NaN when either is one (C99 §7.12.12.1). The float
   subtraction rounds once. ERANGE when finite values overflow. */
#include <math.h>
#include <errno.h>
#include "__fp.h"

float fdimf(float x, float y)
{
    union __yalibc_fbits v;

    if (x != x || y != y)
        return x + y;
    if (!(x > y))
        return 0.0f;
    v.f = x - y;
    if ((v.u & __YALIBC_FEXP) == __YALIBC_FEXP && x - x == 0 && y - y == 0)
        errno = ERANGE;
    return v.f;
}
