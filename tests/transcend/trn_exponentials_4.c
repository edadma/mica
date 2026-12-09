#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x42FFFFFF, 0x43000000, 0xC3150000, 0xC3160000, 0xC2FD0000, 0xC364B08A, 0xC3DAC26A, 0xC3D0562E,
    0xC4475F7B, 0xC40A5C00, 0x43B201FB,
};
static const unsigned long E[] = {
    0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40000000, 0x3F000000,
    0x3FB504F3, 0x3F3504F3, 0x40800000, 0x3E800000, 0x7F800000, 0x0, 0x7F800000, 0x0,
    0x7FC00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x7F800000, 0x7F7FFFA7, 0x7F800000, 0x1,
    0x0, 0x5A827A, 0x0, 0x0, 0x0, 0x0, 0x0, 0x7F800000,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 32, 1, 32, 1,
    32, 33, 32, 32, 32, 32, 32, 32,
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
        r.v = exp2f(x.v);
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
    printf("exp2f: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
