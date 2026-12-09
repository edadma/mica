#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FE0000000000000, 0x3FDFFFFFFFFFFFFF, 0x4036000000000000, 0x4035FFFFFFFFFFFF, 0x408633CE8FB9F87D,
    0x408633CE8FB9F87E, 0x408633CE8FB9F87E, 0x4086380000000000, 0x3E40000000000000, 0x3E30000000000000,
    0xBFE233187A73EAC8, 0x404D85DC087F03D0, 0x407F743FEB5B0AF0, 0xC007AD09FF61167E, 0xC0797FBEBAA31A71,
    0xBFD8FEE6B4CADB40,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FF2CD9FC44EB982, 0xBFF2CD9FC44EB982, 0x3FE0ACD00FE63B97, 0xBFE0ACD00FE63B97,
    0x400D03CF63B6E19F, 0xC00D03CF63B6E19F, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF0000000000000,
    0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000, 0x3FE0ACD00FE63B97,
    0x3FE0ACD00FE63B96, 0x41DAB5ADB9C43600, 0x41DAB5ADB9C435E5, 0x7FEFFFFFFFFFFD3B, 0x7FF0000000000000,
    0x7FF0000000000000, 0x7FF0000000000000, 0x3E40000000000000, 0x3E30000000000000, 0xBFE3325CDD331AFA,
    0x453230907BA4F0F1, 0x6D40AA5E76826C51, 0xC0233C7F7CE8440C, 0xE4A831B47090A4B9, 0xBFD9A2D2B0AF4820,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 1, 1, 32, 32, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    32, 32, 32, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = sinh(x.v);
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
    printf("sinh: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
