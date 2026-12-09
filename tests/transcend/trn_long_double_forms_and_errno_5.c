#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    errno = 123;
    erfc(3); tgamma(4.5); lgamma(-3.5); acosh(2); atanh(0.5);
    printf("errno left alone: %d failed,\n", errno != 123);
    return 0;
}
