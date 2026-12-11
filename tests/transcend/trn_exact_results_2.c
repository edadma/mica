#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    int k, d = 0, e = 0, f = 0, g = 0;
    long n;
    double fact = 1;
    for (n = 1; n <= 200000; n += 4999) {
        double m = (double)n * n * n;
        if (cbrt(m) != n || cbrt(-m) != -n) d++;
    }
    for (k = -1074; k <= 1000; k += 37) {
        errno = 0;
        if (hypot(3 * ldexp(1.0, k), 4 * ldexp(1.0, k)) != 5 * ldexp(1.0, k) || errno) e++;
    }
    for (k = 1; k <= 23; k++) {
        if (tgamma(k) != fact) f++;
        fact *= k;
    }
    if (log(1.0) != 0 || signbit(log(1.0)) || exp(0.0) != 1 || exp(-0.0) != 1 || acosh(1.0) != 0 || signbit(acosh(1.0))) g++;
    if (lgamma(1.0) != 0 || signbit(lgamma(1.0)) || lgamma(2.0) != 0 || signbit(lgamma(2.0))) g++;
    if (signbit(hypot(-0.0, 0.0)) || signbit(hypot(0.0, -0.0)) || signbit(hypot(-0.0, -0.0))) g++;
    if (hypot(-2.0, -0.0) != 2 || hypot(-0.0, -3.0) != 3 || signbit(hypot(-0.0, -3.0))) g++;
    printf("cubes, triples, factorials, zeros: %d failed, %d %d %d %d\n", d + e + f + g, d, e, f, g);
    return 0;
}
