#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long C[] = { 0x0, 0x80000000, 0x0, 0x80000000, 0x0, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0xBF000000, 0x40000000, 0xC0000000, 0x7F800000, 0xFF800000, 0x7F800000, 0xFF800000, 0x7FC00000, 0x30800000, 0xB0800000, 0x1, 0x7F7FFFFF };
static const unsigned long X[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x457FFFFF, 0x45800000,
    0x45800001, 0xC5800001, 0xC5800000, 0xC57FFFFF, 0x3F7FFFFF, 0x3F800000, 0x3F800001, 0xBF800001,
    0xBF800000, 0xBF7FFFFF, 0x7E967698, 0x7E967699, 0x7E96769A, 0xFE96769A, 0xFE967699, 0xFE967698,
    0x3EFFFFFF, 0x3F000000, 0x3F000001, 0xBF000001, 0xBF000000, 0xBEFFFFFF, 0x45802686, 0x4580F8E9,
    0x5E825460, 0x6BC2169E, 0x54909E5F, 0xE7614E0D, 0xE3358A83, 0x5F136A4E, 0xDB7B42DE, 0x38627EEC,
    0xFC042399, 0x3D0994F8, 0x5D94B699, 0x6E9E50D9, 0xB8F8756D, 0xECEF1CFB, 0x628D76CC, 0x5B081822,
    0x62CF14F0, 0x6FBC5F72, 0x49DC4027, 0x51D68C68, 0x32B4BB90, 0xC0D204BE, 0x6B2FA1F6, 0x5C926F83,
};
static const unsigned long E[] = {
    0x397FFFFF, 0x39800000, 0x39800001, 0xB9800001, 0xB9800000, 0xB97FFFFF, 0x41102CB3, 0x41102CB3,
    0x41102CB4, 0xC1102CB4, 0xC1102CB3, 0xC1102CB3, 0x3F61A1B2, 0x3F61A1B3, 0x3F61A1B4, 0xBF61A1B4,
    0xBF61A1B3, 0xBF61A1B2, 0x42B061FD, 0x42B061FD, 0x42B061FD, 0xC2B061FD, 0xC2B061FD, 0xC2B061FD,
    0x3EF66165, 0x3EF66165, 0x3EF66167, 0xBEF66167, 0xBEF66165, 0xBEF66165, 0x41103184, 0x41104BB3,
    0x422EBEC8, 0x42786CEF, 0x41EF6B50, 0xC260119D, 0xC2490632, 0x423202B5, 0xC21DF67B, 0x38627EEC,
    0xC2A9310A, 0x3D098E59, 0x4229BA56, 0x42841F83, 0xB8F8756D, 0xC27ECE22, 0x424540FD, 0x421B829F,
    0x4246C734, 0x42873E4B, 0x417194CB, 0x41D14DB9, 0x32B4BB90, 0xC02524A3, 0x427540D6, 0x42241EF7,
};
static const unsigned char K[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = asinhf(x.v);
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
    printf("asinhf: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
