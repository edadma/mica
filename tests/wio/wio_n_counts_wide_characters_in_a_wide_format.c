// `%n` of the wprintf family stores the wide characters written so far, a multibyte character of `%s`
// counting once, in the type its length modifier names, and counts those a full array of swprintf had
// no room for; `%n` of the printf family counts the bytes `%ls` wrote (C99 §7.24.2.1p8, §7.19.6.1p8).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t w[16];
    char b[8];
    signed char c[3] = { 7, 7, 7 };
    int n1 = -1, n2 = -1, n3 = -1;
    long ln = -1;
    pd(swprintf(w, 16, L"%n\x416%ls%n|%d%n", &n1, L"\xE9\x20AC", &n2, 5, &n3)); pd(n1); pd(n2); pd(n3); pwn(w, 6); ps("."); nl();
    pd(swprintf(w, 16, L"%s%hhn%lc%ln", "\xc3\xa9x", &c[1], (wint_t)0x416, &ln));
    pd(c[0]); pd(c[1]); pd(c[2]); pd(ln == 3); pwn(w, 4); ps("."); nl();
    pd(swprintf(w, 3, L"abcd%n", &n1) < 0); pd(n1); pwn(w, 3); pd(sprintf(b, "%ls%n|", L"\xE9\x20AC", &n2)); pd(n2); ps("."); nl();
    return 0;
}
