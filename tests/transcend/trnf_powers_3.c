#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x40400000, 0x40A00000, 0x61821AB1, 0x1CC00000, 0x41A00000, 0x3F800000, 0x3F800000, 0x21000000,
    0x22000000, 0x7F7FC99E, 0x200, 0x7F348E52, 0xB7A09B79, 0xCA5D3605, 0x34E5CD70, 0xBE9AB88F,
    0x5059F25F, 0x3FA39E3E, 0xBEEC6CBC, 0xB8F92865, 0x39188BAC, 0x394BA51B, 0xCCEF4562, 0xC722A460,
    0xB5F2275C, 0x4692C1E2, 0x4C4AF408, 0x3F985C3B, 0xC7CF4168, 0x3C9C0BED, 0xBCA3FC24, 0xCB71455F,
    0xB4C6EC7A, 0xB9A72A6A, 0xC05F872D, 0xC23F55F7,
};
static const unsigned long Y[] = {
    0x40800000, 0x41400000, 0x61AD78EC, 0x1D800000, 0x41A80000, 0x30800000, 0x30000000, 0x21000000,
    0x21800000, 0x7F7FC99E, 0x200, 0x7F348E52, 0x36E8AE70, 0x489E0536, 0x4E6F163B, 0xC8CA5013,
    0xB979E91F, 0x502701BB, 0x41CB095C, 0xC31C0E8D, 0xBAB7694B, 0x3867D218, 0x40839BF1, 0x42548FF4,
    0xC66771E4, 0x415828CD, 0x36087841, 0xC482AFBD, 0x3A937ED6, 0xBC70AD09, 0xCEB11E82, 0x3886C199,
    0x41C4FBC9, 0xB61C52BB, 0xB521E2EE, 0x4CC4227C,
};
static const unsigned long E[] = {
    0x40A00000, 0x41500000, 0x61D8D727, 0x1D88B43D, 0x41E80000, 0x3F800000, 0x3F800000, 0x213504F3,
    0x220F1BBD, 0x7F800000, 0x2D4, 0x7F7F583B, 0x37AAD131, 0x4A5E1755, 0x4E6F163B, 0x48CA5013,
    0x5059F25F, 0x502701BB, 0x41CB11F6, 0x431C0E8D, 0x3AB8665C, 0x3953BB2A, 0x4CEF4562, 0x4722A469,
    0x466771E4, 0x4692C1E4, 0x4C4AF408, 0x4482AFC3, 0x47CF4168, 0x3CC50EC9, 0x4EB11E82, 0x4B71455F,
    0x41C4FBC9, 0x39A72B8E, 0x405F872D, 0x4CC4227C,
};
static const unsigned char K[] = {
    0, 0, 0, 1, 0, 0, 0, 1, 1, 32, 33, 1, 1, 1, 0, 1,
    0, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0,
    1, 1, 1, 1,
};

static unsigned long key(unsigned long b) { return b & 0x80000000 ? 0x80000000 - (b & 0x7FFFFFFF) : 0x80000000 + b; }
int main(void) {
    unsigned i, n = sizeof E / sizeof E[0], bad = 0;
    unsigned long worst = 0, d;
    for (i = 0; i < n; i++) {
        union { float v; unsigned long b; } x, y, r;
        int en;
        x.b = i < 0 ? C[i] : X[i - 0];
        y.b = Y[i];
        errno = 0;
        r.v = hypotf(x.v, y.v);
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
    printf("hypotf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
