// The length modifiers store the value in their type, its low bytes only — the bytes beside it are
// untouched — so a value outside the type is cut to it (C99 leaves it undefined): `%hhd` of 300 is
// 44, of -129 127, and `%d` of 40000 is -25536 beside a 16-bit `int`.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    signed char hh[3] = { 7, 7, 7 }, h2 = 0;
    unsigned char uhh = 0;
    short h[3] = { 7, 7, 7 };
    int i = 0;
    long l = 0;
    long long ll = 0;
    unsigned long long ull = 0;
    intmax_t j = 0;
    size_t z = 0;
    ptrdiff_t t = 0;
    pd(sscanf("300 -129 255 70000", "%hhd %hhd %hhu %hd", &hh[1], &h2, &uhh, &h[1])); pd(hh[0]); pd(hh[1]); pd(hh[2]); pd(h2); pu(uhh);
    pd(h[0]); pd(h[1]); pd(h[2]); nl();
    pd(sscanf("-2147483648 -9223372036854775808 18446744073709551615 -5 65535 -32768", "%ld %lld %llu %jd %zu %td", &l, &ll, &ull, &j, &z, &t));
    printf("%ld %lld %llu %lld ", l, ll, ull, j); pu(z); pd(t); nl();
    pd(sscanf("40000 4294967295 -1", "%d %lu %lx", &i, &l, &l)); printf("%ld %ld\n", (long)i, l);
    return 0;
}
