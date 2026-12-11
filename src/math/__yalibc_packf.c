/* __yalibc_packf: the value q · 2^e rounded once into binary32, the float twin of __yalibc_pack in 32-bit
   integers: q is normalized to bit 31, shifted into the subnormals with its lost bits jammed when
   the exponent is below the format's, and its top 24 bits kept, rounded to nearest with ties to
   even; the field is added in at the exponent's place, so a carry out of the significand steps the
   exponent and one out of the largest finite value makes the infinity. ERANGE when the result
   overflows, or is subnormal or zero and not exact (docs/libc.md § Range errors). */
#include <errno.h>
#include "__math.h"

float __yalibc_packf(__yalibc_u32 q, int e, int neg)
{
    union __yalibc_fbits v;
    __yalibc_u32 rest;
    int field, s;

    v.u = 0;
    if (q) {
        while (!(q & 0x80000000))
            q <<= 1, e--;
        if (e > 96) {
            v.u = __YALIBC_FEXP;
            errno = ERANGE;
        } else {
            field = e < -400 ? -400 : e + 158;
            if (field <= 0) {
                s = 1 - field;
                rest = s > 31 ? q : q & (((__yalibc_u32)1 << s) - 1);
                q = s > 31 ? 0 : q >> s;
                if (rest)
                    q |= 1;
                field = 1;
            }
            rest = q & 0xFF;
            q >>= 8;
            if (rest > 0x80 || (rest == 0x80 && (q & 1)))
                q++;
            v.u = ((__yalibc_u32)(field - 1) << 23) + q;
            if ((v.u & __YALIBC_FEXP) == __YALIBC_FEXP || (!(v.u & __YALIBC_FEXP) && rest))
                errno = ERANGE;
        }
    }
    if (neg)
        v.b[3] |= 0x80;
    return v.f;
}
