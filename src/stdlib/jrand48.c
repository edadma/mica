/* jrand48: the X at xsubi stepped once; answers its top 32 bits as a signed long, in [-2^31, 2^31)
   (POSIX.1-2024 jrand48). The 32 bits are read as two's complement whatever long's width: a value
   with bit 31 set is the negative one, also where long holds it as it is. */
#include <stdlib.h>
#include "__rand48.h"

long jrand48(unsigned short xsubi[3])
{
    unsigned long v = (unsigned long)(__yalibc_rand48(xsubi) >> 16) & 0xFFFFFFFFUL;

    if (v & 0x80000000UL)
        return -(long)(0xFFFFFFFFUL - v) - 1;
    return (long)v;
}
