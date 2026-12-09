// The wide functions take every directive of the narrow ones over wide characters: c, s and [ store
// the multibyte characters of what they read, as wcrtomb makes them, and with l the wide characters;
// a scan list holds any wide character, U+8000 and up too, and its ranges compare them as wchar_t.
// A surrogate stored as multibyte is an encoding error; U+FFFF, which is WEOF, ends the input. The
// floating conversions read wide characters too (C99 §7.24.2.2).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    char b[16];
    wchar_t w[8];
    int a = 0, n = 0;
    double d = 0;
    float x = 0;
    pd(swscanf(L"12 \xE9\x20AC x", L"%d %s %lc", &a, b, w)); pd(a); pb(b, 6); pu(w[0]); nl();
    memset(b, 7, 4); pd(swscanf(L"\x20AC", L"%c", b)); pb(b, 4); pd(swscanf(L"abcdef", L"%3lc%n", w, &n)); pd(n); pwn(w, 3); nl();
    pd(swscanf(L"\xE9\x20AC" L"a]", L"%l[^]]", w)); pwn(w, 4); pd(swscanf(L"\x150\x1FFz", L"%l[\x100-\x200]", w)); pwn(w, 3);
    pd(swscanf(L"\x9000\xA000\x7000", L"%l[\x8000-\xFFFE]%n", w, &n)); pd(n); pwn(w, 3); nl();
    errno = 0; pd(swscanf(L"a\xD800", L"%s", b)); pd(errno == EILSEQ); pd(swscanf(L"ab\xFFFF" L"cd", L"%ls%n", w, &n)); pd(n); pwn(w, 3);
    pd(swscanf(L"a\xFFFF" L"b", L"%lc%lc", w, w + 1));
    pd(swscanf(L"\x416", L"\x416%d", &a)); pd(swscanf(L"1.5 2.25", L"%lf %f", &d, &x)); pd(d == 1.5); pd(x == 2.25f); nl();
    return 0;
}
