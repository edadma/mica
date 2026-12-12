/* random: the next pseudo-random number, from 0 to 2^31 - 1, of the state array in use (POSIX.1-2024
   random, __yalibc_random.c): before any initstate or setstate the library's own, of 31 words, and
   before any srandom as if srandom(1) had been called. */
#include <stdlib.h>
#include "__random.h"

long random(void)
{
    return __yalibc_random();
}
