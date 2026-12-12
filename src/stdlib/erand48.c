/* erand48: the X at xsubi stepped once; answers 2^-48 X, a double in [0.0, 1.0) (POSIX.1-2024
   erand48). Where double has fewer than 48 bits of mantissa (a binary32 `double`) the value is X's top
   DBL_MANT_DIG bits over 2^DBL_MANT_DIG, so that it never rounds up to 1.0. */
#include <float.h>
#include <stdlib.h>
#include "__rand48.h"

double erand48(unsigned short xsubi[3])
{
    unsigned long long x = __yalibc_rand48(xsubi);

#if DBL_MANT_DIG < 48
    return (double)(x >> (48 - DBL_MANT_DIG)) / (double)(1ull << DBL_MANT_DIG);
#else
    return (double)x / 281474976710656.0;
#endif
}
