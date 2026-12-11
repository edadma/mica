/* scalblnf: x · 2^n rounded once into binary32 by __yalibc_packf, with scalbln's range errors (C99
   §7.12.6.13). */
#include <math.h>
#include "__math.h"

float scalblnf(float x, long n)
{
    union __yalibc_fbits v;
    __yalibc_u32 m;
    int e;

    v.f = x;
    if (!(v.u << 1) || __YALIBC_FFIELD(v) == 255)
        return x;
    m = __yalibc_unpackf(x, &e);
    if (n > 1000)
        n = 1000;
    if (n < -1000)
        n = -1000;
    return __yalibc_packf(m, e + (int)n, v.b[3] >> 7);
}
