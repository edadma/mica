#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3EFFFFFF, 0x3F000000,
    0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x4127FFFF, 0x41280000, 0x41280001, 0xC1280001,
    0xC1280000, 0xC127FFFF, 0x42B2FFFF, 0x42B30000, 0x42B30001, 0xC2B30001, 0xC2B30000, 0xC2B2FFFF,
    0x42B2D4FB, 0x42B2D4FC, 0x42B2D4FD, 0xC2B2D4FD, 0xC2B2D4FC, 0xC2B2D4FB, 0x3F7FFFFF, 0x3F800000,
    0x3F800001, 0xBF800001, 0xBF800000, 0xBF7FFFFF, 0xC0400001, 0xC0400000, 0xC03FFFFF, 0x403FFFFF,
    0x40400000, 0x40400001, 0x3FFA92DD, 0x3FFA2981, 0xB5AE0A32, 0x3C511A59, 0xB6D79470, 0x3C393415,
    0xB8B102CB, 0xBEF71934, 0x39FC813A, 0x41D656E9, 0x428A6007, 0xB94DCFFF, 0x36CEA1DB, 0x38541CE4,
    0xBDD638E5, 0x3DB70A8D, 0x3485AFC9, 0xB304FD48, 0x3C41C5EA, 0x3B745F3C, 0x40FDB19D, 0x3BDA34B4,
    0xBE84B493, 0x37330466, 0x425707B6, 0xBE1C58E2,
};
static const unsigned long E[] = {
    0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F90560C, 0x3F90560C,
    0x3F90560C, 0x3F90560C, 0x3F90560C, 0x3F90560C, 0x468DDB78, 0x468DDB81, 0x468DDB8A, 0x468DDB8A,
    0x468DDB81, 0x468DDB78, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000,
    0x7F7FFF6C, 0x7F7FFFEC, 0x7F800000, 0x7F800000, 0x7F7FFFEC, 0x7F7FFF6C, 0x3FC583AA, 0x3FC583AB,
    0x3FC583AC, 0x3FC583AC, 0x3FC583AB, 0x3FC583AA, 0x41211527, 0x41211525, 0x41211522, 0x41211522,
    0x41211525, 0x41211527, 0x4067275B, 0x406670D5, 0x3F800000, 0x3F8002AB, 0x3F800000, 0x3F800218,
    0x3F800000, 0x3F8F32C0, 0x3F800001, 0x524950CD, 0x70E16E42, 0x3F800000, 0x3F800000, 0x3F800000,
    0x3F80B36D, 0x3F8082F6, 0x3F800000, 0x3F800000, 0x3F80024B, 0x3F80003A, 0x44AD5AEF, 0x3F8000BA,
    0x3F8452D8, 0x3F800000, 0x65BC25D3, 0x3F817EB0,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 32, 32, 32, 32, 32, 32, 1, 1, 32, 32, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1,
};

static unsigned long key(unsigned long b) { return b & 0x80000000 ? 0x80000000 - (b & 0x7FFFFFFF) : 0x80000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { float v; unsigned long b; } x, y, r;
        int en;
        x.b = i < 0 ? C[i] : X[i - 0];
        y.b = 0;
        errno = 0;
        r.v = coshf(x.v);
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
    printf("coshf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
