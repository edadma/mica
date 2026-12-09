// The drand48 family: drand48, lrand48 and mrand48 share one X, which starts at 0x1234ABCD330E;
// drand48 is 2^-48 X exactly (its product with 2^48 printed); srand48 puts its seed's 32 bits above
// 0x330E; `seed48` sets X and answers the X before; `lcong48` sets X, the multiplier and the addend,
// which erand48, nrand48 and jrand48 use too, over the caller's X stored back, until srand48 makes them
// the standard ones again (POSIX.1-2024 drand48). The expected output is `tests/gen/rand.sysl`'s.
#include "test.h"
#include "posix_prelude.h"
static unsigned long long d48(double d) { return (unsigned long long)(d * 281474976710656.0); }
int main(void) {
    unsigned short y[3] = { 1, 2, 3 }, s[3] = { 0x1111, 0x2222, 0x3333 }, p[7] = { 1, 0, 0, 3, 0, 0, 5 }, z[3] = { 1, 0, 0 };
    unsigned short *old;
    printf("%ld ", lrand48()); printf("%ld ", lrand48()); printf("%ld ", mrand48()); printf("%ld ", mrand48());
    printf("%llu ", d48(drand48())); printf("%llu \n", d48(drand48()));
    srand48(0x12345678L); printf("%ld ", lrand48()); printf("%ld ", lrand48());
    srand48(-1L); printf("%ld \n", mrand48());
    printf("%ld ", nrand48(y)); printf("%ld ", jrand48(y)); printf("%llu ", d48(erand48(y))); printf("%u %u %u \n", y[0], y[1], y[2]);
    old = seed48(s); printf("%u %u %u ", old[0], old[1], old[2]); printf("%ld \n", lrand48());
    lcong48(p); printf("%llu ", d48(drand48())); printf("%llu ", d48(drand48())); printf("%llu ", d48(drand48()));
    printf("%llu ", d48(erand48(z))); srand48(1L); printf("%ld \n", lrand48());
    return 0;
}
