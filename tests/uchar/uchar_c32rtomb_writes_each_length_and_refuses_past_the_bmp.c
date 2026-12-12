// c32rtomb (C11 §7.28.1.4) writes a character of one, two or three bytes, at the ends of each length
// and either side of the surrogates, and a null character as one null byte. A surrogate D800-DFFF is
// no character, and the "C" locale's UTF-8 has none past U+FFFF: each is EILSEQ, nothing stored, the
// state initial, among them values whose low 16 bits are a character (10041, 1FFFF) and the largest
// char32_t. A null s is a null character, 1 whatever c32 is. With a null ps it is the same. Where
// wchar_t is wider than 16 bits (the `.wchar32.out`) a character U+10000 to U+10FFFF is written as
// four bytes, of which the first three are printed, and only a value past U+10FFFF is refused.
#include "test.h"
#include "wchar_prelude.h"
#include <uchar.h>
static mbstate_t st;
static char b[4];
static void w(char32_t c, mbstate_t *s) {
    size_t r;
    memset(b, 0x55, sizeof b);
    errno = 0; r = c32rtomb(b, c, s);
    pz(r); pb(b, 3); pd(errno == EILSEQ); pd(s ? mbsinit(s) : -1); ps(".\n");
}
int main(void) {
    memset(&st, 0, sizeof st);
    w(0x41, &st); w(0x7F, &st); w(0x80, &st); w(0x7FF, &st); w(0x800, &st); w(0xD7FF, &st); w(0xE000, &st);
    w(0xFFFF, &st); w(0, &st);
    w(0xD800, &st); w(0xDBFF, &st); w(0xDC00, &st); w(0xDFFF, &st);
    w(0x10000, &st); w(0x10041, &st); w(0x1FFFF, &st); w(0x10FFFF, &st); w(0x110000, &st); w(0xFFFFFFFF, &st);
    w(0x20AC, NULL); w(0x10000, NULL);
    pz(c32rtomb(NULL, 0x10000, &st)); pz(c32rtomb(NULL, 0xD800, NULL)); pz(c32rtomb(NULL, 0x41, &st)); pz(c32rtomb(NULL, 0xFFFFFFFF, &st)); pd(mbsinit(&st)); ps(".\n");
    return 0;
}
