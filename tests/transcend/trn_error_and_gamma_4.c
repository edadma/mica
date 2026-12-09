#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x41200000, 0x4121999A, 0x41130A3D, 0x40A71990, 0xC012D2F9, 0x418E1FD1, 0xBFB022A5, 0x41BAD906,
    0xC0B2BAB1,
};
static const unsigned long E[] = {
    0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000, 0x3E21130B, 0x3FEBDD9F,
    0x3EF5810A, 0x3FC29FBD, 0x3B9947AF, 0x3FFF66B8, 0x0, 0x40000000, 0x0, 0x40000000,
    0x7FC00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x0, 0x1, 0x0, 0x8B3C4A,
    0x2A2BDA94, 0x3FFFD96E, 0x0, 0x3FF96388, 0x0, 0x40000000,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 32, 33, 32, 1,
    1, 1, 32, 1, 32, 1,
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
        r.v = erfcf(x.v);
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
    printf("erfcf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
