#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3FBFFFFF, 0x3FC00000, 0x3FC00001, 0x3F3FFFFF, 0x3F400000, 0x3F400001, 0x3F81FFFF, 0x3F820000,
    0x3F820001, 0x3F7BFFFF, 0x3F7C0000, 0x3F7C0001, 0x7FFFFF, 0x800000, 0x800001, 0x411FFFFF,
    0x41200000, 0x41200001, 0x4479FFFF, 0x447A0000, 0x447A0001, 0x3A83126E, 0x3A83126F, 0x3A831270,
    0x3F7BDCDA, 0x7E847757, 0x3A3FC80C, 0x1762D39C, 0x6E0000A8, 0x345113A3, 0x49E27952, 0x51355798,
    0x5C72ABDE, 0x6DE413E8, 0x9560D79, 0x59A12DDB, 0x26E12176, 0xD45BF34, 0x2F34387B, 0x6744E72,
    0x9118C48, 0x33A0CEFD, 0x3EC60677, 0x6C7742CC, 0x710EAFAB, 0x415EAD00, 0x6455BE79, 0x5BFD3CD9,
    0x511DBDCE,
};
static const unsigned long E[] = {
    0x3E345142, 0x3E345144, 0x3E345147, 0xBDFFDFE6, 0xBDFFDFE1, 0xBDFFDFDD, 0x3BDCA348, 0x3BDCA3B5,
    0x3BDCA423, 0xBBE01D79, 0xBBE01D40, 0xBBE01D08, 0xC217B818, 0xC217B818, 0xC217B818, 0x3F7FFFFF,
    0x3F800000, 0x3F800000, 0x40400000, 0x40400000, 0x40400000, 0xC0400000, 0xC0400000, 0xC0400000,
    0xBBE7DEB2, 0x4217C759, 0xC048AFDB, 0xC1C1145E, 0x41DFF765, 0xC0D6BD30, 0x40C896CD, 0x412AFF57,
    0x418B7DFD, 0x41DF90A8, 0xC2025B18, 0x417C0EFC, 0xC16CE681, 0xC1F1B896, 0xC11C90FB, 0xC20959D4,
    0xC20306A1, 0xC0E40516, 0xBED339AC, 0x41D89EF5, 0x41EECB0B, 0x3F925FF2, 0x41B1953F, 0x41893B63,
    0x412A0750,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = log10f(x.v);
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
    printf("log10f: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
