#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x3FE0000000000001,
    0x3FEFFFFFFFFFFFFF, 0x3FF0000000000001, 0x3E40000000000000, 0x3E30000000000000, 0x3FE6A09E667F3BCD,
    0xBFA74804B859F220, 0xBFE5D66994AE9694, 0xBFEC10A667C4AEAA, 0x3FE5CD23CCC6FAC2, 0x3FDA451C672E5EDC,
    0xBFC77ABB0690ECC8,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FF921FB54442D18, 0xBFF921FB54442D18, 0x3FE0C152382D7366, 0xBFE0C152382D7366,
    0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000, 0x3FF921FB54442D18,
    0xBFF921FB54442D18, 0x3FE0C152382D7366, 0xBFE0C152382D7366, 0x3FE0C152382D7367, 0x3FF921FB50442D18,
    0x7FF8000000000000, 0x3E40000000000000, 0x3E30000000000000, 0x3FE921FB54442D19, 0xBFA74A12FFC8853B,
    0xBFE808CA0542F416, 0xBFF11D49767D3136, 0x3FE7FC1CDDD8D667, 0x3FDB11E60EF78F62, 0xBFC79CF5907ABA5F,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 16, 16, 16, 16, 16, 16, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 16, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = asin(x.v);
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
    printf("asin: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
