#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x41B0000000000000, 0x41B0000000000001, 0x3E30000000000000, 0x3E20000000000000, 0x7E37E43C8800759C,
    0x3FB999999999999A, 0x3DDB7CDFD9D7BDBB, 0xD047FC71A752F28F, 0xE98357581F3099CB, 0xF6AC5FED8C4103AB,
    0x73C1B9D01B974BBD, 0x76A9EDED0E3B5441, 0xD74AC6E6285B53A2,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FEC34366179D427, 0xBFEC34366179D427, 0x3FDECC2CAEC5160A, 0xBFDECC2CAEC5160A,
    0x3FF719218313D087, 0xBFF719218313D087, 0x408633CE8FB9F87E, 0xC08633CE8FB9F87E, 0x7FF0000000000000,
    0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000, 0x403419ECB712C481,
    0x403419ECB712C481, 0x3E30000000000000, 0x3E20000000000000, 0x40859BBFD8B83E44, 0x3FB98EB9E7E5FC3E,
    0x3DDB7CDFD9D7BDBB, 0xC066C04D64C4F082, 0xC07CDD35F23BF6C7, 0xC082FE28A1DFE605, 0x4081FB5116BB2EB2,
    0x4082FD70106F6F67, 0xC0703C082F4B673B,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = asinh(x.v);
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
    printf("asinh: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
