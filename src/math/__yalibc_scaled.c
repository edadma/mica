/* __yalibc_scaled: y · 2^n, the last step of a function whose result is y scaled — rounded once into
   binary64 and the subnormals by __yalibc_pack, with y's bits below a final sticky bit when the value is
   `inexact`, so a tiny result is then always ERANGE and a halfway one rounds away from the scaling's
   tie; when not, ERANGE only if the scaling loses bits. Overflow gives an infinity and ERANGE
   (docs/libc.md § Range errors). */
#include "__math.h"

double __yalibc_scaled(double y, int n, int inexact)
{
    union __yalibc_dbits v;
    unsigned long long m;
    int field, e;

    v.d = y;
    field = ((v.b[7] & 0x7F) << 4) | (v.b[6] >> 4);
    if (y == 0 || (field > 0 && field + n > 0 && field + n < 2047))
        return __yalibc_scale2(y, n);
    m = __yalibc_unpack(v.u, &e);
    v.u = __yalibc_pack(m << 11 | (inexact != 0), e - 11 + n, v.b[7] >> 7, 0);
    return v.d;
}
