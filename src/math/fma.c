/* fma: x·y + z rounded once (C99 §7.12.13.1), by __yalibc_fma. */
#include <math.h>
#include "__fp.h"

unsigned long long __yalibc_fma(double x, double y, double z, int single);

double fma(double x, double y, double z)
{
    union __yalibc_dbits v;

    v.u = __yalibc_fma(x, y, z, 0);
    return v.d;
}
