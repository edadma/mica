#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x42B2D4FD, 0x42B2D4FE, 0xBF1198C4, 0x426C2EE0, 0x43FBA1FF, 0xC03D6850, 0xC3CBFDF6, 0xBEC7F736,
};
static const unsigned long E[] = {
    0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F966CFE, 0xBF966CFE,
    0x3F056680, 0xBF056680, 0x40681E7B, 0xC0681E7B, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000,
    0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F800000, 0x7F800000, 0x7F800000, 0xBF1992E7,
    0x6991847A, 0x7F800000, 0xC119E3FC, 0xFF800000, 0xBECD1696,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 33, 32, 32, 32, 1,
    1, 32, 1, 32, 1,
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
        r.v = sinhf(x.v);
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
    printf("sinhf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
