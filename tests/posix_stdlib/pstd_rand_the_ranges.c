// drand48's values lie in [0.0, 1.0): the X nearest 2^48 gives a value below 1, and X of 0 gives 0;
// lrand48 is never negative and mrand48 takes either sign (POSIX.1-2024 drand48).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    unsigned short top[3] = { 0xFFFF, 0xFFFF, 0xFFFF }, p[7] = { 0, 0, 0, 0, 0, 0, 0 }, q[7] = { 0xFFFE, 0xFFFF, 0xFFFF, 1, 0, 0, 1 };
    int i, neg = 0, lneg = 0;
    double d;
    lcong48(q); d = drand48(); pd(d < 1.0); pd(d > 0.99);
    lcong48(p); pd(drand48() == 0.0); pd(erand48(top) == 0.0);
    srand48(5L);
    for (i = 0; i < 50; i++) { if (lrand48() < 0) lneg++; if (mrand48() < 0) neg++; }
    pd(lneg); pd(neg > 0 && neg < 50); nl();
    return 0;
}
