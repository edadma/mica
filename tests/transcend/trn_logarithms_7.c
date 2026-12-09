#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0xBFEFFFFFFFFFFFFF, 0x3C90000000000000, 0xBC90000000000000, 0x3DDB7CDFD9D7BDBB, 0xBDDB7CDFD9D7BDBB,
    0x7E37E43C8800759C, 0x3FE0000000000000, 0xBFE0000000000000, 0x3FF0000000000001, 0xBFD0000000000000,
    0xBF89AA81F9C4B600, 0x3CCE2C4BA26DF13A, 0xBFE9EFCDB3EE0D38, 0x3FBFA46273839EE0, 0x3FE8B81D8B957632,
    0x7B54CBB12CE832FC,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FE62E42FEFA39EF, 0xFFF0000000000000, 0x3FD9F323ECBF984C, 0xBFE62E42FEFA39EF,
    0x3FF193EA7AAD030B, 0x7FF8000000000000, 0x40862E42FEFA39EF, 0x7FF8000000000000, 0x7FF0000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0x3E0FFFFFFFC00000, 0xBE10000000200000, 0xC0425E4F7B2737FA,
    0x3C90000000000000, 0xBC90000000000000, 0x3DDB7CDFD9D1D693, 0xBDDB7CDFD9DDA4E3, 0x4085963447F87FB5,
    0x3FD9F323ECBF984C, 0xBFE62E42FEFA39EF, 0x3FE62E42FEFA39F0, 0xBFD269621134DB92, 0xBF89D406CE3C4374,
    0x3CCE2C4BA26DF136, 0xBFFA9DA49BC2C8DB, 0x3FBDD58ADE3120CB, 0x3FE250E956AB7516, 0x408496040CE39C46,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 32, 1, 1, 1, 16, 1, 16, 0, 16, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = log1p(x.v);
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
    printf("log1p: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
