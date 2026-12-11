/* jrand48: the X at xsubi stepped once; answers its top 32 bits as a signed long, in [-2^31, 2^31)
   (POSIX.1-2024 jrand48). */
#include <stdlib.h>
#include "__rand48.h"

long jrand48(unsigned short xsubi[3])
{
    return (long)(unsigned long)(__yalibc_rand48(xsubi) >> 16);
}
