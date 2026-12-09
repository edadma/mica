#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FF0000000000000, 0xBFF0000000000000, 0x4410000000000000, 0x4420000000000000, 0x3E40000000000000,
    0x3E30000000000000, 0x3FA0000000000000, 0x3FEF000000000000, 0x3FF0842108421085, 0x4040000000000000,
    0x403FFFFFFFFFFFFF, 0x7E37E43C8800759C, 0x43425AD2663BF33C, 0x43519994367AF7B5, 0xC2D6F7F24242BB97,
    0x3FB1CC23F8E139DF, 0x3EC5C7B79BA8E031, 0x43642C5C9B61168B,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FE921FB54442D18, 0xBFE921FB54442D18, 0x3FDDAC670561BB4F, 0xBFDDAC670561BB4F,
    0x3FF1B6E192EBBE44, 0xBFF1B6E192EBBE44, 0x3FF921FB54442D18, 0xBFF921FB54442D18, 0x3FF921FB54442D18,
    0xBFF921FB54442D18, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000, 0x3FE921FB54442D18,
    0xBFE921FB54442D18, 0x3FF921FB54442D18, 0x3FF921FB54442D18, 0x3E40000000000000, 0x3E30000000000000,
    0x3F9FFD55BBA97625, 0x3FE89FF5FF57F1F8, 0x3FE9A400A930683A, 0x3FF8A205FD558740, 0x3FF8A205FD558740,
    0x3FF921FB54442D18, 0x3FF921FB54442D18, 0x3FF921FB54442D18, 0xBFF921FB54442CEC, 0x3FB1C4D24D2B88FB,
    0x3EC5C7B79BA8AA61, 0x3FF921FB54442D18,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = atan(x.v);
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
    printf("atan: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
