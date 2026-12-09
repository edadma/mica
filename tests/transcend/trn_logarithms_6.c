#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3FC7B1EF, 0x3F03B186, 0x3FF607FE, 0x3FE830B1, 0x3FD53127, 0x3F183B9D,
};
static const unsigned long E[] = {
    0xFF800000, 0xFF800000, 0xFF800000, 0xFF800000, 0xFF800000, 0xFF800000, 0x0, 0x7FC00000,
    0xBE9A209B, 0x7FC00000, 0x3E9A209B, 0x7FC00000, 0x7F800000, 0x7FC00000, 0x7F800000, 0x7FC00000,
    0x7FC00000, 0xC1107E91, 0x7FC00000, 0xC23369F4, 0x421A209B, 0x3E45CB09, 0xBE93CD50, 0x3E914BA5,
    0x3E846BAA, 0x3E62E0DF, 0xBE67262C,
};
static const unsigned char K[] = {
    32, 32, 32, 32, 32, 32, 0, 16, 1, 16, 1, 16, 0, 16, 0, 16, 0, 1, 16, 1, 1, 1, 1, 1,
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
        r.v = log10f(x.v);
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
    printf("log10f: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
