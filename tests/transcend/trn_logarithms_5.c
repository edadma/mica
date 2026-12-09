#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x4024000000000000, 0x4059000000000000, 0x4480F0CF064DD592, 0x3B5E392010175EE6, 0x7E37E43C8800759C,
    0x1A56E1FC2F8F359, 0x3FB999999999999A, 0x3FF0000000000001, 0x4008000000000000, 0x5076C640013CF6D8,
    0x3FF8F63DE33BAA1B, 0x3FE07630C9593D9A, 0x3FFEC0FFC8FEB4D1, 0x3FFD061619D3D240, 0x50A605886DF6EA0D,
};
static const unsigned long long E[] = {
    0xFFF0000000000000, 0xFFF0000000000000, 0xC07434E6420F4374, 0x7FF8000000000000, 0xC0733A7146F72A42,
    0x7FF8000000000000, 0x0, 0x7FF8000000000000, 0xBFD34413509F79FF, 0x7FF8000000000000,
    0x3FD34413509F79FF, 0x7FF8000000000000, 0x40734413509F79FF, 0x7FF8000000000000, 0x7FF0000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0xC0220FD21B95825F, 0x7FF8000000000000, 0x3FF0000000000000,
    0x4000000000000000, 0x4036000000000000, 0xC036000000000000, 0x4072C00000000000, 0xC072C00000000000,
    0xBFF0000000000000, 0x3C9BCB7B1526E50D, 0x3FDE8927964FD5FD, 0x4053E80408293596, 0x3FC8B96135AD47DB,
    0xBFD279A9F270629E, 0x3FD22974AAF4810C, 0x3FD08D754063D485, 0x405420E11549FCE7,
};
static const unsigned char K[] = {
    32, 32, 1, 16, 1, 16, 0, 16, 1, 16, 1, 16, 1, 16, 0, 16, 0, 1, 16, 0, 0, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = log10(x.v);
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
    printf("log10: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
