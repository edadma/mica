/* What random, srandom, initstate and setstate share (docs/libc.md § Pseudo-random numbers,
   __yalibc_random.c). A state array is read as 32-bit words: word 0 is the header, the generator's
   degree in its low byte — 0, 7, 15, 31 or 63 — and above it the index of the table's next word;
   words 1 to the degree are the table, or word 1 alone the value of the congruential generator of
   degree 0. */
#ifndef __YALIBC_RANDOM_H
#define __YALIBC_RANDOM_H

#include <stdint.h>

/* The state array in use, null until the first call of the family. */
extern uint32_t *__yalibc_random_state;

/* The state array in use: the first call makes it the library's own, of degree 31, seeded with 1. */
uint32_t *__yalibc_random_get(void);

/* Seeds the array in use, whose header holds its degree. */
void __yalibc_random_seed(unsigned seed);

/* The next number of the array in use, from 0 to 2^31 - 1. */
long __yalibc_random(void);

#endif
