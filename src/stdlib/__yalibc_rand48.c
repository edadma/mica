/* __yalibc_rand48: the 48-bit generator (POSIX.1-2024 drand48): X(n+1) = (a X(n) + c) mod 2^48 over the
   caller's X, with the multiplier and addend lcong48 set or the standard ones, 0x5DEECE66D and 0xB.
   Before any srand48, seed48 or lcong48, drand48's X is 0x1234ABCD330E, the value the generator has
   traditionally started from. */
#include "__rand48.h"

unsigned short __yalibc_rand48_x[3] = { 0x330E, 0xABCD, 0x1234 };
unsigned short __yalibc_rand48_a[3] = { 0xE66D, 0xDEEC, 0x0005 };
unsigned short __yalibc_rand48_c = 0xB;

/* The 48-bit value of the three shorts at v. */
static unsigned long long value(const unsigned short v[3])
{
    return v[0] | (unsigned long long)v[1] << 16 | (unsigned long long)v[2] << 32;
}

unsigned long long __yalibc_rand48(unsigned short x[3])
{
    unsigned long long n = (value(__yalibc_rand48_a) * value(x) + __yalibc_rand48_c) & 0xFFFFFFFFFFFFull;

    x[0] = (unsigned short)n;
    x[1] = (unsigned short)(n >> 16);
    x[2] = (unsigned short)(n >> 32);
    return n;
}

void __yalibc_rand48_standard(void)
{
    __yalibc_rand48_a[0] = 0xE66D;
    __yalibc_rand48_a[1] = 0xDEEC;
    __yalibc_rand48_a[2] = 0x0005;
    __yalibc_rand48_c = 0xB;
}
