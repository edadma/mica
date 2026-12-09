#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    errno = 123;
    exp(1); log(2); pow(2, 0.5); sin(1e300); atan2(1, 2); expf(1); hypot(3, 4);
    printf("errno left alone: %d failed,\n", errno != 123);
    return 0;
}
