#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3F7FFFFF, 0x3F800000, 0x3F800001, 0x3F800002, 0x457FFFFF, 0x45800000, 0x45800001, 0x7F7FC99D,
    0x7F7FC99E, 0x7F7FC99F, 0x3FFFFFFF, 0x40000000, 0x40000001, 0x3FBFFFFF, 0x3FC00000, 0x3FC00001,
    0x3F8007DB, 0x45835C5A, 0x5C46A9AD, 0x7F7051B2, 0x47C586A3, 0x42C9B355, 0x511EE64E, 0x5B0442C3,
    0x689F2F7D, 0x68A3E150, 0x6387D348, 0x77EE1F92, 0x5D814196, 0x71135039, 0x77043BB6, 0x7C748643,
    0x72139872, 0x5940D4FE, 0x79046C7B, 0x48784B8C, 0x51F40927, 0x63193103, 0x56FB926D, 0x444051B1,
    0x636E970D, 0x7920A408,
};
static const unsigned long E[] = {
    0x7FC00000, 0x0, 0x3A000000, 0x3A3504F3, 0x41102CB3, 0x41102CB3, 0x41102CB4, 0x42B2D48F,
    0x42B2D48F, 0x42B2D48F, 0x3FA89213, 0x3FA89214, 0x3FA89215, 0x3F766164, 0x3F766165, 0x3F766167,
    0x3CB35F84, 0x411096DB, 0x42229187, 0x42B2B49F, 0x41437A3B, 0x40A9D0F9, 0x41C95B38, 0x421B655D,
    0x4266FF3D, 0x42671D00, 0x424AA2E7, 0x429DE48D, 0x42292ABF, 0x428AE917, 0x429B547E, 0x42AA6C28,
    0x428DAFDA, 0x4211D053, 0x42A0E0CB, 0x41523A51, 0x41D25577, 0x42485853, 0x420503B4, 0x40EAD5CA,
    0x424A1E04, 0x42A143B1,
};
static const unsigned char K[] = {
    16, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = acoshf(x.v);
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
    printf("acoshf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
