#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x327FFFFF, 0x32800000, 0x32800001, 0xB2800001, 0xB2800000, 0xB27FFFFF, 0x3EFFFFFF, 0x3F000000,
    0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x3C7FFFFF, 0x3C800000, 0xBC800001, 0xBC800000,
    0xBC7FFFFF, 0x4B7FFFFF, 0x4B800000, 0x4B800001, 0xCB800001, 0xCB800000, 0xCB7FFFFF, 0x7149F2C9,
    0x7149F2CA, 0x7149F2CB, 0xF149F2CB, 0xF149F2CA, 0xF149F2C9, 0xBF7FFFF0, 0xBF7FFFEF, 0xBF7FFFEE,
    0x3F7FFFEE, 0x3F7FFFEF, 0x3F7FFFF0, 0x3C804C78, 0xB300035B, 0x346937ED, 0xAD80B9B9, 0x346FC5D1,
    0xB6B2411A, 0x37DF859E, 0x3689BFF6, 0xBC0B95C0, 0x39C754BA, 0xB225CB63, 0x2DC1A8B3, 0x4587EA4F,
    0xB095F200, 0x460B36B4, 0xBE977B43, 0x2D830E4D, 0x4370E609, 0x389A3C8F, 0xB939951C, 0x4551CB6E,
    0xB7E057A3, 0xAEECB9FA, 0xB5B406FD, 0xAE48C856, 0xB8E7855A,
};
static const unsigned long E[] = {
    0x327FFFFF, 0x32800000, 0x32800001, 0xB2800001, 0xB2800000, 0xB27FFFFF, 0x3ECF991F, 0x3ECF991F,
    0x3ECF9921, 0xBF31721A, 0xBF317218, 0xBF317217, 0x3C7E0545, 0x3C7E0546, 0xBC8102B4, 0xBC8102B3,
    0xBC8102B2, 0x41851592, 0x41851592, 0x41851592, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0x428A27B5,
    0x428A27B5, 0x428A27B5, 0x7FC00000, 0x7FC00000, 0x7FC00000, 0xC15DCE9E, 0xC15CD64C, 0xC15BEC2D,
    0x3F31720F, 0x3F31720F, 0x3F317210, 0x3C7E9BDB, 0xB300035B, 0x346937EB, 0xAD80B9B9, 0x346FC5CF,
    0xB6B24139, 0x37DF84DB, 0x3689BFE3, 0xBC0C2ED7, 0x39C74B07, 0xB225CB63, 0x2DC1A8B3, 0x41060C47,
    0xB095F200, 0x41118524, 0xBEB3999C, 0x2D830E4D, 0x40AFA1F2, 0x389A3B1B, 0xB9399950, 0x4101E77D,
    0xB7E05868, 0xAEECB9FA, 0xB5B40705, 0xAE48C856, 0xB8E788A0,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 16, 16, 16, 1, 1, 1, 16, 16, 16, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = log1pf(x.v);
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
    printf("log1pf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
