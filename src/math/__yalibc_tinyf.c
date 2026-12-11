/* __yalibc_tinyf: x as the result of a function that is x + O(x^2) near 0, with ERANGE when x is
   subnormal, the result then never exact (docs/libc.md § Range errors). */
#include <errno.h>
#include "__math.h"

float __yalibc_tinyf(float x)
{
    union __yalibc_fbits v;

    v.f = x;
    if (!__YALIBC_FFIELD(v) && (v.u << 1))
        errno = ERANGE;
    return x;
}
