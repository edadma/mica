#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3EFFFFFF, 0x3F000000, 0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x3F3FFFFF, 0x3F400000,
    0x3F400001, 0xBF400001, 0xBF400000, 0xBF3FFFFF, 0x3F7FFFFE, 0x3F7FFFFF, 0x3F800000, 0xBF800000,
    0xBF7FFFFF, 0xBF7FFFFE, 0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF,
    0x3F176AE0, 0x3F0C88ED, 0xB8C8CF32, 0xB3F655E2, 0x39453F9A, 0x3B2657CB, 0xB3A44B31, 0xBB095678,
    0xBD479386, 0x3EBED37D, 0x38779D93, 0x37F5E796, 0xBBA5DF79, 0xBF003480, 0xBC41C49D, 0x333EACA2,
    0x3C8BFE63, 0xBF353535, 0xB96B2AF9, 0x3C8B7719, 0xB874A1B1, 0xBA686936, 0xBDB143B4, 0xB3F04F90,
    0x3F782C25, 0xB2C60854,
};
static const unsigned long E[] = {
    0x3F860A92, 0x3F860A92, 0x3F860A91, 0x40060A92, 0x40060A92, 0x40060A92, 0x3F39051E, 0x3F39051D,
    0x3F39051B, 0x401ACE94, 0x401ACE93, 0x401ACE93, 0x3A000000, 0x39B504F3, 0x0, 0x40490FDB,
    0x40490A32, 0x404907DB, 0x3FC907DB, 0x3FC907DB, 0x3FC907DB, 0x3FC917DB, 0x3FC917DB, 0x3FC917DB,
    0x3F701ADF, 0x3F7D5B1F, 0x3FC912FE, 0x3FC90FDC, 0x3FC909B1, 0x3FC8BCAF, 0x3FC90FDB, 0x3FC95486,
    0x3FCF4D19, 0x3F982CF1, 0x3FC90DEB, 0x3FC90EE5, 0x3FC9B5BA, 0x400619BB, 0x3FCA9366, 0x3FC90FDA,
    0x3FC6DFDA, 0x4016DCF6, 0x3FC91734, 0x3FC6E1F7, 0x3FC911C4, 0x3FC92CE8, 0x3FD427A4, 0x3FC90FDC,
    0x3E7DE02A, 0x3FC90FDB,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1,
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
        r.v = acosf(x.v);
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
    printf("acosf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
