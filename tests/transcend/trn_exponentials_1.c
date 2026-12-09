#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x40862E42FEFA39EF, 0x40862E42FEFA39F0, 0xC086232BDD7ABCD2, 0xC0874910D52D3051, 0xC0874910D52D3052,
    0xC087480000000000, 0x1A56E1FC2F8F359, 0x81A56E1FC2F8F359, 0x3C90000000000000, 0x3FE62E42FEFA39EF,
    0x3FF0A2B23F3BAB73, 0x4059000000000000, 0x40500741FCE08328, 0xC08371C58BADC521, 0xC07838B65C977790,
    0x4072507C9A904F68, 0xC05FCB2564500B58, 0x4082EFAC3733D50C,
};
static const unsigned long long E[] = {
    0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000,
    0x3FF0000000000000, 0x4005BF0A8B145769, 0x3FD78B56362CEF38, 0x3FFA61298E1E069C, 0x3FE368B2FC6F960A,
    0x401D8E64B8D4DDAE, 0x3FC152AAA3BF81CC, 0x7FF0000000000000, 0x0, 0x7FF0000000000000,
    0x0, 0x7FF8000000000000, 0x3FF0000000400000, 0x3FEFFFFFFF800000, 0x7FEFFFFFFFFFFF2A,
    0x7FF0000000000000, 0x1000000000007C, 0x1, 0x0, 0x1,
    0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x4000000000000000, 0x4006A09E667F3BCC,
    0x48F3494A9B171BF5, 0x45B690EEBFB2BA3B, 0x7D408073488FE5B, 0x1CFDAE30B9DCFB97, 0x5A5AF985E61F361E,
    0x34770BE5A1F72B87, 0x76928F8555C9B7EA,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 32, 32, 0, 0, 0, 1, 1, 1, 32, 1, 33, 32,
    33, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = exp(x.v);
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
    printf("exp: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
