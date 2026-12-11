/* ceil: the least integral value not below x (C99 §7.12.9.1), by __yalibc_integral. */
#include <math.h>

double __yalibc_integral(double x, int mode);

double ceil(double x)
{
    return __yalibc_integral(x, 2);
}
