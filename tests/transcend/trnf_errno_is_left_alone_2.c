#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    errno = 123;
    sinhf(3.0f); coshf(-12.0f); tanhf(0.5f); asinhf(-2.0f); acoshf(3.0f); atanhf(0.5f); erff(0.75f); erfcf(3.0f);
    tgammaf(4.5f); tgammaf(-9.5f); lgammaf(-3.5f); lgammaf(30.0f); log1pf(-0.5f); log2f(0.1f);
    printf("errno left alone: %d failed,\n", errno != 123);
    return 0;
}
