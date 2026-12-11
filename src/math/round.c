/* round: x rounded to the nearest integral value, halfway cases away from zero (C99 §7.12.9.6), by
   __yalibc_integral. */
#include <math.h>

double __yalibc_integral(double x, int mode);

double round(double x)
{
    return __yalibc_integral(x, 3);
}
