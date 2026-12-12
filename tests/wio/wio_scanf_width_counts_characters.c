// The field width of `%lc`, `%ls` and `%l[` counts multibyte characters, not their bytes: `%lc` alone
// reads one character of one, two, three or — where wchar_t holds it — four bytes, `%2lc` two, and
// `%3ls` and `%2l[` stop after that many. `%c` that meets the end before its width is a matching
// failure; a character the end of the input cuts and an ill-formed sequence are input failures with
// EILSEQ, and leave the next conversion a clean start (C99 §7.19.6.2p9, p12).
#include "test.h"
#include "wchar_prelude.h"
static void fill(wchar_t *w) { int i; for (i = 0; i < 8; i++) w[i] = 7; }
int main(void) {
    wchar_t w[8];
    int n = 0;
    fill(w); pd(sscanf("a\xc3\xa9\xe2\x82\xac", "%lc%lc%lc%n", w, w + 1, w + 2, &n)); pd(n); pwn(w, 4); ps("."); nl();
    fill(w); pd(sscanf("\xe2\x82\xac\xc3\xa9z", "%2lc%n", w, &n)); pd(n); pwn(w, 3); pd(sscanf("\xc3\xa9z", "%3lc", w)); ps("."); nl();
    fill(w); pd(sscanf("\xc3\xa9\xe2\x82\xac" "abc", "%3ls%n", w, &n)); pd(n); pwn(w, 5); ps("."); nl();
    fill(w); pd(sscanf("\xe2\x82\xac\xc3\xa9\xc3\xa9]", "%2l[^]]%n", w, &n)); pd(n); pwn(w, 4);
    fill(w); pd(sscanf("\xc3\xa9\xc3\xa9\xc3\xa9", "%2l[\xc3\xa9x]%n", w, &n)); pd(n); pwn(w, 4); ps("."); nl();
    errno = 0; pd(sscanf("a\xe2\x82", "%2lc", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("ab\xc3", "%3ls", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("a\xffz", "%2lc", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("\xc0\x80", "%lc", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("\x80", "%lc", w)); pd(errno == EILSEQ);
    errno = 0; pd(sscanf("\xe2\x28", "%lc", w)); pd(errno == EILSEQ);
    pd(sscanf("z", "%lc", w)); pu(w[0]); ps("."); nl();
#if WCHAR_MAX > 0xFFFF
    fill(w); pd(sscanf("\xf0\x9f\x98\x80z", "%lc%n", w, &n) == 1 && n == 4 && w[0] == 0x1F600 && w[1] == 7);
    fill(w); pd(sscanf("\xf0\x9f\x98\x80\xc3\xa9z", "%2lc%n", w, &n) == 1 && n == 6 && w[0] == 0x1F600 && w[1] == 0xE9 && w[2] == 7);
    fill(w); pd(sscanf("\xf0\x9f\x98\x80\xf0\x9f\x98\x80", "%1ls%n", w, &n) == 1 && n == 4 && w[0] == 0x1F600 && w[1] == 0 && w[2] == 7);
#else
    /* A wchar_t of 16 bits holds no character of four bytes. */
    ps("1 1 1 ");
#endif
    ps("."); nl();
    return 0;
}
