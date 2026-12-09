// Copying, joining, comparing and searching wide strings and arrays; a comparison orders wchar_t values
// as unsigned, so 0xFFFF is above every other, and `wcscoll` and `wcsxfrm` are `wcscmp`'s order and the
// string itself, the "C" locale's (C99 §7.24.4).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t a[16], b[16];
    static const wchar_t m1[] = { 1, 0xFFFF, 0 }, m2[] = { 1, 2, 0 }, z1[] = { 0, 5 }, z2[] = { 0, 6 };
    static const wchar_t s[] = L"abcabc", f[] = L"a\xffff" L"b", t[] = L"abcde", u[] = L"ababc", x[] = L"\xffff\x1";
    static const wchar_t m[] = { 'a', 0, 'b', 0xFFFF };
    wchar_t v[5] = { 1, 2, 3, 4, 5 };
    pd(wcscpy(a, L"abc") == a); pz(wcslen(a)); pd(wcscat(a, L"de") == a); pw(a); pd(wcsncat(a, L"xyz", 2) == a); pw(a); pz(wcslen(L"")); nl();
    wmemset(b, 0xAAAA, 16); pd(wcsncpy(b, L"hi", 5) == b); pwn(b, 6); wmemset(b, 0xAAAA, 16); wcsncpy(b, L"hello", 3); pwn(b, 4); nl();
    sg(wcscmp(L"abc", L"abd")); sg(wcscmp(L"b", L"abc")); sg(wcscmp(L"abc", L"abc")); sg(wcscmp(L"\xffff", L"a")); sg(wcscmp(L"ab", L"abc"));
    sg(wcsncmp(L"abcx", L"abcy", 3)); sg(wcsncmp(L"abcx", L"abcy", 4)); sg(wcsncmp(L"a", L"b", 0)); sg(wcsncmp(L"\xffff", L"\x1", 1));
    sg(wcsncmp(L"ab", L"ab", 9)); sg(wcscoll(L"\xffff", L"a")); sg(wcscoll(L"a", L"b")); sg(wcscoll(L"q", L"q")); nl();
    pz(wcsxfrm(b, L"xyz", 4)); pw(b); pz(wcsxfrm(NULL, L"xyz", 0)); wmemset(b, 0xAAAA, 4); pz(wcsxfrm(b, L"xyz", 3)); pu(b[0]); nl();
    sg(wmemcmp(m1, m2, 3)); sg(wmemcmp(m2, m1, 3)); sg(wmemcmp(m1, m2, 1)); sg(wmemcmp(m1, m2, 0)); sg(wmemcmp(z1, z2, 2)); nl();
    wp(wcschr(s, 'c'), s); wp(wcschr(s, 0), s); wp(wcschr(s, 'z'), s); wp(wcschr(f, 0xFFFF), f);
    wp(wcsrchr(s, 'c'), s); wp(wcsrchr(s, 0), s); wp(wcsrchr(s, 'z'), s); wp(wcsrchr(f, 0xFFFF), f); nl();
    pz(wcsspn(L"aabbc", L"ab")); pz(wcsspn(L"x", L"")); pz(wcsspn(L"ab", L"ba")); pz(wcscspn(L"abcde", L"dc")); pz(wcscspn(L"abc", L""));
    pz(wcscspn(x, L"\x1")); wp(wcspbrk(t, L"ed"), t); wp(wcspbrk(t, L"xyz"), t); wp(wcsstr(u, L"abc"), u); wp(wcsstr(u, L""), u);
    wp(wcsstr(L"ab", L"abc"), u); wp(wcsstr(x, L"\x1"), x); nl();
    wp(wmemchr(m, 0xFFFF, 4), m); wp(wmemchr(m, 'b', 4), m); wp(wmemchr(m, 'b', 2), m); wp(wmemchr(m, 'a', 0), m); wp(wmemchr(m, 0, 4), m); nl();
    wmemset(b, 0xAAAA, 8); pd(wmemset(b, 0xFFFF, 3) == b); pwn(b, 4); pd(wmemcpy(b, m, 4) == b); pwn(b, 5); nl();
    pd(wmemmove(v + 1, v, 4) == v + 1); pwn(v, 5); pd(wmemmove(v, v + 1, 4) == v); pwn(v, 5); nl();
    return 0;
}
