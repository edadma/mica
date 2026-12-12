/* initstate: makes the size bytes at state the state array random uses, seeded with seed, and answers
   the array used until now (POSIX.1-2024 initstate, __yalibc_random.c). The size chooses the
   generator: 8 to 31 bytes the congruential one, 32 to 63 the additive one of degree 7, 64 to 127
   of degree 15, 128 to 255 of degree 31 and 256 or more of degree 63; they use the first 8, 32, 64, 128 and 256
   bytes. Fewer than 8 bytes answers NULL and changes nothing. The array is read
   as 32-bit words, so state is aligned for one. */
#include <stdlib.h>
#include "__random.h"

char *initstate(unsigned seed, char *state, size_t size)
{
    uint32_t *old = __yalibc_random_get(), *s = (uint32_t *)(void *)state;

    if (size < 8)
        return NULL;
    s[0] = size < 32 ? 0 : size < 64 ? 7 : size < 128 ? 15 : size < 256 ? 31 : 63;
    __yalibc_random_state = s;
    __yalibc_random_seed(seed);
    return (char *)old;
}
