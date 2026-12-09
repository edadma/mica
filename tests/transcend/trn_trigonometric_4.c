#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x7E967699, 0x3FC90FDB, 0x40490FDB, 0xC107BF3B, 0x6D8B0EA4, 0x40D0CFCC, 0x40424E59, 0xC09957C2,
    0x6A2DC268,
};
static const unsigned long E[] = {
    0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F0A5140, 0x3F0A5140,
    0x3F60A940, 0x3F60A940, 0xBED51133, 0xBED51133, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000,
    0x7FC00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F5A5F96, 0x3E1655CD, 0xB33BBD2E, 0xBF800000,
    0xBF16DD12, 0x3F7B2720, 0x3F78877C, 0xBF7E9334, 0x3DA2CB7E, 0xBF05D1E7,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 16, 16, 16, 16, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1,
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
        r.v = cosf(x.v);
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
    printf("cosf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
