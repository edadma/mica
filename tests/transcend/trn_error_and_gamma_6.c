#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x7C44AF8E, 0x7C456867, 0xBF715FF8, 0xC07BBF22, 0x472A7129, 0x41176CAA, 0x4786B391, 0xC0E503A0,
};
static const unsigned long E[] = {
    0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000, 0x0, 0x7F800000,
    0x3F128682, 0x3FA1FC4D, 0x0, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000,
    0x7FC00000, 0x41A65AF6, 0x41A65AF6, 0x42CE8ED0, 0x7F800000, 0x7F800000, 0x7F800000, 0x4039047F,
    0xBEB852C0, 0x48CE4F0F, 0x4139C400, 0x492AC19A, 0xC0DE598E,
};
static const unsigned char K[] = {
    32, 32, 32, 32, 32, 32, 0, 32, 1, 1, 0, 32, 0, 0, 0, 0, 0, 1, 1, 1, 32, 32, 32, 1,
    1, 1, 1, 1, 1,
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
        r.v = lgammaf(x.v);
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
    printf("lgammaf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
