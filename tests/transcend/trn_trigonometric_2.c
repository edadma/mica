#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x7E967699, 0x40490FDB, 0x3FC90FDB, 0x41C90FDB, 0x3F27C460, 0x4115191B, 0xBF2A6EBA, 0x7513DF48,
    0x404B74CA, 0xC0FB4B12,
};
static const unsigned long E[] = {
    0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F576AA4, 0xBF576AA4,
    0x3EF57744, 0xBEF57744, 0x3F68C7B7, 0xBF68C7B7, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000,
    0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0xBF0599B3, 0x3F7D39E2, 0xB3BBBD2E, 0x3F800000,
    0x353BBD2E, 0x3F1C038A, 0x3DD8FC09, 0xBF1E1E5C, 0xBEF196C8, 0xBD1932B1, 0xBF7FFFF6,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 16, 16, 16, 16, 0, 1, 1, 33, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1,
};

static unsigned long key(unsigned long b) { return b & 0x80000000 ? 0x80000000 - (b & 0x7FFFFFFF) : 0x80000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { float v; unsigned long b; } x, y, r;
        int en;
        x.b = i < 21 ? C[i] : X[i - 21];
        y.b = 0;
        errno = 0;
        r.v = sinf(x.v);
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
    printf("sinf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
