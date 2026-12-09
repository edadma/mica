#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x420C28F6, 0x420C3333, 0xC22A0000, 0xC2360000, 0xC1024943, 0xC0E7305D, 0xBFC81FBC, 0xC034998D,
    0xC032344A, 0x405CA62A,
};
static const unsigned long E[] = {
    0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x3F800000, 0x7FC00000,
    0x3FE2DFC5, 0xC062DFC5, 0x3F800000, 0x7FC00000, 0x7F800000, 0x7FC00000, 0x7F800000, 0x7FC00000,
    0x7FC00000, 0x4E800000, 0xCE800000, 0x7F800000, 0x7F800000, 0x7F7FE95F, 0x7F800000, 0x80000000,
    0x0, 0xB90A7D79, 0x3A1FA621, 0x40136D6A, 0xBF9D301E, 0xBF8B46EB, 0x4048D951,
};
static const unsigned char K[] = {
    32, 32, 32, 32, 32, 32, 1, 16, 1, 1, 1, 16, 0, 16, 0, 16, 0, 1, 1, 32, 32, 1, 32, 32,
    32, 1, 1, 1, 1, 1, 1,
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
        r.v = tgammaf(x.v);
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
    printf("tgammaf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
