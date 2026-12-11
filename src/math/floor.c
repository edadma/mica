/* floor: the greatest integral value not above x (C99 §7.12.9.2), by __yalibc_integral. */
#include <math.h>

double __yalibc_integral(double x, int mode);

double floor(double x)
{
    return __yalibc_integral(x, 1);
}
