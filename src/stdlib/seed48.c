/* seed48: the generator's X made the three shorts at seed16v, the least significant first, and its
   multiplier and addend the standard ones; answers a buffer of seed48's own holding the X before, so
   that a program may start the sequence again from there (POSIX.1-2024 seed48). */
#include <stdlib.h>
#include "__rand48.h"

unsigned short *seed48(unsigned short seed16v[3])
{
    static unsigned short last[3];
    int i;

    for (i = 0; i < 3; i++) {
        last[i] = __yalibc_rand48_x[i];
        __yalibc_rand48_x[i] = seed16v[i];
    }
    __yalibc_rand48_standard();
    return last;
}
