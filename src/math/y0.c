/* y0: the Bessel function of the second kind of order 0 (POSIX.1-2024, XSI). A negative x is a
   domain error (a NaN, EDOM), 0 a pole (-HUGE_VAL, ERANGE), and +∞ gives 0. __yalibc_bessel's Y0
   (README.md § Bessel functions). */
#include <math.h>
#include <errno.h>
#include "__math.h"

double y0(double x)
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
    return r[0].hi + r[0].lo;
}
