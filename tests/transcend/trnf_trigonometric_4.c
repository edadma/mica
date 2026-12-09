#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3EFFFFFF, 0x3F000000,
    0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x3F3FFFFF, 0x3F400000, 0x3F400001, 0xBF400001,
    0xBF400000, 0xBF3FFFFF, 0x3F7FFFFE, 0x3F7FFFFF, 0x3F800000, 0xBF800000, 0xBF7FFFFF, 0xBF7FFFFE,
    0x3E7FFFFF, 0x3E800000, 0x3E800001, 0xBE800001, 0xBE800000, 0xBE7FFFFF, 0x3F0996D2, 0x3F048482,
    0x39998998, 0xBD3FE103, 0xB8D34247, 0xBAC9934D, 0x386F7A48, 0xBACF8E8A, 0x354AA2C2, 0x39E00217,
    0xB832D8A8, 0xB22B4660, 0xB52EBB81, 0xB4781965, 0xBAD7FFBD, 0x3841BD8C, 0x39810267, 0xBF6469E9,
    0xBA658604, 0xB3B36213, 0x322AF3B7, 0x385CD176, 0x3AEC9DA1, 0xB97A148C, 0xB577C62B, 0xB7A8F015,
};
static const unsigned long E[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3F060A91, 0x3F060A92,
    0x3F060A93, 0xBF060A93, 0xBF060A92, 0xBF060A91, 0x3F591A97, 0x3F591A99, 0x3F591A9A, 0xBF591A9A,
    0xBF591A99, 0xBF591A97, 0x3FC8FFDB, 0x3FC9048A, 0x3FC90FDB, 0xBFC90FDB, 0xBFC9048A, 0xBFC8FFDB,
    0x3E815F4E, 0x3E815F4E, 0x3E815F4F, 0xBE815F4F, 0xBE815F4E, 0xBE815F4E, 0x3F114265, 0x3F0B4A09,
    0x39998998, 0xBD3FF2FF, 0xB8D34247, 0xBAC99352, 0x386F7A48, 0xBACF8E90, 0x354AA2C2, 0x39E00217,
    0xB832D8A8, 0xB22B4660, 0xB52EBB81, 0xB4781965, 0xBAD7FFC3, 0x3841BD8C, 0x39810267, 0xBF8D17A5,
    0xBA658606, 0xB3B36213, 0x322AF3B7, 0x385CD176, 0x3AEC9DA9, 0xB97A148C, 0xB577C62B, 0xB7A8F015,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 1, 1, 1, 1, 1,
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
        r.v = asinf(x.v);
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
    printf("asinf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
