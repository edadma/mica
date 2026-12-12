// mbrtoc16 and mbrtoc32 (C11 §7.28.1.1, §7.28.1.3) read the "C" locale's UTF-8 as mbrtowc does: one,
// two and three bytes at the ends of each length and either side of the surrogates, answering the
// bytes read and storing the character, and a null character 0, storing 0; the state is initial
// after each. Bytes that are no character answer (size_t)-1 with errno EILSEQ, store nothing and leave
// the initial state: a four-byte character past U+FFFF (never a high surrogate and (size_t)-3, as the
// encoding has no character past U+FFFF), a surrogate's three bytes, an overlong, a stray continuation,
// F5 and FF, a lead cut by a byte that cannot continue it. A null pc16 or pc32 stores nothing and
// answers the same. Where wchar_t is wider than 16 bits (the `.wchar32.out`) a four-byte character is
// one: mbrtoc32 stores it, and mbrtoc16 stores its high surrogate, keeps the low one in the state,
// and stores that at the next call, answering (size_t)-3 and reading nothing.
#include "test.h"
#include "wchar_prelude.h"
#include <uchar.h>
static mbstate_t st;
static void r16(const char *s) {
    char16_t c = 0x5555;
    size_t r;
    errno = 0; r = mbrtoc16(&c, s, strlen(s) + 1, &st);
    pz(r); pu(c); pd(errno == EILSEQ); pd(mbsinit(&st));
    if (!mbsinit(&st)) { pz(mbrtoc16(&c, "", 1, &st)); pu(c); pd(mbsinit(&st)); }
}
static void r32(const char *s) {
    char32_t c = 0x55555555;
    size_t r;
    errno = 0; r = mbrtoc32(&c, s, strlen(s) + 1, &st);
    pz(r); printf("%lu ", (unsigned long)c); pd(errno == EILSEQ); pd(mbsinit(&st)); ps(".\n");
}
static const char *const in[] = {
    "A", "\x7f", "\xc2\x80", "\xdf\xbf", "\xe0\xa0\x80", "\xe2\x82\xac", "\xed\x9f\xbf", "\xee\x80\x80",
    "\xef\xbf\xbf", "", "\xf0\x90\x80\x80", "\xf0\x9f\x98\x80", "\xf4\x8f\xbf\xbf", "\xed\xa0\x80",
    "\xed\xbf\xbf", "\xc0\x80", "\xc1\xbf", "\xe0\x9f\xbf", "\x80", "\xbf", "\xf5\x80\x80\x80", "\xff",
    "\xc3" "A", "\xe2\x82" "A"
};
int main(void) {
    unsigned i;
    memset(&st, 0, sizeof st);
    for (i = 0; i < sizeof in / sizeof in[0]; i++) { r16(in[i]); r32(in[i]); }
    pz(mbrtoc16(NULL, "\xe2\x82\xac", 3, &st)); pz(mbrtoc32(NULL, "\xc3\xa9", 2, &st)); pz(mbrtoc16(NULL, "AB", 2, &st));
    pd(mbsinit(&st)); ps(".\n");
    return 0;
}
