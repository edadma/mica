// `wcscasecmp` and `wcsncasecmp` compare as lowercase ('_' sorts before 'Z', which it follows as
// written), the second over n wide characters at most and no further than a null one; `wcwidth` is 0
// for the null wide character, 1 for a printable one and -1 for any other; `wcswidth` adds up at most
// n of them and answers -1 where one is not printable (POSIX.1-2024 wcscasecmp, wcwidth, wcswidth).
#include "test.h"
#include "text_prelude.h"
#include <wchar.h>
int main(void) {
    sg(wcscasecmp(L"Hello", L"hELLO")); sg(wcscasecmp(L"abc", L"ABD")); sg(wcscasecmp(L"ABD", L"abc"));
    sg(wcscasecmp(L"ab", L"ABC")); sg(wcscasecmp(L"", L"")); sg(wcscasecmp(L"a_", L"aZ")); nl();
    sg(wcsncasecmp(L"abcX", L"ABCy", 3)); sg(wcsncasecmp(L"abcX", L"ABCy", 4)); sg(wcsncasecmp(L"x", L"y", 0));
    sg(wcsncasecmp(L"ab", L"AB", 9)); sg(wcsncasecmp(L"b", L"A", 1)); nl();
    pd(wcwidth(L'a')); pd(wcwidth(L' ')); pd(wcwidth(L'~')); pd(wcwidth(0)); pd(wcwidth(L'\n')); pd(wcwidth(0x7f));
    pd(wcwidth(0x1f)); nl();
    pd(wcswidth(L"abc", 5)); pd(wcswidth(L"abc", 2)); pd(wcswidth(L"abc", 0)); pd(wcswidth(L"", 3));
    pd(wcswidth(L"a\tb", 3)); pd(wcswidth(L"a\tb", 1)); nl();
    return 0;
}
