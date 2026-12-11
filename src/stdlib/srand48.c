/* srand48: the generator's X made seedval's low 32 bits above 0x330E, and its multiplier and addend
   the standard ones (POSIX.1-2024 srand48). */
#include <stdlib.h>
#include "__rand48.h"

void srand48(long seedval)
{
    __yalibc_rand48_x[0] = 0x330E;
    __yalibc_rand48_x[1] = (unsigned short)seedval;
    __yalibc_rand48_x[2] = (unsigned short)((unsigned long)seedval >> 16);
    __yalibc_rand48_standard();
}
