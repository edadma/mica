#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    int k, a = 0, b = 0, c = 0;
    for (k = -149; k <= 127; k += 3) {
        float p = ldexpf(1.0f, k);
        if (log2f(p) != (float)k) a++;
        errno = 0;
        if (exp2f((float)k) != p || errno) b++;
        if (powf(2.0f, (float)k) != p || errno) c++;
    }
    printf("float powers of two: %d failed, %d %d %d\n", a + b + c, a, b, c);
    return 0;
}
