#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3E7FFFFF, 0x3E800000,
    0x3E800001, 0xBE800001, 0xBE800000, 0xBE7FFFFF, 0x41119999, 0x4111999A, 0x4111999B, 0xC111999B,
    0xC111999A, 0xC1119999, 0x3F0CCCCC, 0x3F0CCCCD, 0x3F0CCCCE, 0xBF0CCCCE, 0xBF0CCCCD, 0xBF0CCCCC,
    0x3FFFFFFF, 0x40000000, 0x40000001, 0xC0000001, 0xC0000000, 0xBFFFFFFF, 0x3E91516A, 0x3E904E2F,
    0x4109D4FA, 0x36B3114F, 0xB9A201F6, 0xB7F06CDF, 0xC06F8836, 0xBAB4F0F7, 0xB3F1033D, 0x365422D5,
    0xBA1CB3A9, 0xB442A09A, 0x40A12C65, 0xB29F36B8, 0x3D8B5F91, 0xBAF0847D, 0xBB9B7FA4, 0xC18E3BB9,
    0x3CCC7EF9, 0x3284F7F9, 0xB533CAA4, 0x32B54B6D, 0x411CF91A, 0x4186B6BC, 0xB63B8D78, 0x4091F1F5,
};
static const unsigned long E[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3E7ACBF4, 0x3E7ACBF5,
    0x3E7ACBF7, 0xBE7ACBF7, 0xBE7ACBF5, 0xBE7ACBF4, 0x3F800000, 0x3F800000, 0x3F800000, 0xBF800000,
    0xBF800000, 0xBF800000, 0x3F002217, 0x3F002218, 0x3F002219, 0xBF002219, 0xBF002218, 0xBF002217,
    0x3F76CA83, 0x3F76CA83, 0x3F76CA83, 0xBF76CA83, 0xBF76CA83, 0xBF76CA83, 0x3E8D89A7, 0x3E8C9A1A,
    0x3F7FFFFF, 0x36B3114F, 0xB9A201F6, 0xB7F06CDF, 0xBF7FB67B, 0xBAB4F0EF, 0xB3F1033D, 0x365422D5,
    0xBA1CB3A8, 0xB442A09A, 0x3F7FFA78, 0xB29F36B8, 0x3D8B2896, 0xBAF0846B, 0xBB9B7F58, 0xBF800000,
    0x3CCC741A, 0x3284F7F9, 0xB533CAA4, 0x32B54B6D, 0x3F800000, 0x3F800000, 0xB63B8D78, 0x3F7FF1AD,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 0, 1, 1, 1, 1, 1, 1,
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
        r.v = tanhf(x.v);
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
    printf("tanhf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
