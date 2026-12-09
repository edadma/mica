#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x40862E42FEFA39EF, 0x4086300000000000, 0xC043000000000000, 0xC042800000000000, 0x3C90000000000000,
    0xBC90000000000000, 0x3DDB7CDFD9D7BDBB, 0xBDDB7CDFD9D7BDBB, 0x3F862E42FEFA39EF, 0x3FE62E42FEFA39EF,
    0xBFE62E42FEFA39EF, 0xBE8A0DC570E88640, 0x403EC5818B51F7D0, 0x3EDEC01DD911742E, 0x40797C633A888130,
    0xBEA8E9A3A0AED090, 0xBFEEF1985ED9C534,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000,
    0x8010000000000000, 0x3FFB7E151628AED3, 0xBFE43A54E4E98864, 0x3FE4C2531C3C0D38, 0xBFD92E9A0720D3EC,
    0x40198E64B8D4DDAE, 0xBFEBAB5557101F8D, 0x7FF0000000000000, 0xBFF0000000000000, 0x7FF0000000000000,
    0xBFF0000000000000, 0x7FF8000000000000, 0x3E10000000200000, 0xBE0FFFFFFFC00000, 0x7FEFFFFFFFFFFF2A,
    0x7FF0000000000000, 0xBFF0000000000000, 0xBFEFFFFFFFFFFFFF, 0x3C90000000000000, 0xBC90000000000000,
    0x3DDB7CDFD9DDA4E3, 0xBDDB7CDFD9D1D693, 0x3F864D1F3BC03077, 0x3FF0000000000000, 0xBFE0000000000000,
    0xBE8A0DC5467BB8E5, 0x42B505E8577C76ED, 0x3EDEC0253C40FA64, 0x64B39D53FEDD46B8, 0xBEA8E9A30585D8BB,
    0xBFE3D531FC710C98,
};
static const unsigned char K[] = {
    0, 0, 33, 33, 1, 1, 1, 1, 1, 1, 1, 1, 32, 0, 0, 0, 0, 1, 1, 1, 32, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = expm1(x.v);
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
    printf("expm1: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
