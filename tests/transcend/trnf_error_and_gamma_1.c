#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0xD7FFFFF, 0xD800000, 0xD800001, 0x8D800001, 0x8D800000, 0x8D7FFFFF, 0x3EFFFFFF, 0x3F000000,
    0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x407FFFFF, 0x40800000, 0x40800001, 0xC0800001,
    0xC0800000, 0xC07FFFFF, 0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF,
    0x3F7FFFFF, 0x3F800000, 0x3F800001, 0xBF800001, 0xBF800000, 0xBF7FFFFF, 0x3FFFFFFF, 0x40000000,
    0x40000001, 0xC0000001, 0xC0000000, 0xBFFFFFFF, 0x3B628041, 0xBBE24469, 0xB656439D, 0xB346793A,
    0x32254900, 0x231E20E3, 0x3A69BF0A, 0x216BC3EA, 0x21520121, 0x2414DD93, 0xB14B7D2F, 0xA08427EE,
    0xB388A5A1, 0xA1671068, 0xA391F1CA, 0x1F23DE58, 0xA70F7FD7, 0x3D93A06E, 0x26924EE8, 0x270E1A20,
    0x2C714749, 0xA7721FE8, 0xAFBF2B03, 0xAC64490D, 0xA68FE9B2, 0xA532ED2A,
};
static const unsigned long E[] = {
    0xD906EBA, 0xD906EBB, 0xD906EBC, 0x8D906EBC, 0x8D906EBB, 0x8D906EBA, 0x3F053F7A, 0x3F053F7B,
    0x3F053F7C, 0xBF053F7C, 0xBF053F7B, 0xBF053F7A, 0x3F800000, 0x3F800000, 0x3F800000, 0xBF800000,
    0xBF800000, 0xBF800000, 0x39906EBA, 0x39906EBA, 0x39906EBB, 0xB9906EBB, 0xB9906EBA, 0xB9906EBA,
    0x3F57BB3D, 0x3F57BB3D, 0x3F57BB3E, 0xBF57BB3E, 0xBF57BB3D, 0xBF57BB3D, 0x3F7ECD71, 0x3F7ECD71,
    0x3F7ECD71, 0xBF7ECD71, 0xBF7ECD71, 0xBF7ECD71, 0x3B7F93F7, 0xBBFF4FA9, 0xB671C56B, 0xB35FF413,
    0x323A811C, 0x23326DCA, 0x3A83E08E, 0x2185042E, 0x216CF6F0, 0x2427FA0D, 0xB1659CDD, 0xA0951F3F,
    0xB39A308B, 0xA1825D2C, 0xA3A4AE44, 0x1F38E7E5, 0xA721EBF5, 0x3DA64A72, 0x26A51756, 0x27205852,
    0x2C882075, 0xA7889AAD, 0xAFD7B5C3, 0xAC80CBD5, 0xA6A26367, 0xA549E598,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = erff(x.v);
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
    printf("erff: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
