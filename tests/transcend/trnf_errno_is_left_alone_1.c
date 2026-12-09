#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    errno = 123;
    expf(1.0f); exp2f(-3.5f); expm1f(0.25f); logf(2.0f); log10f(7.0f); powf(2.0f, 0.5f); sinf(1e30f); cosf(2.0f);
    tanf(-1.0f); atan2f(1.0f, -2.0f); hypotf(3.0f, 4.0f); cbrtf(-9.0f); asinf(0.75f); acosf(-0.25f);
    printf("errno left alone: %d failed,\n", errno != 123);
    return 0;
}
