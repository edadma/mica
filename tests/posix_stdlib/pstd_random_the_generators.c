// random, srandom, initstate and setstate (POSIX.1-2024 random): before any call the numbers are
// srandom(1)'s over the 128-byte generator; a seed gives its sequence again; initstate's size chooses
// the generator — 8 bytes the congruential one, 32, 64, 128 and 256 the additive ones — and sizes
// between round down; initstate and setstate answer the array used before; setstate resumes an array
// where it was left; fewer than 8 bytes, or an array holding no state, answers NULL and changes
// nothing; and every number is from 0 to 2^31 - 1. The numbers are tests/gen/rand.sysl's.
#include "test.h"
static void pL(unsigned long v) { if (v >= 10) pL(v / 10); putchar((int)('0' + v % 10)); }
static void draw(int n) { while (n--) { pL((unsigned long)random()); putchar(' '); } nl(); }
static uint32_t s8[2], s32[8], s64[16], s128[32], s256[64], t[8];
#define C(a) ((char *)(a))
int main(void) {
    char *first;
    long v;
    int i, bad = 0;

    draw(4);
    srandom(1); draw(4);
    srandom(0); draw(3);
    srandom(65535u); draw(3);
    first = initstate(42, C(s32), 32); pd(first != NULL); draw(4);
    pd(initstate(42, C(s64), 64) == C(s32)); draw(4);
    pd(initstate(42, C(s128), 128) == C(s64)); draw(4);
    pd(initstate(42, C(s256), 256) == C(s128)); draw(4);
    pd(initstate(1, C(s8), 8) == C(s256)); draw(5);
    pd(setstate(C(s32)) == C(s8)); draw(3);
    pd(setstate(first) == C(s32)); draw(2);
    pd(setstate(C(s8)) == first); draw(2);
    pd(initstate(1, C(t), 7) == NULL); pd(initstate(1, C(t), 0) == NULL); draw(1);
    t[0] = 5; pd(setstate(C(t)) == NULL); t[0] = 7 | 7 << 8; pd(setstate(C(t)) == NULL);
    t[0] = 0x100; pd(setstate(C(t)) == NULL); draw(1);
    setstate(C(s32)); srandom(9); draw(3);
    for (i = 0; i < 200; i++) { v = random(); if (v < 0 || v > 2147483647L) bad++; }
    pd(bad); draw(2);
    initstate(7, C(s64), 31); draw(1);
    initstate(42, C(s64), 63); draw(1);
    initstate(42, C(s128), 127); draw(1);
    initstate(42, C(s256), 255); draw(1);
    initstate(42, C(s256), 1000); draw(1);
    return 0;
}
