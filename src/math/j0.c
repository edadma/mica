/* j0: the Bessel function of the first kind of order 0 (POSIX.1-2024, XSI), even; 1 at 0 and 0 at
   an infinity. __yalibc_bessel's J0 (README.md § Bessel functions). */
#include <math.h>
#include "__math.h"

double j0(double x)
{
    struct __yalibc_dd r[2];

    if (x != x)
        return x;
    if (x < 0)
        x = -x;
    if (x == HUGE_VAL)
        return 0;
    if (x == 0)
        return 1;
    __yalibc_bessel(x, 0, r);
    return r[0].hi + r[0].lo;
}
