/* The 48-bit generator the drand48 family shares (POSIX.1-2024 drand48, docs/libc.md § Pseudo-random
   numbers): X(n+1) = (a X(n) + c) mod 2^48, each 48-bit value three unsigned shorts, the least
   significant first. */
#ifndef __YALIBC_RAND48_INTERNAL_H
#define __YALIBC_RAND48_INTERNAL_H

/* drand48's, lrand48's and mrand48's X, the multiplier a and the addend c: lcong48 sets all three,
   srand48 and seed48 set X and make a and c the standard 0x5DEECE66D and 0xB again. */
extern unsigned short __yalibc_rand48_x[3];
extern unsigned short __yalibc_rand48_a[3];
extern unsigned short __yalibc_rand48_c;

/* Steps the X at x once with the a and c above; answers the new X. */
unsigned long long __yalibc_rand48(unsigned short x[3]);

/* Makes a and c the standard ones again. */
void __yalibc_rand48_standard(void);

#endif
