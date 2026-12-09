#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3EFFFFFF, 0x3F000000,
    0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x4127FFFF, 0x41280000, 0x41280001, 0xC1280001,
    0xC1280000, 0xC127FFFF, 0x42B2FFFF, 0x42B30000, 0x42B30001, 0xC2B30001, 0xC2B30000, 0xC2B2FFFF,
    0x42B2D4FB, 0x42B2D4FC, 0x42B2D4FD, 0xC2B2D4FD, 0xC2B2D4FC, 0xC2B2D4FB, 0x3F7FFFFF, 0x3F800000,
    0x3F800001, 0xBF800001, 0xBF800000, 0xBF7FFFFF, 0x3F11A615, 0xBF255ECF, 0xB56E094F, 0xC0F648FB,
    0x3E91C178, 0x3F4BF8BB, 0xBE7E9FED, 0x358CF37D, 0x3E58F03F, 0xB3097F2A, 0xB575DA4F, 0x3FADE17D,
    0x37D171EB, 0xC14399CB, 0x35078664, 0xB34FFA00, 0x3EFE86A7, 0xC1D8BECD, 0xB738690D, 0x39D0C32E,
    0x423D53B9, 0x38384C93, 0xB5D0D7BD, 0xB8DDBDA3, 0xB7F53720, 0xC0CC73A4,
};
static const unsigned long E[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3F056680, 0x3F056680,
    0x3F056682, 0xBF056682, 0xBF056680, 0xBF056680, 0x468DDB78, 0x468DDB81, 0x468DDB8A, 0xC68DDB8A,
    0xC68DDB81, 0xC68DDB78, 0x7F800000, 0x7F800000, 0x7F800000, 0xFF800000, 0xFF800000, 0xFF800000,
    0x7F7FFF6C, 0x7F7FFFEC, 0x7F800000, 0xFF800000, 0xFF7FFFEC, 0xFF7FFF6C, 0x3F966CFD, 0x3F966CFE,
    0x3F966D00, 0xBF966D00, 0xBF966CFE, 0xBF966CFD, 0x3F19A26F, 0xBF311D27, 0xB56E094F, 0xC48986E5,
    0x3E93BB82, 0x3F623F97, 0xBE80A0DD, 0x358CF37D, 0x3E5A909C, 0xB3097F2A, 0xB575DA4F, 0x3FE8844B,
    0x37D171EB, 0xC7C70DC8, 0x35078664, 0xB34FFA00, 0x3F0491E4, 0xD287F908, 0xB738690D, 0x39D0C32E,
    0x611BFD0F, 0x38384C93, 0xB5D0D7BD, 0xB8DDBDA3, 0xB7F53720, 0xC394D507,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 32, 32, 32, 32, 32, 32, 1, 1, 32, 32, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = sinhf(x.v);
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
    printf("sinhf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
