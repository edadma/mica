/* j1: the Bessel function of the first kind of order 1 (POSIX.1-2024, XSI), odd; ±0 at ±0 and at an
   infinity. __yalibc_bessel's J1, which below 2^-100 is x/2 (README.md § Bessel functions). */
#include <math.h>
#include "__math.h"

double j1(double x)
{
    struct __yalibc_dd r[2];
    double a = x < 0 ? -x : x;

    if (x != x || x == 0)
        return x;
    if (a == HUGE_VAL)
        return x < 0 ? -0.0 : 0.0;
    __yalibc_bessel(a, 0, r);
    a = r[1].hi + r[1].lo;
    return x < 0 ? -a : a;
}
