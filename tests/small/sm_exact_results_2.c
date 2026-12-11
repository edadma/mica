#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    int k, n, d = 0, e = 0, f = 0, g = 0, h = 0;
    long m;
    double fact = 1;
    for (m = 1; m <= 200000; m += 4999) {
        double c = (double)m * m * m;
        if (cbrt(c) != m || cbrt(-c) != -m) d++;
    }
    for (k = -1074; k <= 1000; k += 37) {
        errno = 0;
        if (hypot(3 * ldexp(1.0, k), 4 * ldexp(1.0, k)) != 5 * ldexp(1.0, k) || errno) e++;
    }
    for (k = 1; k <= 23; k++) {
        if (tgamma(k) != fact) f++;
        fact *= k;
    }
    for (k = 2; k <= 9; k++) {
        double v = k;
        for (n = 2; n <= 12; n++) {
            v *= k;
            if (pow(k, n) != v) h++;
        }
    }
    if (log(1.0) != 0 || signbit(log(1.0)) || exp(0.0) != 1 || exp(-0.0) != 1 || acosh(1.0) != 0 || signbit(acosh(1.0))) g++;
    if (lgamma(1.0) != 0 || signbit(lgamma(1.0)) || lgamma(2.0) != 0 || signbit(lgamma(2.0))) g++;
    if (signbit(hypot(-0.0, 0.0)) || signbit(hypot(0.0, -0.0)) || signbit(hypot(-0.0, -0.0))) g++;
    if (hypot(-2.0, -0.0) != 2 || hypot(-0.0, -3.0) != 3 || signbit(hypot(-0.0, -3.0))) g++;
    printf("cubes, triples, factorials, powers, zeros: %d failed, %d %d %d %d %d\n", d + e + f + g + h, d, e, f, h, g);
    return 0;
}
