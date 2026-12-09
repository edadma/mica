#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x4090000000000000, 0x1, 0x7FE0000000000000, 0x4008000000000000, 0x3FEFFFFFFFFFFFFF,
    0x3FF0000000000001, 0x7E37E43C8800759C, 0x3FEDD83F2176FF92, 0x3FF347B93A49D2CF, 0xA267FCD15056A6F,
    0x3FECBA6D10076F50, 0x7938C0A16116702C, 0x32589482295DC02D,
};
static const unsigned long long E[] = {
    0xFFF0000000000000, 0xFFF0000000000000, 0xC090C80000000000, 0x7FF8000000000000, 0xC08FF00000000000,
    0x7FF8000000000000, 0x0, 0x7FF8000000000000, 0xBFF0000000000000, 0x7FF8000000000000,
    0x3FF0000000000000, 0x7FF8000000000000, 0x4090000000000000, 0x7FF8000000000000, 0x7FF0000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0xC03E000000000000, 0x7FF8000000000000, 0x4024000000000000,
    0xC090C80000000000, 0x408FF80000000000, 0x3FF95C01A39FBD68, 0xBCA71547652B82FE, 0x3CB71547652B82FD,
    0x408F24A09F1A8B89, 0xBFB9C0B16264023C, 0x3FD1380C304D76B1, 0xC08AE410C9716A84, 0xBFC3EACC45354EC2,
    0x408CA50937600B36, 0xC06B2C2DB716F868,
};
static const unsigned char K[] = {
    32, 32, 0, 16, 0, 16, 0, 16, 0, 16, 0, 16, 1, 16, 0, 16, 0, 1, 16, 0, 0, 0, 1, 1,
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
        r.v = log2(x.v);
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
    printf("log2: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
