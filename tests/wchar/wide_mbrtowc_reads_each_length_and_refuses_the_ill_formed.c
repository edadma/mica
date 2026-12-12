// `mbrtowc` reads each length at both its ends — U+007F and U+0080, U+07FF and U+0800, U+FFFF — and the
// characters beside the surrogates, U+D7FF and U+E000; a null character answers 0. Every ill-formed
// sequence answers (size_t)-1 with EILSEQ and stores nothing: a character past U+FFFF (F0 90 80 80, the
// first, and F4 8F BF BF, the last), an encoded surrogate (ED A0 80, ED BF BF), the overlongs (C0 80,
// C1 BF, E0 80 80, E0 9F BF), a byte that is never in UTF-8 (F5, FF), a continuation byte with no lead
// (80, BF), a lead whose continuation is not one (C3 28, E2 82 28) and a lead cut off by the null
// character (C7.24.6.3.2). Where wchar_t is wider than 16 bits (the `.wchar32.out`) the two characters
// past U+FFFF are read, four bytes each, and their low 16 bits printed.
#include "test.h"
#include "wchar_prelude.h"
static void cv(const char *s, size_t n) {
    wchar_t wc = 0xAAAA;
    mbstate_t st;
    memset(&st, 0, sizeof st);
    errno = 0;
    pz(mbrtowc(&wc, s, n, &st)); pu((uint16_t)wc); pd(errno == EILSEQ);
}
int main(void) {
    cv("A", 1); cv("\x7f", 1); cv("\xc2\x80", 2); cv("\xdf\xbf", 2); nl();
    cv("\xe0\xa0\x80", 3); cv("\xed\x9f\xbf", 3); cv("\xee\x80\x80", 3); cv("\xef\xbf\xbf", 3); nl();
    cv("", 1); cv("\xc3\xa9z", 3); cv("ab", 5); nl();
    cv("\xf0\x90\x80\x80", 4); cv("\xf4\x8f\xbf\xbf", 4); cv("\xed\xa0\x80", 3); cv("\xed\xbf\xbf", 3); nl();
    cv("\xc0\x80", 2); cv("\xc1\xbf", 2); cv("\xe0\x80\x80", 3); cv("\xe0\x9f\xbf", 3); nl();
    cv("\xf5\x80\x80\x80", 4); cv("\xff", 1); cv("\x80", 1); cv("\xbf", 1); cv("\xc3\x28", 2); cv("\xe2\x82\x28", 3); cv("\xc3", 2); nl();
    return 0;
}
