#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3EFFFFFF, 0x3F000000,
    0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x3F7FFFFE, 0x3F7FFFFF, 0x3F800000, 0xBF800000,
    0xBF7FFFFF, 0xBF7FFFFE, 0x3E7FFFFF, 0x3E800000, 0x3E800001, 0xBE800001, 0xBE800000, 0xBE7FFFFF,
    0x3BFE46F4, 0xBB9223EA, 0x37916E34, 0xB8BA7EAE, 0xBE493A11, 0x3AF7A161, 0x38F50A84, 0xB952D7A5,
    0xBBE54051, 0xBC6E8115, 0x37F9721F, 0x3A8F49C2, 0x37C3C0C9, 0x34D9CA92, 0x33AD1C01, 0x35F7B3BA,
    0x33204F0F, 0xB2D10264, 0xBE9187E9, 0xBED11B5B, 0x3F6E968D, 0x33C80FA5, 0x32B39182, 0x39007111,
    0x3597E837, 0xB830D061,
};
static const unsigned long E[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3F0C9F53, 0x3F0C9F54,
    0x3F0C9F55, 0xBF0C9F55, 0xBF0C9F54, 0xBF0C9F53, 0x41051592, 0x410AA123, 0x7F800000, 0xFF800000,
    0xC10AA123, 0xC1051592, 0x3E82C577, 0x3E82C578, 0x3E82C579, 0xBE82C579, 0xBE82C578, 0xBE82C577,
    0x3BFE4843, 0xBB92242A, 0x37916E34, 0xB8BA7EAE, 0xBE4BE0F7, 0x3AF7A174, 0x38F50A84, 0xB952D7A5,
    0xBBE54146, 0xBC6E8565, 0x37F9721F, 0x3A8F49C6, 0x37C3C0C9, 0x34D9CA92, 0x33AD1C01, 0x35F7B3BA,
    0x33204F0F, 0xB2D10264, 0xBE95A6E0, 0xBEDE0E67, 0x3FD62E37, 0x33C80FA5, 0x32B39182, 0x39007111,
    0x3597E837, 0xB830D061,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 32, 32,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1,
};

static unsigned long key(unsigned long b) { return b & 0x80000000 ? 0x80000000 - (b & 0x7FFFFFFF) : 0x80000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { float v; unsigned long b; } x, y, r;
        int en;
        x.b = i < 0 ? C[i] : X[i - 0];
        y.b = 0;
        errno = 0;
        r.v = atanhf(x.v);
        en = errno == ERANGE ? 2 : errno == EDOM ? 1 : 0;
        if (r.v != r.v && (E[i] & 0x7F800000) == 0x7F800000 && (E[i] & 0x7FFFFFFF) != 0x7F800000)
            d = 0;
        else
            d = key(r.b) > key(E[i]) ? key(r.b) - key(E[i]) : key(E[i]) - key(r.b);
        if (d > (unsigned)(K[i] & 15) || en != K[i] >> 4) {
            bad++;
            printf("fail %u %llx %d\n", i, (unsigned long long)r.b, en);
        }
        if (d > worst) worst = d;
    }
    printf("atanhf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
