/* __yalibc_sqrt_dd: sqrt(v) as a pair for v >= 0: the correctly rounded root s and the remainder's
   correction (v - s^2)/(2s), s^2 exact by __yalibc_mul_dd; 0 for 0 (docs/libc.md § Transcendental
   functions). */
#include <math.h>
#include "__math.h"

struct __yalibc_dd __yalibc_sqrt_dd(double v)
{
    struct __yalibc_dd r, p;

    r.hi = sqrt(v);
    r.lo = 0;
    if (v == 0)
        return r;
    p = __yalibc_mul_dd(r.hi, r.hi);
    r.lo = ((v - p.hi) - p.lo) * 0.5 / r.hi;
    return r;
}
