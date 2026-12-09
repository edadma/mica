#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x4008000000000000, 0x7FF0000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x3FF0000000000000,
    0x8000000000000000, 0x7FEFFFFFFFFFFFFF, 0x7FEFFFFFFFFFFFFF, 0x3, 0x1,
    0x1A56E1FC2F8F359, 0x3FF0000000000000, 0x3FF0000000000000, 0x7FE1CCF385EBC8A0, 0x0,
    0x1, 0x3FF0000000000000, 0x5CEB748BC1DDF60C, 0xB094925F9DD98518, 0x9AA900F11BEC1A5C,
    0x5C5CB7B09E0EDB68, 0x2BDFD8EBE0BEC5A2, 0xF2711FB06DAD6E08,
};
static const unsigned long long Y[] = {
    0x4010000000000000, 0x7FF8000000000000, 0xFFF0000000000000, 0x3FF0000000000000, 0x0,
    0xC008000000000000, 0x7FEFFFFFFFFFFFFF, 0x3FF0000000000000, 0x4, 0x1,
    0x1A56E1FC2F8F359, 0x3C30000000000000, 0x3C20000000000000, 0x7FE1CCF385EBC8A0, 0x0,
    0x0, 0x1A56E1FC2F8F359, 0xE702BDA1B1A9A2F0, 0x1E6BBF914FD9FEE0, 0x15C35F4A6FE1B364,
    0xEA9A78BB350AAB56, 0x8DC249CF2FF45400, 0x317F7CCC862918EC,
};
static const unsigned long long E[] = {
    0x4014000000000000, 0x7FF0000000000000, 0x7FF0000000000000, 0x7FF8000000000000, 0x3FF0000000000000,
    0x4008000000000000, 0x7FF0000000000000, 0x7FEFFFFFFFFFFFFF, 0x5, 0x1,
    0x1AE4E8D12762225, 0x3FF0000000000000, 0x3FF0000000000000, 0x7FE92C80954C51F5, 0x0,
    0x1, 0x3FF0000000000000, 0x6702BDA1B1A9A2F0, 0x3094925F9DD98518, 0x1AA900F11BEC1A5C,
    0x6A9A78BB350AAB56, 0x2BDFD8EBE0BEC5A2, 0x72711FB06DAD6E08,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 32, 1, 1, 33, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1,
};

static unsigned long long key(unsigned long long b) { return b & 0x8000000000000000 ? 0x8000000000000000 - (b & 0x7FFFFFFFFFFFFFFF) : 0x8000000000000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { double v; unsigned long long b; } x, y, r;
        int en;
        x.b = i < 0 ? C[i] : X[i - 0];
        y.b = Y[i];
        errno = 0;
        r.v = hypot(x.v, y.v);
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
    printf("hypot: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
