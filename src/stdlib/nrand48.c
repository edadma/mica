/* nrand48: the X at xsubi stepped once; answers its top 31 bits, a long in [0, 2^31) (POSIX.1-2024
   nrand48). */
#include <stdlib.h>
#include "__rand48.h"

long nrand48(unsigned short xsubi[3])
{
    return (long)(__yalibc_rand48(xsubi) >> 17);
}
