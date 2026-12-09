#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3E71C432, 0x3E71C433,
    0x3E71C434, 0xBE71C434, 0xBE71C433, 0xBE71C432, 0x3F38B438, 0x3F38B439, 0x3F38B43A, 0xBF38B43A,
    0xBF38B439, 0xBF38B438, 0x3FB1205B, 0x3FB1205C, 0x3FB1205D, 0xBFB1205D, 0xBFB1205C, 0xBFB1205B,
    0x408747AD, 0x408747AE, 0x408747AF, 0xC08747AF, 0xC08747AE, 0xC08747AD, 0x4C7FFFFF, 0x4C800000,
    0x4C800001, 0xCC800001, 0xCC800000, 0xCC7FFFFF, 0x501502F8, 0x501502F9, 0x501502FA, 0xD01502FA,
    0xD01502F9, 0xD01502F8, 0x3E73DCC4, 0x3E736693, 0x3F0B9480, 0xBAFDAA64, 0x482950F4, 0x45B1CBD9,
    0x43D242AD, 0xC68B2082, 0x3DFADB85, 0xCB022CF3, 0xBEED5FB1, 0xC1E74409, 0xC89E56E6, 0xC21FEC40,
    0xBFA7837B, 0x326B9FA8, 0x3F367653, 0x3A92640C, 0xB7101BC3, 0xB5A9F0CB, 0xBD2767F3, 0xB6FD1AFC,
    0xB98B0139, 0xBBABA69C, 0xCE961A4F, 0xB4BCD911,
};
static const unsigned long E[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x3E6D6B2B, 0x3E6D6B2C,
    0x3E6D6B2D, 0xBE6D6B2D, 0xBE6D6B2C, 0xBE6D6B2B, 0x3F2000AB, 0x3F2000AB, 0x3F2000AC, 0xBF2000AC,
    0xBF2000AB, 0xBF2000AB, 0x3F71ED98, 0x3F71ED99, 0x3F71ED99, 0xBF71ED99, 0xBF71ED99, 0xBF71ED98,
    0x3FAB549A, 0x3FAB549A, 0x3FAB549B, 0xBFAB549B, 0xBFAB549A, 0xBFAB549A, 0x3FC90FDB, 0x3FC90FDB,
    0x3FC90FDB, 0xBFC90FDB, 0xBFC90FDB, 0xBFC90FDB, 0x3FC90FDB, 0x3FC90FDB, 0x3FC90FDB, 0xBFC90FDB,
    0xBFC90FDB, 0xBFC90FDB, 0x3E6F672D, 0x3E6EF751, 0x3EFF9429, 0xBAFDAA4F, 0x3FC90FAA, 0x3FC90A18,
    0x3FC8C1EF, 0xBFC90E04, 0x3DF99D35, 0xBFC90FDA, 0xBEDE455E, 0xBFC4A2CA, 0xBFC90FC1, 0xBFC5DC6E,
    0xBF6B171B, 0x326B9FA8, 0x3F1E85AD, 0x3A926408, 0xB7101BC3, 0xB5A9F0CB, 0xBD27501C, 0xB6FD1AFC,
    0xB98B0139, 0xBBABA635, 0xBFC90FDB, 0xB4BCD911,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1,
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
        r.v = atanf(x.v);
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
    printf("atanf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
