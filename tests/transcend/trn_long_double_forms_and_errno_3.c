#include <stdio.h>
#include <math.h>
int main(void) {
    long double x = 0.375L, y = 2.5L;
    int bad = 0;
    if (asinhl(y) != asinh(y) || acoshl(y) != acosh(y) || atanhl(x) != atanh(x) || erfl(x) != erf(x)) bad++;
    if (erfcl(x) != erfc(x) || lgammal(y) != lgamma(y) || tgammal(y) != tgamma(y)) bad++;
    printf("long double hyperbolic, error, gamma: %d failed,\n", bad);
    return 0;
}
