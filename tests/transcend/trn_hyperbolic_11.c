#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FEFFFFFFFFFFFFF, 0xBFEFFFFFFFFFFFFF, 0x3FF0000000000001, 0x3E30000000000000, 0x3E20000000000000,
    0x3FE0000000000000, 0x3DDB7CDFD9D7BDBB, 0x3FE62619B979DB36, 0x3FB07168A7EB2850, 0xBFCFF66A0B01F960,
    0xBFE26CA33BDBD278, 0x3FC73644FD3323C0, 0xBFD2F596A8E1D658,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x7FF0000000000000, 0xFFF0000000000000, 0x3FE193EA7AAD030B, 0xBFE193EA7AAD030B,
    0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000, 0x4032B708872320E2,
    0xC032B708872320E2, 0x7FF8000000000000, 0x3E30000000000000, 0x3E20000000000000, 0x3FE193EA7AAD030B,
    0x3DDB7CDFD9D7BDBB, 0x3FEB442EBE1A1FC0, 0x3FB077363F03F80A, 0xBFD053924DB2E63D, 0xBFE4FEC33EC4EB11,
    0x3FC778B95555816A, 0xBFD38B8C36EA802C,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 32, 32, 1, 1, 16, 16, 16, 16, 16, 16, 0, 1, 1, 1, 1, 16, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = atanh(x.v);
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
    printf("atanh: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
