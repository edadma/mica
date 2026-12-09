#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3F6EC1F9, 0x3F9A3DCA, 0x3F65D369, 0x3FC9A7F9, 0x3A543A1F, 0x3FDF2A8F,
};
static const unsigned long E[] = {
    0xFF800000, 0xFF800000, 0xFF800000, 0xFF800000, 0xFF800000, 0xFF800000, 0x0, 0x7FC00000,
    0xBF800000, 0x7FC00000, 0x3F800000, 0x7FC00000, 0x7F800000, 0x7FC00000, 0x7F800000, 0x7FC00000,
    0x7FC00000, 0xC1F00000, 0x7FC00000, 0xC3150000, 0x43000000, 0xBDCE058C, 0x3E89C062, 0xBE1F565F,
    0x3F27DF77, 0xC124541D, 0x3F4D4E3C,
};
static const unsigned char K[] = {
    32, 32, 32, 32, 32, 32, 0, 16, 0, 16, 0, 16, 0, 16, 0, 16, 0, 1, 16, 0, 1, 1, 1, 1,
    1, 1, 1,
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
        r.v = log2f(x.v);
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
    printf("log2f: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
