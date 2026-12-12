// wchar.h's functions of a locale object (POSIX.1-2024 wcscasecmp_l, wcsncasecmp_l, wcscoll_l,
// wcsxfrm_l), for the POSIX locale's object: the comparisons ignoring case compare what towlower maps
// each character to, so the 26 ASCII letters match either case and no other character maps — U+00E9
// and U+00C9 differ, '[' is below 'a' — a shorter string is before a longer one it begins, and
// characters compare as unsigned values, U+FFFE after U+0001; `wcsncasecmp_l` looks at no more than n
// characters, none for n 0, and stops at the end of the strings. `wcscoll_l` orders as wcscmp, and
// `wcsxfrm_l` answers the length and copies a string that fits, with a null array for a size of 0.
#include "test.h"
#include "wchar_prelude.h"
#include <locale.h>
static void el(void) { putchar('.'); nl(); }
int main(void) {
    static const wchar_t hi[] = { 0xFFFE, 0 }, lo[] = { 0x0001, 0 }, e_acute[] = { 0x00E9, 0 }, cap_e_acute[] = { 0x00C9, 0 };
    locale_t c = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    wchar_t w[8];
    sg(wcscasecmp_l(L"Hello", L"hELLO", c)); sg(wcscasecmp_l(L"abc", L"ABD", c)); sg(wcscasecmp_l(L"abd", L"ABC", c));
    sg(wcscasecmp_l(L"[", L"A", c)); sg(wcscasecmp_l(e_acute, cap_e_acute, c)); sg(wcscasecmp_l(L"", L"", c));
    sg(wcscasecmp_l(L"a", L"", c)); sg(wcscasecmp_l(L"", L"a", c)); sg(wcscasecmp_l(hi, lo, c)); sg(wcscasecmp_l(lo, hi, c));
    sg(wcscasecmp_l(L"ab", L"ABC", c)); sg(wcscasecmp_l(L"@", L"`", c)); sg(wcscasecmp_l(L"Z", L"z", c)); el();
    sg(wcsncasecmp_l(L"abcX", L"ABCy", 3, c)); sg(wcsncasecmp_l(L"abcX", L"ABCy", 4, c)); sg(wcsncasecmp_l(L"abc", L"ABD", 0, c));
    sg(wcsncasecmp_l(L"ab", L"AB", 5, c)); sg(wcsncasecmp_l(L"abz", L"ABQ", 3, c)); sg(wcsncasecmp_l(L"abz", L"ABQ", 2, c));
    sg(wcsncasecmp_l(hi, lo, 1, c)); sg(wcsncasecmp_l(L"a", L"B", 1, c)); sg(wcsncasecmp_l(L"ab", L"AB", (size_t)-1, c)); el();
    sg(wcscoll_l(L"abc", L"abd", c)); sg(wcscoll_l(L"b", L"a", c)); sg(wcscoll_l(L"", L"", c)); sg(wcscoll_l(L"a", L"B", c));
    sg(wcscoll_l(hi, lo, c)); sg(wcscoll_l(L"ab", L"abc", c)); el();
    wmemset(w, L'x', 8);
    pz(wcsxfrm_l(w, L"hello", 8, c)); pw(w); pz(wcsxfrm_l(w, L"toolongstring", 4, c)); pz(wcsxfrm_l(NULL, L"abc", 0, c));
    pz(wcsxfrm_l(w, L"", 8, c)); pu(w[0]); pz(wcsxfrm_l(w, L"sevench", 8, c)); pw(w); el();
    return 0;
}
