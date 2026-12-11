/* __yalibc_unpackf: the magnitude of a finite nonzero float as m · 2^e, m with bit 23 set: subnormals are
   normalized. The float twin of __yalibc_unpack. */
#include "__math.h"

__yalibc_u32 __yalibc_unpackf(float x, int *e)
{
    union __yalibc_fbits v;
    __yalibc_u32 m;
    int field;

    v.f = x;
    m = v.u & 0x7FFFFF;
    field = __YALIBC_FFIELD(v);
    if (field) {
        *e = field - 150;
        return m | 0x800000;
    }
    *e = -149;
    while (!(m & 0x800000)) {
        m <<= 1;
        --*e;
    }
    return m;
}
