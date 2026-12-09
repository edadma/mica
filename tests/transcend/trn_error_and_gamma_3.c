#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FE0000000000000, 0x3FDFFFFFFFFFFFFF, 0x3FF4000000000000, 0x3FF3FFFFFFFFFFFF, 0x4004000000000000,
    0x4003FFFFFFFFFFFF, 0x4018000000000000, 0xC018000000000000, 0xC01799999999999A, 0x403A800000000000,
    0x403A99999999999A, 0x403B333333333333, 0x403B4CCCCCCCCCCD, 0x403B4CCCCCCCCCCC, 0x403C000000000000,
    0x3FEC000000000000, 0x4014E331FDBE32A4, 0xC0025A5F15400980, 0x4031C3FA1FE872FA, 0xBFF6045495431998,
    0x40375B20C2FC3A9C, 0xC01657561F4E44B6,
};
static const unsigned long long E[] = {
    0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000, 0x3FF0000000000000,
    0x3FF0000000000000, 0x3FC4226162FBDDD5, 0x3FFD7BB3D3A08445, 0x3FDEB02147CE245C, 0x3FF853F7AE0C76E9,
    0x3F7328F5EC350E67, 0x3FFFECD70A13CAF2, 0x0, 0x4000000000000000, 0x0,
    0x4000000000000000, 0x7FF8000000000000, 0x3FEFFFFFFF6F9145, 0x3FF000000048375D, 0x3FDEB02147CE245C,
    0x3FDEB02147CE245D, 0x3FB3BCD133AA0FFC, 0x3FB3BCD133AA1000, 0x3F3AAB859B20AC9E, 0x3F3AAB859B20ACB0,
    0x3C78CF81557D20B6, 0x4000000000000000, 0x4000000000000000, 0x43DF6725A60CF5, 0xC860A467B1A5,
    0x2, 0x0, 0x0, 0x0, 0x3FCBA36DAB91C0E9,
    0x3D457B530B312FC4, 0x3FFFFB2DC7592303, 0x2329BD10DDD49AB3, 0x3FFF2C70F742059F, 0xE68D9DD0B5974BC,
    0x3FFFFFFFFFFFFFF3,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 32, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 33, 33, 32, 32, 32, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = erfc(x.v);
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
    printf("erfc: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
