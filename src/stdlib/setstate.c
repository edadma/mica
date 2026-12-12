/* setstate: makes state, an array initstate set up, the one random uses, resuming it where it was
   left, and answers the array used until now (POSIX.1-2024 setstate, __yalibc_random.c). An array
   whose header is none initstate or random could have written — a degree that is no generator's, or
   a position past its table — answers NULL and changes nothing. */
#include <stdlib.h>
#include "__random.h"

char *setstate(char *state)
{
    uint32_t *old = __yalibc_random_get(), *s = (uint32_t *)(void *)state;
    unsigned deg = (unsigned)(s[0] & 0xFF);

    if ((deg != 0 && deg != 7 && deg != 15 && deg != 31 && deg != 63) || (s[0] >> 8) >= (deg ? deg : 1))
        return NULL;
    __yalibc_random_state = s;
    return (char *)old;
}
