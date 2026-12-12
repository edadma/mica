// `wcrtomb` writes each length at both its ends and refuses a surrogate, writing nothing; a null s
// answers 1. `mblen`, `mbtowc` and `wctomb` with a null s answer 0, the encoding having no shift
// states; `mbtowc` answers -1 for a cut character as for an ill-formed one; MB_CUR_MAX and MB_LEN_MAX
// are 3 (C99 §7.20.7, §7.24.6.3.3). Where wchar_t is wider than 16 bits (the `.wchar32.out`) both are
// 4 and `mbtowc` reads the four-byte character, whose low 16 bits are printed.
#include "test.h"
#include "wchar_prelude.h"
static void wr(wchar_t wc) {
    char b[3] = { 9, 9, 9 };
    errno = 0;
    pz(wcrtomb(b, wc, NULL)); pb(b, 3); pd(errno == EILSEQ);
}
int main(void) {
    wchar_t wc = 0;
    char b[4];
    pd(MB_CUR_MAX); pd(MB_LEN_MAX); pd(mblen(NULL, 0)); pd(mbtowc(NULL, NULL, 0)); pd(wctomb(NULL, 0)); nl();
    pd(mblen("\xe2\x82\xac", 3)); pd(mblen("\xe2\x82\xac", 2)); pd(mblen("", 1)); pd(mblen("a", 0)); pd(mblen("\xff", 1));
    pd(mbtowc(&wc, "\xc3\xa9", 2)); pu(wc); pd(mbtowc(&wc, "\xf0\x9f\x98\x80", 4)); pu(wc); pd(mbtowc(&wc, "", 1)); pu(wc); nl();
    memset(b, 9, 4); pd(wctomb(b, 0x20AC)); pb(b, 4); pd(wctomb(b, 0xE9)); pb(b, 3); pd(wctomb(b, 0)); pb(b, 1); pd(wctomb(b, 0xD800)); nl();
    wr(0x7F); wr(0x80); wr(0x7FF); wr(0x800); nl();
    wr(0xD7FF); wr(0xD800); wr(0xDFFF); wr(0xE000); wr(0xFFFF); nl();
    pz(wcrtomb(NULL, 0x20AC, NULL)); nl();
    return 0;
}
