#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x3F7FFFFF, 0x3F3130CE, 0x3D838B45, 0xBE7FB350, 0xBF13651A, 0x3E39B228, 0xBE97ACB5,
};
static const unsigned long E[] = {
    0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x7F800000, 0xFF800000,
    0x3F0C9F54, 0xBF0C9F54, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x7FC00000,
    0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7FC00000, 0x410AA123, 0x3F5A2176, 0x3D83B9B2,
    0xBE829C92, 0xBF27F61A, 0x3E3BC5CB, 0xBE9C5C61,
};
static const unsigned char K[] = {
    0, 0, 0, 0, 0, 0, 32, 32, 1, 1, 16, 16, 16, 16, 16, 16, 0, 1, 1, 33, 16, 1, 1, 1,
    1, 1, 1, 1,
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
        r.v = atanhf(x.v);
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
    printf("atanhf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
