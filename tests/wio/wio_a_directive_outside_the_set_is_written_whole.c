// A directive outside the set is written as it stands, each of its wide characters once, whatever
// wchar_t's width (the narrow functions' rule, docs/libc.md § printf subset): `%y`, `%llc` and `%Ls`
// between other characters, with flags, a width and a precision, and one the format ends within. Each
// pair: the count swprintf answers is the text's length, and the text is the format's own.
#include "test.h"
#include "wchar_prelude.h"
static void eol(void) { putchar('.'); nl(); }
static void whole(const wchar_t *f) {
    wchar_t b[24];
    int r;
    wmemset(b, L'#', 24);
    r = swprintf(b, 24, f, 7, 7, 7);
    pd(r == (int)wcslen(f)); pd(wcscmp(b, f) == 0);
}
int main(void) {
    whole(L"a%yb"); whole(L"a%llcb%Lsc"); whole(L"%-08.3y|"); whole(L"ab%ll"); whole(L"%y"); eol();
    return 0;
}
