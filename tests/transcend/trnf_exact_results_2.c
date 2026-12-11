#include <stdio.h>
#include <math.h>
#include <errno.h>
int main(void) {
    int k, d = 0, e = 0, f = 0, g = 0;
    float fact = 1.0f;
    for (k = 1; k <= 256; k++) {
        float m = (float)k * (float)k * (float)k;
        if (cbrtf(m) != (float)k || cbrtf(-m) != -(float)k) d++;
    }
    for (k = -149; k <= 125; k += 2) {
        errno = 0;
        if (hypotf(3.0f * ldexpf(1.0f, k), 4.0f * ldexpf(1.0f, k)) != 5.0f * ldexpf(1.0f, k) || errno) e++;
    }
    for (k = 1; k <= 14; k++) {
        if (tgammaf((float)k) != fact) f++;
        fact *= (float)k;
    }
    if (powf(3.0f, 2.0f) != 9.0f || powf(10.0f, 10.0f) != 1e10f) g++;
    if (logf(1.0f) != 0.0f || signbit(logf(1.0f)) || expf(0.0f) != 1.0f || expf(-0.0f) != 1.0f) g++;
    if (acoshf(1.0f) != 0.0f || signbit(acoshf(1.0f))) g++;
    if (lgammaf(1.0f) != 0.0f || signbit(lgammaf(1.0f)) || lgammaf(2.0f) != 0.0f || signbit(lgammaf(2.0f))) g++;
    if (signbit(hypotf(-0.0f, 0.0f)) || signbit(hypotf(0.0f, -0.0f)) || signbit(hypotf(-0.0f, -0.0f))) g++;
    if (hypotf(-2.0f, -0.0f) != 2.0f || hypotf(-0.0f, -3.0f) != 3.0f || signbit(hypotf(-0.0f, -3.0f))) g++;
    printf("float cubes, triples, factorials, zeros: %d failed, %d %d %d %d\n", d + e + f + g, d, e, f, g);
    return 0;
}
