#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FF0000000000001, 0x41B0000000000000, 0x41B0000000000001, 0x7E37E43C8800759C, 0x3FF8000000000000,
    0x3FEFFFFFFFFFFFFF, 0x4024000000000000, 0x40493FBE715C2B04, 0x64BB5DD8C5A7ED7B, 0x528F88D1E55A5956,
    0x6D442CF3997DFF3C, 0x3FF0000615722CFC, 0x55D44362380251C1,
};
static const unsigned long long E[] = {
    0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000,
    0x7FF8000000000000, 0x0, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000,
    0x3FF5124271980435, 0x7FF8000000000000, 0x408633CE8FB9F87E, 0x7FF8000000000000, 0x7FF0000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x3E56A09E667F3BCC,
    0x403419ECB712C481, 0x403419ECB712C481, 0x40859BBFD8B83E44, 0x3FEECC2CAEC5160A, 0x7FF8000000000000,
    0x4007F21ED1CE05D4, 0x401275BE10467284, 0x40798CCE88E32EF4, 0x4069E7903196E5E1, 0x407F774ECC6C9FC8,
    0x3F6BE7D5172C123E, 0x406E70FCF5D93D8B,
};
static const unsigned char K[] = {
    16, 16, 16, 16, 16, 16, 0, 16, 16, 16, 1, 16, 1, 16, 0, 16, 0, 16, 16, 1, 1, 1, 1, 1,
    16, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = acosh(x.v);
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
    printf("acosh: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
