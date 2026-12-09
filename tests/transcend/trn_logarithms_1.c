#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FF0000000000001, 0x3FEFFFFFFFFFFFFF, 0x4005BF0A8B145769, 0x4024000000000000, 0x7E37E43C8800759C,
    0x1A56E1FC2F8F359, 0x3FE8000000000000, 0x3FF8000000000000, 0x3FF7FFFFFFFFFFFF, 0x3FFF1BB540A32696,
    0x7A431A45075BBD54, 0x54D05460A4E9FA01, 0x3FFDFE730FDC6715, 0x25409DD6D41EB06F, 0x3FE7D44E79A47BE1,
};
static const unsigned long long E[] = {
    0xFFF0000000000000, 0xFFF0000000000000, 0xC0874385446D71C3, 0x7FF8000000000000, 0xC086232BDD7ABCD2,
    0x7FF8000000000000, 0x0, 0x7FF8000000000000, 0xBFE62E42FEFA39EF, 0x7FF8000000000000,
    0x3FE62E42FEFA39EF, 0x7FF8000000000000, 0x40862E42FEFA39EF, 0x7FF8000000000000, 0x7FF0000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0xC034CB5ECF0A9650, 0x7FF8000000000000, 0x3CAFFFFFFFFFFFFF,
    0xBCA0000000000000, 0x3FF0000000000000, 0x40026BB1BBB55516, 0x4085963447F87FB5, 0xC085963447F87FB5,
    0xBFD269621134DB92, 0x3FD9F323ECBF984C, 0x3FD9F323ECBF9849, 0x3FE546BA76DF27B0, 0x4084371185D15C98,
    0x406CF10272FFE067, 0x3FE41BE876C8A31B, 0xC0727EF9FFEA9B67, 0xBFD2DE50B37B1F1F,
};
static const unsigned char K[] = {
    32, 32, 1, 16, 1, 16, 0, 16, 1, 16, 1, 16, 1, 16, 0, 16, 0, 1, 16, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = log(x.v);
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
    printf("log: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
