/* srandom: seeds the state array in use, so that random's numbers after it are the same for the same
   seed and array size (POSIX.1-2024 srandom, __yalibc_random.c). */
#include <stdlib.h>
#include "__random.h"

void srandom(unsigned seed)
{
    __yalibc_random_get();
    __yalibc_random_seed(seed);
}
