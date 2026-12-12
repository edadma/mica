// `wcpcpy` answers where it wrote the null wide character; `wcpncpy` writes exactly n, padding with
// null ones, and answers the first null one or s1 + n (a source shorter, exactly n, longer, n of 0,
// the empty source); `wcsnlen` stops at maxlen; `wcsdup` copies into memory of its own
// (POSIX.1-2024 wcpcpy, wcpncpy, wcsnlen, wcsdup).
#include "test.h"
#include "text_prelude.h"
#include <wchar.h>
static void pw(const wchar_t *s, uint16_t n) { uint16_t i; for (i = 0; i < n; i++) pu(s[i]); nl(); }
int main(void) {
    wchar_t b[6];
    wchar_t *d;
    wmemset(b, L'x', 6); pd(wcpcpy(b, L"abc") - b); pw(b, 6);
    wmemset(b, L'x', 6); pd(wcpcpy(b, L"") - b); pw(b, 2);
    wmemset(b, L'x', 6); pd(wcpncpy(b, L"ab", 5) - b); pw(b, 6);
    wmemset(b, L'x', 6); pd(wcpncpy(b, L"abcde", 5) - b); pw(b, 6);
    wmemset(b, L'x', 6); pd(wcpncpy(b, L"abcdefg", 3) - b); pw(b, 4);
    wmemset(b, L'x', 6); pd(wcpncpy(b, L"ab", 0) - b); pw(b, 1);
    wmemset(b, L'x', 6); pd(wcpncpy(b, L"", 2) - b); pw(b, 3);
    pd(wcsnlen(L"abc", 5)); pd(wcsnlen(L"abc", 3)); pd(wcsnlen(L"abc", 2)); pd(wcsnlen(L"abc", 0)); pd(wcsnlen(L"", 4)); nl();
    d = wcsdup(L"hey"); pw(d, 4); free(d);
    d = wcsdup(L""); pw(d, 1); free(d);
    return 0;
}
