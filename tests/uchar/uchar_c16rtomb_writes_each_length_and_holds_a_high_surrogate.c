// c16rtomb (C11 §7.28.1.2, with C17's DR 488) writes a character of one, two or three bytes, at the
// ends of each length and either side of the surrogates, and a null character as one null byte. A
// high surrogate D800-DBFF completes no character: it stores nothing, answers 0, and the state is no
// longer initial. Whatever follows it is EILSEQ, nothing stored, the state initial again: its low
// partner DC00-DFFF, since the pair names a character past U+FFFF, which the "C" locale's UTF-8 does
// not have; another high one; any other character; a null character, and a null s. A low surrogate
// with none before it is EILSEQ. A null s is a null character, 1 from the initial state whatever c16
// is. errno is left alone but on an error. With a null ps the function keeps its own state. Where
// wchar_t is wider than 16 bits (the `.wchar32.out`) the low partner completes the pair's character,
// four bytes of which the first three are printed, and leaves the state initial; all else is the same.
#include "test.h"
#include "wchar_prelude.h"
#include <uchar.h>
static mbstate_t st;
static char b[4];
static void w(char16_t c, mbstate_t *s) {
    size_t r;
    memset(b, 0x55, sizeof b);
    errno = 0; r = c16rtomb(b, c, s);
    pz(r); pb(b, 3); pd(errno == EILSEQ); pd(s ? mbsinit(s) : -1); ps(".\n");
}
int main(void) {
    memset(&st, 0, sizeof st);
    w(0x41, &st); w(0x7F, &st); w(0x80, &st); w(0xE9, &st); w(0x7FF, &st); w(0x800, &st); w(0x20AC, &st);
    w(0xD7FF, &st); w(0xE000, &st); w(0xFFFF, &st); w(0, &st);
    w(0xD800, &st); w(0xDC00, &st); w(0xDBFF, &st); w(0xDFFF, &st); w(0xDBFF, &st); w(0xDC00, &st);
    w(0xDC00, &st); w(0xDFFF, &st);
    w(0xD800, &st); w(0xDBFF, &st); w(0xD800, &st); w(0x41, &st); w(0x41, &st); w(0xD800, &st); w(0, &st);
    errno = 0; pz(c16rtomb(NULL, 0xD800, &st)); pd(mbsinit(&st)); pz(c16rtomb(NULL, 0xDC00, &st)); pd(mbsinit(&st)); pd(errno == EILSEQ);
    pz(c16rtomb(b, 0xD800, &st)); pz(c16rtomb(NULL, 0x41, &st)); pd(errno == EILSEQ); pd(mbsinit(&st)); pz(c16rtomb(NULL, 0x41, &st)); ps(".\n");
    w(0xD800, NULL); w(0x41, &st); w(0xDC00, NULL); w(0x41, NULL);
    return 0;
}
