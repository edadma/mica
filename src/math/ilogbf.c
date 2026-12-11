/* ilogbf: the unbiased exponent of the float x as an int, subnormals by their own, on its own bits
   (C99 §7.12.6.5); a zero gives FP_ILOGB0, an infinity INT_MAX and a NaN FP_ILOGBNAN, each with EDOM
   (F.9.3.5's invalid). */
#include <math.h>
#include <limits.h>
#include <errno.h>
#include "__math.h"

int ilogbf(float x)
{
    union __yalibc_fbits v;
    int e;

    v.f = x;
    if (!(v.u << 1) || __YALIBC_FFIELD(v) == 255) {
        errno = EDOM;
        return !(v.u << 1) ? FP_ILOGB0 : x != x ? FP_ILOGBNAN : INT_MAX;
    }
    __yalibc_unpackf(x, &e);
    return e + 23;
}
