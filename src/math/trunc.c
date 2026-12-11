/* trunc: x rounded toward zero to an integral value (C99 §7.12.9.8), by __yalibc_integral. */
#include <math.h>

double __yalibc_integral(double x, int mode);

double trunc(double x)
{
    return __yalibc_integral(x, 0);
}
