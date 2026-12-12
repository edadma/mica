// mrand48 and jrand48 answer the 32 bits above X's low 16 as a signed value, in [-2^31, 2^31),
// whatever long's width (POSIX.1-2024 drand48): with a multiplier of 1 and an addend of 0 X stays as
// lcong48 set it, so each X's answer is known — all ones is -1, bit 31 alone the least value, the
// bits below it the greatest — and lrand48 answers the top 31 bits, never negative. Each pair:
// mrand48 and jrand48 over the same X.
#include "test.h"
#include "posix_prelude.h"
static void eol(void) { putchar('.'); nl(); }
static void set(unsigned short mid, unsigned short hi) {
    unsigned short p[7] = { 0x1234, 0, 0, 1, 0, 0, 0 };
    p[1] = mid; p[2] = hi;
    lcong48(p);
}
static void both(unsigned short mid, unsigned short hi, long want) {
    unsigned short x[3] = { 0x1234, 0, 0 };
    x[1] = mid; x[2] = hi;
    set(mid, hi);
    pd(mrand48() == want); pd(jrand48(x) == want);
}
int main(void) {
    both(0xFFFF, 0xFFFF, -1L); both(0xFFFE, 0xFFFF, -2L); both(0, 0x8000, -2147483647L - 1);
    both(0xFFFF, 0x7FFF, 2147483647L); both(1, 0, 1L); both(0, 0, 0L); eol();
    set(0xFFFF, 0xFFFF); pd(lrand48() == 2147483647L); pd(mrand48() < 0); eol();
    return 0;
}
