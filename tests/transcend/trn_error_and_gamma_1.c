#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FE0000000000000, 0x3FDFFFFFFFFFFFFF, 0x3FF4000000000000, 0x4018000000000000, 0x401799999999999A,
    0x170000000000000, 0x160000000000000, 0x4000, 0x1A56E1FC2F8F359, 0x3FEC000000000000,
    0x4004000000000000, 0x403B000000000000, 0x3FC65EC709471CC0, 0x400C0A17F254238C, 0x3FFA97DF3D42B7D0,
    0x3FEB59A338D0CFF0, 0x40161EDFE608671C, 0xBFF2725955D3BA88,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x120DD750429B6D,
    0x80120DD750429B6D, 0x3FEAF767A741088B, 0xBFEAF767A741088B, 0x3FE0A7EF5C18EDD2, 0xBFE0A7EF5C18EDD2,
    0x3FEFD9AE142795E3, 0xBFEFD9AE142795E3, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FF0000000000000,
    0xBFF0000000000000, 0x7FF8000000000000, 0x3E120DD750429B6D, 0xBE120DD750429B6D, 0x3FE0A7EF5C18EDD2,
    0x3FE0A7EF5C18EDD2, 0x3FED8865D98ABE01, 0x3FF0000000000000, 0x3FEFFFFFFFFFFFFF, 0x1720DD750429B6D,
    0x1620DD750429B6D, 0x4837, 0x1A82E6D98711D3A, 0x3FE91724951B8FC6, 0x3FEFFCAA8F4C9BEA,
    0x3FF0000000000000, 0x3FC8FCC8BDA74B9F, 0x3FEFFFFE7F1853DD, 0x3FEF666DB0EE005A, 0x3FE8BE49A0082ADE,
    0x3FEFFFFFFFFFFFD1, 0xBFECB43540625DEE,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 33, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1,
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
        r.v = erf(x.v);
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
    printf("erf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
