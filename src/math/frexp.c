/* frexp: x as a fraction in [0.5, 1) times 2^*e, subnormals included; a zero, an infinity or a NaN
   is x itself with *e 0 (C99 §7.12.6.4, F.9.3.4). */
#include <math.h>
#include "__fp.h"

double frexp(double x, int *e)
{
    union __yalibc_dbits v;
    unsigned long long m;
    int k;

    v.d = x;
    *e = 0;
    if (!(v.u << 1) || __YALIBC_DFIELD(v.u) == 0x7FF)
        return x;
    m = __yalibc_unpack(v.u, &k);
    *e = k + 53;
    v.u = (v.u & __YALIBC_DSIGN) | 0x3FE0000000000000ull | (m & __YALIBC_DFRAC);
    return v.d;
}
