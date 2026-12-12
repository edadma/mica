// Every header POSIX.1-2024 has define locale_t defines the one type, in any order of inclusion and
// twice over: langinfo.h first and alone, then ctype.h, string.h, strings.h, time.h, wchar.h, wctype.h
// and locale.h. Each function has its page's type, and langinfo.h's nl_item holds every item.
#include <langinfo.h>
static locale_t first;
#include <ctype.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <langinfo.h>
#include <locale.h>
#include "test.h"
int main(void) {
    locale_t (*f1)(int, const char *, locale_t) = newlocale;
    locale_t (*f2)(locale_t) = duplocale;
    void (*f3)(locale_t) = freelocale;
    locale_t (*f4)(locale_t) = uselocale;
    const char *(*f5)(int, locale_t) = getlocalename_l;
    char *(*f6)(nl_item) = nl_langinfo;
    char *(*f7)(nl_item, locale_t) = nl_langinfo_l;
    int (*f8)(const char *, const char *, locale_t) = strcoll_l;
    size_t (*f9)(char *restrict, const char *restrict, size_t, locale_t) = strxfrm_l;
    char *(*f10)(int, locale_t) = strerror_l;
    int (*f11)(const char *, const char *, locale_t) = strcasecmp_l;
    int (*f12)(const char *, const char *, size_t, locale_t) = strncasecmp_l;
    size_t (*f13)(char *restrict, size_t, const char *restrict, const struct tm *restrict, locale_t) = strftime_l;
    int (*f14)(const wchar_t *, const wchar_t *, locale_t) = wcscasecmp_l;
    int (*f15)(const wchar_t *, const wchar_t *, size_t, locale_t) = wcsncasecmp_l;
    int (*f16)(const wchar_t *, const wchar_t *, locale_t) = wcscoll_l;
    size_t (*f17)(wchar_t *restrict, const wchar_t *restrict, size_t, locale_t) = wcsxfrm_l;
    int (*f18)(wint_t, wctype_t, locale_t) = iswctype_l;
    wctype_t (*f19)(const char *, locale_t) = wctype_l;
    wint_t (*f20)(wint_t, wctrans_t, locale_t) = towctrans_l;
    wctrans_t (*f21)(const char *, locale_t) = wctrans_l;
    nl_item item = CRNCYSTR;
    first = f1(LC_ALL_MASK, "C", (locale_t)0);
    pu(first != (locale_t)0); pu(f2(first) != (locale_t)0); f3(first); pu(f4((locale_t)0) == LC_GLOBAL_LOCALE);
    ps(f5(LC_TIME, first)); putchar(' '); ps(f6(item)); ps(f7(CODESET, first)); putchar(' ');
    sg(f8("a", "b", first)); pu(f9(NULL, "ab", 0, first)); ps(f10(0, first) ? "s " : "N "); sg(f11("A", "a", first));
    sg(f12("Ab", "aC", 1, first)); pu(f13 != 0); sg(f14(L"A", L"a", first)); sg(f15(L"Ab", L"aC", 2, first));
    sg(f16(L"b", L"a", first)); pu(f17(NULL, L"abc", 0, first)); pu(f18(L'x', f19("alpha", first), first) != 0);
    pu(f20(L'x', f21("toupper", first), first)); putchar('.'); nl();
    return 0;
}
