#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FE199999999999A, 0x3FE1999999999999, 0x4036000000000000, 0x4035FFFFFFFFFFFF, 0x3E40000000000000,
    0x4033000000000000, 0x3FB999999999999A, 0xC02B4C03F9DA3C39, 0x402B406CBFF8B974, 0xBFC77ABB0690ECC8,
    0xC033C7C92C2A23F5, 0xBF7CF088F1936400, 0xBFE20AFDBA35BF34,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FE85EFAB514F394, 0xBFE85EFAB514F394, 0x3FDD9353D7568AF3, 0xBFDD9353D7568AF3,
    0x3FEED9505E1BC3D4, 0xBFEED9505E1BC3D4, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FF0000000000000,
    0xBFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000, 0x3FE00442F6419203,
    0x3FE00442F6419202, 0x3FF0000000000000, 0x3FF0000000000000, 0x3E40000000000000, 0x3FEFFFFFFFFFFFFF,
    0x3FB983D7795F413A, 0xBFEFFFFFFFFF9DB8, 0x3FEFFFFFFFFF992B, 0xBFC73835C866820F, 0xBFF0000000000000,
    0xBF7CF06962C51087, 0xBFE058A7E3A16C56,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = tanh(x.v);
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
    printf("tanh: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
