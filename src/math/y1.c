/* y1: the Bessel function of the second kind of order 1 (POSIX.1-2024, XSI). A negative x is a
   domain error (a NaN, EDOM), 0 a pole (-HUGE_VAL, ERANGE), +∞ gives 0, and an x so small that
   -2/(π x) overflows gives -HUGE_VAL with ERANGE. __yalibc_bessel's Y1 (README.md § Bessel
   functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

double y1(double x)
{
    struct __yalibc_dd r[2];

    if (x != x)
        return x;
    if (x < 0) {
        errno = EDOM;
        return NAN;
    }
    if (x == 0) {
        errno = ERANGE;
        return -HUGE_VAL;
    }
    if (x == HUGE_VAL)
        return 0;
    __yalibc_bessel(x, 1, r);
    if (r[1].hi == -HUGE_VAL) {
        errno = ERANGE;
        return -HUGE_VAL;
    }
    return r[1].hi + r[1].lo;
}
