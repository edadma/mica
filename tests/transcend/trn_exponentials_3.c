#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x408FF80000000000, 0x408FFFFFFFFFFFFF, 0x4090000000000000, 0xC08FF00000000000, 0xC090C80000000000,
    0xC090CC0000000000, 0xC090CE0000000000, 0xC090CA0000000000, 0x3FE0000000000000, 0xBFE0000000000000,
    0x4024000000000000, 0x400A666666666666, 0xC06C96114DB34280, 0xC07B584D3D3CD43A, 0xC07A0AC5BACCE86E,
    0xC088EBEF54F2F00F, 0xC0814B8004C221E8, 0x4076403F5284486C,
};
static const unsigned long long E[] = {
    0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000,
    0x3FF0000000000000, 0x4000000000000000, 0x3FE0000000000000, 0x3FF6A09E667F3BCD, 0x3FE6A09E667F3BCD,
    0x4010000000000000, 0x3FD0000000000000, 0x7FF0000000000000, 0x0, 0x7FF0000000000000,
    0x0, 0x7FF8000000000000, 0x3FF00000002C5C86, 0x3FEFFFFFFFA746F4, 0x7FE0000000000000,
    0x7FEFFFFFFFFFFD3A, 0x7FF0000000000000, 0x10000000000000, 0x1, 0x0,
    0x0, 0x1, 0x3FF6A09E667F3BCD, 0x3FE6A09E667F3BCD, 0x4090000000000000,
    0x4023B2C47BFF8328, 0x31A3D7352BB7B932, 0x24965565A5F48B05, 0x25E4110E6516C2B0, 0xE16C163AA210B2B,
    0x1D57A10AB6062A52, 0x56302C20B12E2CCD,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 32, 32, 0, 0, 0, 1, 1, 1, 1, 32, 1, 1,
    32, 32, 33, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1,
};

static unsigned long long key(unsigned long long b) { return b & 0x8000000000000000 ? 0x8000000000000000 - (b & 0x7FFFFFFFFFFFFFFF) : 0x8000000000000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { double v; unsigned long long b; } x, y, r;
        int en;
        x.b = i < 19 ? C[i] : X[i - 19];
        y.b = 0;
        errno = 0;
        r.v = exp2(x.v);
        en = errno == ERANGE ? 2 : errno == EDOM ? 1 : 0;
        if (r.v != r.v && (E[i] & 0x7FF0000000000000) == 0x7FF0000000000000 && (E[i] & 0x7FFFFFFFFFFFFFFF) != 0x7FF0000000000000)
            d = 0;
        else
            d = key(r.b) > key(E[i]) ? key(r.b) - key(E[i]) : key(E[i]) - key(r.b);
        if (d > (unsigned)(K[i] & 15) || en != K[i] >> 4) {
            bad++;
            printf("fail %u %llx %d\n", i, (unsigned long long)r.b, en);
        }
        if (d > worst) worst = d;
    }
    printf("exp2: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
