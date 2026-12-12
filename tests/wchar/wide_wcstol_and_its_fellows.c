// `wcstol` and its fellows read strtol's subject sequence from a wide string: every base from 2 to 36,
// 0 taking it from the prefix; a base outside them, or no digits, reads nothing; out of range ERANGE
// with the type's limit, long's and unsigned long's taken from limits.h. A wide character past the basic character set is in no class, even one whose
// low byte is a digit, a space or an x (U+0131, U+0120, U+0178) or that is negative as an int
// (U+FF11) (C99 §7.24.4.1.2, §7.8.2.4).
#include "test.h"
#include "wchar_prelude.h"
#include <inttypes.h>
static void wl(const wchar_t *s, int base) { wchar_t *e; long v; errno = 0; v = wcstol(s, &e, base); printf("%ld %d %d ", v, (int)(e - s), errno == ERANGE); }
static void wul(const wchar_t *s, int base) { wchar_t *e; unsigned long v; errno = 0; v = wcstoul(s, &e, base); printf("%lu %d %d ", v, (int)(e - s), errno == ERANGE); }
static void wll(const wchar_t *s, int base) { wchar_t *e; long long v; errno = 0; v = wcstoll(s, &e, base); printf("%lld %d %d ", v, (int)(e - s), errno == ERANGE); }
static void wull(const wchar_t *s, int base) { wchar_t *e; unsigned long long v; errno = 0; v = wcstoull(s, &e, base); printf("%llu %d %d ", v, (int)(e - s), errno == ERANGE); }
// wcstol's answer, or with uns wcstoul's, for a subject written from limits.h's values, so that the
// line holds whatever long's width: format with magnitude, bump added to its last digit (LONG_MAX ends
// in 7 and ULONG_MAX in 5). It prints: the answer is want, the whole subject was read, ERANGE.
static void lim(const char *format, unsigned long magnitude, int bump, int uns, unsigned long want) {
    char b[48]; wchar_t w[48], *e; unsigned long v; int i, n = sprintf(b, format, magnitude);
    b[n - 1] += bump;
    for (i = 0; i <= n; i++) w[i] = (wchar_t)b[i];
    errno = 0; v = uns ? wcstoul(w, &e, 0) : (unsigned long)wcstol(w, &e, 0);
    printf("%d %d %d ", v == want, (int)(e - w) == n, errno == ERANGE);
}
int main(void) {
    int b, bad = 0;
    wchar_t *e;
    static const wchar_t im[] = L"-42", um[] = L"0777";
    intmax_t imax;
    uintmax_t umax;
    wl(L"  -123xyz", 10); wl(L"0x1F", 0); wl(L"0x1F", 16); wl(L"0x", 16); wl(L"017", 0); wl(L"z", 36); wl(L"101", 2); nl();
    wl(L"12", 1); wl(L"7", 37); wl(L"+", 10); wl(L"\t\n 42", 0); wl(L"0X10", 0); nl();
    for (b = 2; b <= 36; b++)
        if (wcstol(L"10", NULL, b) != b || wcstol(L"-11", NULL, b) != -(b + 1))
            bad++;
    pd(bad); printf("%ld %ld ", wcstol(L"zz", NULL, 36), wcstol(L"Zz", NULL, 36)); pd((int16_t)wcstol(L"19", NULL, 9)); pd((int16_t)wcstol(L"9", NULL, 9)); nl();
    lim("%lu", LONG_MAX, 0, 0, LONG_MAX); lim("%lu", LONG_MAX, 1, 0, LONG_MAX); lim("-%lu", LONG_MAX, 1, 0, (unsigned long)LONG_MIN);
    lim("-%lu", LONG_MAX, 2, 0, (unsigned long)LONG_MIN); lim("%lu0", ULONG_MAX, 0, 0, LONG_MAX); printf("|"); nl();
    lim("%lu", ULONG_MAX, 0, 1, ULONG_MAX); lim("%lu", ULONG_MAX, 1, 1, ULONG_MAX); lim("-%lu", 1, 0, 1, ULONG_MAX); wul(L"-0", 10); lim("0x%lx", ULONG_MAX, 0, 1, ULONG_MAX); printf("|"); nl();
    wll(L"9223372036854775807", 10); wll(L"9223372036854775808", 10); wll(L"-9223372036854775808", 10); wll(L"-9223372036854775809", 10); nl();
    wull(L"18446744073709551615", 10); wull(L"18446744073709551616", 10); wull(L"0xFFFFFFFFFFFFFFFF", 0); wull(L"-1", 10); nl();
    imax = wcstoimax(im, &e, 0); printf("%lld %d ", (long long)imax, (int)(e - im));
    umax = wcstoumax(um, &e, 0); printf("%llu %d ", (unsigned long long)umax, (int)(e - um));
    errno = 0; imax = wcstoimax(L"9223372036854775808", NULL, 10); printf("%lld %d ", (long long)imax, errno == ERANGE);
    errno = 0; umax = wcstoumax(L"18446744073709551616", NULL, 10); printf("%llu %d ", (unsigned long long)umax, errno == ERANGE); nl();
    wl(L"12٣", 10); wl(L"1٣", 16); wl(L"5ı", 10); wl(L"Ġ7", 10); wl(L"0Ÿ1", 16); wl(L"１", 10); wl(L"-ı", 10); wl(L"1０", 10); nl();
    return 0;
}
