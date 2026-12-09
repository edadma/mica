#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x32FFFFFF, 0x33000000, 0x33000001, 0x3D317217, 0x3D317218, 0x3D317219, 0xBD317219, 0xBD317218,
    0xBD317217, 0x3E051591, 0x3E051592, 0x3E051593, 0xBE051593, 0xBE051592, 0xBE051591, 0x42B1FFFF,
    0x42B20000, 0x42B20001, 0xC2B20001, 0xC2B20000, 0xC2B1FFFF, 0xC2D00001, 0xC2D00000, 0xC2CFFFFF,
    0x42CFFFFF, 0x42D00000, 0x42D00001, 0xC2AEAC51, 0xC2AEAC50, 0xC2AEAC4F, 0x42AEAC4F, 0x42AEAC50,
    0x42AEAC51, 0x3EFFFFFF, 0x3F000000, 0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x4055D566,
    0xBF50C9CD, 0xC2AF080B, 0x3391E590, 0xBECE4E7B, 0x3605B0D6, 0x3F4756D7, 0xC0E83F5A, 0x3BBF5585,
    0x40C76D00, 0x3EA08265, 0x3E53CDBD, 0xB3AC987D, 0x36FA7886, 0xBC30C0FC, 0xC0A126CD, 0x416D48B3,
    0x3DAB2F9A, 0x33E7EDB8, 0x422E1EA5, 0xBEF3496F, 0xBCFEFDA6, 0x326B302B, 0x40DDA0EB, 0xBB263225,
    0xC014FAE8, 0x345F9C78,
};
static const unsigned long E[] = {
    0x3F800000, 0x3F800000, 0x3F800000, 0x3F85AAC3, 0x3F85AAC3, 0x3F85AAC3, 0x3F75257D, 0x3F75257D,
    0x3F75257D, 0x3F91C3D3, 0x3F91C3D3, 0x3F91C3D4, 0x3F60CCDF, 0x3F60CCDF, 0x3F60CCDF, 0x7F800000,
    0x7F800000, 0x7F800000, 0x1840F0, 0x1840FC, 0x184108, 0x0, 0x0, 0x0,
    0x7F800000, 0x7F800000, 0x7F800000, 0x7FFFA6, 0x7FFFE6, 0x800026, 0x7E7FFFB4, 0x7E80001A,
    0x7E80005A, 0x3FD3094C, 0x3FD3094C, 0x3FD3094D, 0x3F1B4597, 0x3F1B4598, 0x3F1B4598, 0x41E20343,
    0x3EE28007, 0x6B0105, 0x3F800001, 0x3F2B1905, 0x3F800011, 0x400B6DB2, 0x3A38BBDB, 0x3F80BFE5,
    0x43FE6671, 0x3FAF2120, 0x3F9D699A, 0x3F7FFFFF, 0x3F80003F, 0x3F7D40C9, 0x3BD4FC23, 0x4A285FC5,
    0x3F8B28B4, 0x3F800001, 0x5EDEEC92, 0x3F1F2CF2, 0x3F78277F, 0x3F800000, 0x447E936D, 0x3F7F5A04,
    0x3DC7B29F, 0x3F800002,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 32,
    32, 32, 33, 33, 33, 33, 33, 33, 32, 32, 32, 33, 33, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 33, 1, 1, 1, 1, 1, 1,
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
        r.v = expf(x.v);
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
    printf("expf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
