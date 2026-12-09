/* rand_r: rand's generator over the caller's state *seed (POSIX.1-2024 rand_r, docs/libc.md
   § Pseudo-random numbers): next = next * 25173 + 13849 (mod 65536), the state the low 16 bits of
   *seed, stored back; answers the top 15 bits, 0 to RAND_MAX. So rand_r from a seed s gives the
   sequence rand gives after srand(s), whatever the width of int. */
#include <stdlib.h>

int rand_r(unsigned *seed)
{
    unsigned short next = (unsigned short)(*seed * 25173u + 13849u);

    *seed = next;
    return (int)(next >> 1);
}
