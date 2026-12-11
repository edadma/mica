/* __yalibc_fpclassifyf: fpclassify of a float (C99 §7.12.3.1), read from its own bits — converted to a
   double, a subnormal float would be normal. */
#include <math.h>
#include "__fp.h"

int __yalibc_fpclassifyf(float x)
{
    union __yalibc_fbits v;
    __yalibc_u32 field;

    v.f = x;
    field = v.u & __YALIBC_FEXP;
    if (field == __YALIBC_FEXP)
        return v.u & 0x007FFFFFul ? FP_NAN : FP_INFINITE;
    if (!field)
        return v.u << 1 ? FP_SUBNORMAL : FP_ZERO;
    return FP_NORMAL;
}
