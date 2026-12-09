#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3FBFFFFF, 0x3FC00000, 0x3FC00001, 0x3F3FFFFF, 0x3F400000, 0x3F400001, 0x3F81FFFF, 0x3F820000,
    0x3F820001, 0x3F7BFFFF, 0x3F7C0000, 0x3F7C0001, 0x7FFFFF, 0x800000, 0x800001, 0x1FF,
    0x200, 0x201, 0x403FFFFF, 0x40400000, 0x40400001, 0x717FFFFF, 0x71800000, 0x71800001,
    0x3F860D6E, 0x58DE474B, 0x6D340B0F, 0x325561E7, 0x42FA668D, 0x26F60B35, 0x5735E537, 0x49C0A91B,
    0x535DBC26, 0x43D1FF7F, 0x29EB5299, 0x78890CA7, 0x1A085CB2, 0x2316A3B3, 0xE36E79, 0x62A8FC1C,
    0x2252E88C, 0x688DD20A, 0xB983A59, 0x37613B30, 0x5B4D70F2, 0x2E042646, 0x2C1B9BAA, 0xAC123A3,
    0x6C5DE4A8,
};
static const unsigned long E[] = {
    0x3F15C018, 0x3F15C01A, 0x3F15C01C, 0xBED47FCF, 0xBED47FCC, 0xBED47FC8, 0x3CB73C59, 0x3CB73CB4,
    0x3CB73D0F, 0xBCBA1FA3, 0xBCBA1F74, 0xBCBA1F45, 0xC2FC0000, 0xC2FC0000, 0xC2FC0000, 0xC30C00B9,
    0xC30C0000, 0xC30BFF48, 0x3FCAE00C, 0x3FCAE00D, 0x3FCAE00E, 0x42C80000, 0x42C80000, 0x42C80000,
    0x3D8881D5, 0x424B2F55, 0x42B6FC02, 0xC1D21A04, 0x40DEFAA1, 0xC2443A9A, 0x423E0722, 0x41A4B827,
    0x421F2BB8, 0x410B6D7F, 0xC22C7C6B, 0x42E43275, 0xC295D141, 0xC2630F68, 0xC2FA5767, 0x428CCD2F,
    0xC2691E3C, 0x42A44BBC, 0xC2CF7FF4, 0xC1817A57, 0x425EBAF7, 0xC20BD0DE, 0xC21ADF77, 0xC2D2D021,
    0x42B39663,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1,
    0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1,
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
        r.v = log2f(x.v);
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
    printf("log2f: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
