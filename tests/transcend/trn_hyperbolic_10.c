#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3F800001, 0x4249FDF4, 0x3F800031, 0x6A63D53B, 0x3FC82969, 0x4E462E1B, 0x6FDCFD6F,
};
static const unsigned long E[] = {
    0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x0, 0x7FC00000,
    0x7FC00000, 0x7FC00000, 0x3FA89214, 0x7FC00000, 0x7F800000, 0x7FC00000, 0x7F800000, 0x7FC00000,
    0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x42B2D4FC, 0x3A000000, 0x4093ADF1, 0x3B5FFFF9,
    0x4270BFBC, 0x3F823A2A, 0x41A9DA3D, 0x4287900F,
};
static const unsigned char K[] = {
    16, 16, 16, 16, 16, 16, 0, 16, 16, 16, 1, 16, 0, 16, 0, 16, 0, 16, 16, 16, 1, 1, 1, 1,
    1, 1, 1, 1,
};

static unsigned long key(unsigned long b) { return b & 0x80000000 ? 0x80000000 - (b & 0x7FFFFFFF) : 0x80000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { float v; unsigned long b; } x, y, r;
        int en;
        x.b = i < 21 ? C[i] : X[i - 21];
        y.b = 0;
        errno = 0;
        r.v = acoshf(x.v);
        en = errno == ERANGE ? 2 : errno == EDOM ? 1 : 0;
        if (r.v != r.v && (E[i] & 0x7F800000) == 0x7F800000 && (E[i] & 0x7FFFFFFF) != 0x7F800000)
            d = 0;
        else
            d = key(r.b) > key(E[i]) ? key(r.b) - key(E[i]) : key(E[i]) - key(r.b);
        if (d > (unsigned)(K[i] & 15) || en != K[i] >> 4) {
            bad++;
            printf("fail %u %llx %d\n", i, (unsigned long long)r.b, en);
        }
        if (d > worst) worst = d;
    }
    printf("acoshf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
