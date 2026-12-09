// %lc, %ls and %l[ read multibyte characters and store each as its wide character, the width counting
// bytes, and %ls and %l[ a null wide character after them. A character cut by the width or the end of
// the input, and a byte that is no character's, are encoding errors, which are input failures with
// EILSEQ (C99 §7.19.6.2p4, p12).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    wchar_t w[8], v[8];
    int n = 0;
    w[2] = 7;
    pd(sscanf("h\xc3\xa9\xe2\x82\xac x", "%ls%n", w, &n)); pd(n); pwn(w, 4);
    w[2] = 7; pd(sscanf("\xc3\xa9\xe2\x82\xac" "abc", "%5lc%n", w, &n)); pd(n); pwn(w, 3); nl();
    pd(sscanf("ab\xc3\xa9]c", "%l[^]]%n", w, &n)); pd(n); pwn(w, 4); pd(sscanf("x y", "%*ls %lc", w)); pu(w[0]); nl();
    errno = 0; pd(sscanf("a\xe2\x82\xac", "%2lc", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("\xe2\x82", "%ls", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("5 \xff", "%d %lc", &n, w)); pd(errno == EILSEQ); nl();
    pd(scanf("%ls %3lc", w, v)); pwn(w, 6); pwn(v, 2); nl();
    return 0;
}
