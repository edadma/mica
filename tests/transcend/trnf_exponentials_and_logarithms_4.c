#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3FBFFFFF, 0x3FC00000, 0x3FC00001, 0x3F3FFFFF, 0x3F400000, 0x3F400001, 0x3F820000, 0x3F820001,
    0x3F7BFFFF, 0x3F7C0000, 0x3F7C0001, 0x3FBDFFFF, 0x3FBE0000, 0x3FBE0001, 0x7FFFFF, 0x800000,
    0x800001, 0x1FF, 0x200, 0x201, 0x3FFFFFFF, 0x40000000, 0x40000001, 0x411FFFFF,
    0x41200000, 0x41200001, 0x3F73E802, 0xFB92F39, 0x1B2E04F4, 0x485896FB, 0x53F61C10, 0x60632073,
    0x33E8DB8, 0x370ADD37, 0x64695768, 0xEDDA646, 0x44D0B778, 0x4C230B5E, 0x26ABF52B, 0x4D3B894E,
    0x7924B1D0, 0x77009EF4, 0x6C68E7EB, 0x693EFE7B, 0x333B463C, 0x1733C3AD, 0x3C1ADADF, 0x5AE8CECC,
    0x716E9E01, 0xF2FA048, 0x1E340979,
};
static const unsigned long E[] = {
    0x3ECF991D, 0x3ECF991F, 0x3ECF9922, 0xBE934B13, 0xBE934B11, 0xBE934B0E, 0x3C7E0546, 0x3C7E05C4,
    0xBC8102D3, 0xBC8102B3, 0xBC810292, 0x3ECA3C9E, 0x3ECA3CA1, 0x3ECA3CA4, 0xC2AEAC50, 0xC2AEAC50,
    0xC2AEAC50, 0xC2C215CA, 0xC2C214CA, 0xC2C213CA, 0x3F317217, 0x3F317218, 0x3F31721A, 0x40135D8D,
    0x40135D8E, 0x40135D8E, 0xBD463825, 0xC284587A, 0xC2492BA1, 0x4144F39E, 0x41E3097E, 0x4236831E,
    0xC2A6F221, 0xC13B3B8B, 0x424CCD06, 0xC286C23B, 0x40ED7413, 0x418C90BC, 0xC20972D5, 0x4198C67C,
    0x429FED90, 0x4299E36B, 0x427927A2, 0x4267B9C8, 0xC18795C8, 0xC25F38A2, 0xC0952B98, 0x42181CCE,
    0x428A7D22, 0xC285D681, 0xC238661F,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1,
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
        r.v = logf(x.v);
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
    printf("logf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
