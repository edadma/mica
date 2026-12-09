#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x403B000000000000, 0xC03B000000000000, 0x4020000000000000, 0x7E37E43C8800759C, 0x1A56E1FC2F8F359,
    0x4008000000000000, 0x3F50624DD2F1A9FC, 0x4050000000000000, 0x10000000000000, 0x2,
    0x46349F673EC054CC, 0x4DFD7FBFB8AAF1F, 0x3257E601FE397C21, 0x4CA08A371BC7B390, 0x551A81EAAC2E12D2,
    0x610098C83B26AA95,
};
static const unsigned long long E[] = {
    0x0, 0x8000000000000000, 0x2990000000000000, 0xA990000000000000, 0x2AA428A2F98D728B,
    0xAAA428A2F98D728B, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE965FEA53D6E3D, 0xBFE965FEA53D6E3D,
    0x3FF428A2F98D728B, 0xBFF428A2F98D728B, 0x554428A2F98D728B, 0xD54428A2F98D728B, 0x7FF0000000000000,
    0xFFF0000000000000, 0x7FF8000000000000, 0x3F50000000000000, 0xBF50000000000000, 0x4008000000000000,
    0xC008000000000000, 0x4000000000000000, 0x54B249AD2594C37D, 0x2B2BFF2EE48E0530, 0x3FF7137449123EF6,
    0x3FB999999999999A, 0x4010000000000000, 0x2AA428A2F98D728B, 0x299428A2F98D728B, 0x4205F03AF6CAC0A8,
    0x2C3FF2A3C0A237D1, 0x3B670B1CA9948E14, 0x4429AE524FDBB0A6, 0x46FE0D98FF749624, 0x4AF46804FAAED353,
};
static const unsigned char K[] = {
    0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
    1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1,
};

static unsigned long long key(unsigned long long b) { return b & 0x8000000000000000 ? 0x8000000000000000 - (b & 0x7FFFFFFFFFFFFFFF) : 0x8000000000000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { double v; unsigned long long b; } x, y, r;
        int en;
        x.b = i < 19 ? C[i] : X[i - 19];
        y.b = 0;
        errno = 0;
        r.v = cbrt(x.v);
        en = errno == ERANGE ? 2 : errno == EDOM ? 1 : 0;
        if (r.v != r.v && (E[i] & 0x7FF0000000000000) == 0x7FF0000000000000 && (E[i] & 0x7FFFFFFFFFFFFFFF) != 0x7FF0000000000000)
            d = 0;
        else
            d = key(r.b) > key(E[i]) ? key(r.b) - key(E[i]) : key(E[i]) - key(r.b);
        if (d > (unsigned)(K[i] & 15) || en != K[i] >> 4) {
            bad++;
            printf("fail %u %llx %d\n", i, (unsigned long long)r.b, en);
        }
        if (d > worst) worst = d;
    }
    printf("cbrt: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
