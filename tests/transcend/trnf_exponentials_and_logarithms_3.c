#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x327FFFFF, 0x32800000, 0x32800001, 0xB2800001, 0xB2800000, 0xB27FFFFF, 0x3EB1719E, 0x3EB1719F,
    0x3EB171A0, 0xBEB171A0, 0xBEB1719F, 0xBEB1719E, 0xC18C0001, 0xC18C0000, 0xC18BFFFF, 0x418BFFFF,
    0x418C0000, 0x418C0001, 0x420BFFFF, 0x420C0000, 0x420C0001, 0xC20C0001, 0xC20C0000, 0xC20BFFFF,
    0xBF800001, 0xBF800000, 0xBF7FFFFF, 0x3F7FFFFF, 0x3F800000, 0x3F800001, 0x411FFFFF, 0x41200000,
    0x41200001, 0xC1200001, 0xC1200000, 0xC11FFFFF, 0x3EC79911, 0x3EC35471, 0x36DB8471, 0xBAC28332,
    0x3FA8330D, 0xB7A0ACF3, 0xB58EE7B1, 0xB98A9B82, 0x42F13576, 0x37DAEBCF, 0x3D247697, 0xB3290F1D,
    0xBF93A9B8, 0xBBB578C4, 0x36CA3BA2, 0x32E9E83F, 0xBC1167C9, 0x3824D983, 0xBF9B3390, 0x37799EBC,
    0xB6B9F25C, 0xC14B432A, 0x3AB6D721, 0xB412D429, 0x3F5F019A, 0x39DC130C,
};
static const unsigned long E[] = {
    0x327FFFFF, 0x32800000, 0x32800001, 0xB2800001, 0xB2800000, 0xB27FFFFF, 0x3ED41320, 0x3ED41322,
    0x3ED41323, 0xBE95F5C5, 0xBE95F5C4, 0xBE95F5C3, 0xBF800000, 0xBF800000, 0xBF800000, 0x4C17EB51,
    0x4C17EB64, 0x4C17EB77, 0x58B44EE4, 0x58B44F11, 0x58B44F3E, 0xBF800000, 0xBF800000, 0xBF800000,
    0xBF21D2A8, 0xBF21D2A7, 0xBF21D2A7, 0x3FDBF0A7, 0x3FDBF0A9, 0x3FDBF0AB, 0x46AC12E4, 0x46AC12EE,
    0x46AC12F9, 0xBF7FFD06, 0xBF7FFD06, 0xBF7FFD06, 0x3EF417CB, 0x3EEDD0F9, 0x36DB84A0, 0xBAC25E44,
    0x402E28DB, 0xB7A0AC8E, 0xB58EE7AC, 0xB98A96D1, 0x7F800000, 0x37DAEC8A, 0x3D27CF46, 0xB3290F1D,
    0xBF2F3BD0, 0xBBB4F85D, 0x36CA3BCA, 0x32E9E83F, 0xBC10C318, 0x3824DA57, 0xBF33DA5B, 0x37799F36,
    0xB6B9F23A, 0xBF7FFFCD, 0x3AB6F7CB, 0xB412D428, 0x3FB1DDCD, 0x39DC1EDF,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 32, 1, 1, 1,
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
        r.v = expm1f(x.v);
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
    printf("expm1f: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
