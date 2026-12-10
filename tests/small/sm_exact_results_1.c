#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    int k, a = 0, b = 0, c = 0;
    for (k = -1074; k <= 1023; k += 7) {
        double p = ldexp(1.0, k);
        if (log2(p) != k) a++;
        errno = 0;
        if (exp2(k) != p || errno) b++;
        errno = 0;
        if (pow(2.0, k) != p || errno) c++;
    }
    printf("powers of two: %d failed, %d %d %d\n", a + b + c, a, b, c);
    return 0;
}
