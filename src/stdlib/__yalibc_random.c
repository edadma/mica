/* The additive feedback generator behind random, srandom, initstate and setstate (POSIX.1-2024
   random, docs/libc.md § Pseudo-random numbers). A table of d 32-bit words, d the degree, is stepped
   as x[n] = x[n - d] + x[n - s] modulo 2^32, s being 3 for the degrees 7 and 31 and 1 for 15 and 63
   — the recurrences of x^7 + x^3 + 1, x^15 + x + 1, x^31 + x^3 + 1 and x^63 + x + 1 read backwards,
   each a primitive trinomial — and each number is the new word without its lowest bit. The table is
   stepped in place, around and around: the word at the position is added to the word s places
   past it, which is the new word, and the position moves on by one. Degree 0 is the congruential generator
   x = x * 1103515245 + 12345 modulo 2^32, a number its low 31 bits.

   Seeding puts the seed in the table's first word and fills the rest with the minimal standard
   generator, x = 16807 x modulo 2^31 - 1, started from the seed reduced modulo 2^31 - 1 (1 for 0),
   then steps the table through ten times its degree so that the words have mixed. All of the state,
   the position in the table too, is in the array (__random.h), so setstate resumes an array where it
   was left. Before any call the state is the array here, of degree 31, seeded with 1. */
#include "__random.h"

static uint32_t first[32];

uint32_t *__yalibc_random_state;

uint32_t *__yalibc_random_get(void)
{
    if (!__yalibc_random_state) {
        __yalibc_random_state = first;
        first[0] = 31;
        __yalibc_random_seed(1);
    }
    return __yalibc_random_state;
}

void __yalibc_random_seed(unsigned seed)
{
    uint32_t *s = __yalibc_random_state;
    unsigned deg = (unsigned)(s[0] & 0xFF), k;
    uint32_t x = seed;

    s[0] = deg;
    s[1] = x;
    if (!deg)
        return;
    x %= 2147483647UL;
    if (!x)
        x = 1;
    for (k = 2; k <= deg; k++) {
        /* 16807 x modulo 2^31 - 1 within 32 bits: 2^31 - 1 is 16807 * 127773 + 2836. */
        int32_t t = 16807 * (int32_t)(x % 127773UL) - 2836 * (int32_t)(x / 127773UL);

        if (t < 0)
            t += 2147483647L;
        s[k] = x = (uint32_t)t;
    }
    for (k = 0; k < 10 * deg; k++)
        __yalibc_random();
}

long __yalibc_random(void)
{
    uint32_t *s = __yalibc_random_get();
    unsigned deg = (unsigned)(s[0] & 0xFF), i, j;
    uint32_t v;

    if (!deg) {
        v = s[1] = (uint32_t)(s[1] * 1103515245UL + 12345);
        return (long)(v & 0x7FFFFFFFUL);
    }
    i = (unsigned)(s[0] >> 8);
    j = i + (deg == 7 || deg == 31 ? 3 : 1);
    if (j >= deg)
        j -= deg;
    v = s[1 + j] += s[1 + i];
    if (++i == deg)
        i = 0;
    s[0] = ((uint32_t)i << 8) | deg;
    return (long)(v >> 1);
}
