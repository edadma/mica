#include <stdio.h>
#include <math.h>
#include <errno.h>
static const unsigned long long C[] = { 0x0, 0x8000000000000000, 0x1, 0x8000000000000001, 0x10000000000000, 0x8010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x4000000000000000, 0xC000000000000000, 0x7FEFFFFFFFFFFFFF, 0xFFEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000000, 0x3E10000000000000, 0xBE10000000000000 };
static const unsigned long long X[] = {
    0x3FF0000000000000, 0xBFF0000000000000, 0x3FE0000000000000, 0xBFE0000000000000, 0x3FE0000000000001,
    0xBFE0000000000001, 0x3FEFFFFFFFFFFFFF, 0xBFEFFFFFFFFFFFFF, 0x3FF0000000000001, 0x3C60000000000000,
    0x3C50000000000000, 0x3FE444B8ABC3CCB0, 0xBFE487267FA01F1A, 0x3FE82A2B9107B44C, 0x3FD565BBD540118C,
    0x3FE66270A8F7D072, 0xBFB4B59F07FF19A0,
};
static const unsigned long long E[] = {
    0x3FF921FB54442D18, 0x3FF921FB54442D18, 0x3FF921FB54442D18, 0x3FF921FB54442D18, 0x3FF921FB54442D18,
    0x3FF921FB54442D18, 0x0, 0x400921FB54442D18, 0x3FF0C152382D7366, 0x4000C152382D7366,
    0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000, 0x7FF8000000000000,
    0x7FF8000000000000, 0x7FF8000000000000, 0x3FF921FB54042D18, 0x3FF921FB54842D18, 0x0,
    0x400921FB54442D18, 0x3FF0C152382D7366, 0x4000C152382D7366, 0x3FF0C152382D7365, 0x4000C152382D7366,
    0x3E50000000000000, 0x400921FB52442D18, 0x7FF8000000000000, 0x3FF921FB54442D18, 0x3FF921FB54442D18,
    0x3FEC50DE5221D055, 0x40022351A2DB5489, 0x3FE6E099627F2933, 0x3FF3ADA8FF565819, 0x3FE979734C02E741,
    0x3FFA6DB20FDF6EC4,
};
static const unsigned char K[] = {
    0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 16, 16, 16, 16, 16, 16, 0, 1, 1, 0, 1, 1, 1, 1,
    1, 1, 1, 16, 1, 1, 1, 1, 1, 1, 1, 1,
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
        r.v = acos(x.v);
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
    printf("acos: %u vectors, %u failed, max %llu ulp\n", n, bad, (unsigned long long)worst);
    return 0;
}
