// A character cut anywhere is (size_t)-2, the state keeping it and nothing stored, and the call that
// completes it answers the bytes it took (C11 §7.28.1.1p3, §7.28.1.3p3); n of 0 is (size_t)-2 too. A
// byte that cannot continue the character kept is EILSEQ and leaves the initial state. A null s is a
// null character: 0 with nothing stored from the initial state, EILSEQ inside a character. A null
// character read leaves the initial state, as does c16rtomb's and c32rtomb's. With a null ps,
// mbrtoc16, mbrtoc32 and c16rtomb each keep their own state, apart from one another's and from
// mbrtowc's and mbrlen's. The low surrogate that ends the last line is refused after the high one
// c16rtomb's own state kept where wchar_t is of 16 bits, and completes U+10000, four bytes, where it
// is wider (the `.wchar32.out`).
#include "test.h"
#include "wchar_prelude.h"
#include <uchar.h>
int main(void) {
    mbstate_t st;
    char16_t c = 0;
    char32_t d = 0;
    wchar_t wc = 0;
    char b[4] = { 9, 9, 9, 9 };
    const char *e = "\xe2\x82\xac";
    memset(&st, 0, sizeof st);
    pz(mbrtoc16(&c, e, 1, &st)); pd(mbsinit(&st)); pz(mbrtoc16(&c, e + 1, 1, &st)); pu(c); pz(mbrtoc16(&c, e + 2, 1, &st)); pu(c); pd(mbsinit(&st)); ps(".\n");
    pz(mbrtoc32(&d, e, 2, &st)); pz(mbrtoc32(&d, e + 2, 5, &st)); printf("%lu ", (unsigned long)d); pz(mbrtoc32(&d, e, 0, &st)); pd(mbsinit(&st));
    pz(mbrtoc32(&d, e, 1, &st)); pz(mbrtoc32(&d, e + 1, 0, &st)); pd(mbsinit(&st)); pz(mbrtoc32(&d, e + 1, 2, &st)); printf("%lu ", (unsigned long)d); ps(".\n");
    pz(mbrtoc16(NULL, "\xe0", 1, &st)); errno = 0; pz(mbrtoc16(&c, "\x9f\x80", 2, &st)); pd(errno == EILSEQ); pd(mbsinit(&st)); pu(c);
    pz(mbrtoc32(NULL, "\xed", 1, &st)); errno = 0; pz(mbrtoc32(&d, "\xa0\x80", 2, &st)); pd(errno == EILSEQ); pd(mbsinit(&st)); printf("%lu ", (unsigned long)d); ps(".\n");
    c = 7; d = 9;
    pz(mbrtoc16(&c, NULL, 0, &st)); pu(c); pz(mbrtoc16(NULL, "\xc3", 1, &st)); errno = 0; pz(mbrtoc16(&c, NULL, 0, &st)); pd(errno == EILSEQ); pd(mbsinit(&st));
    pz(mbrtoc32(&d, NULL, 5, &st)); printf("%lu ", (unsigned long)d); pz(mbrtoc32(NULL, "\xe2\x82", 2, &st)); errno = 0; pz(mbrtoc32(&d, NULL, 0, &st)); pd(errno == EILSEQ); pd(mbsinit(&st)); ps(".\n");
    pz(mbrtoc16(&c, "", 1, &st)); pu(c); pd(mbsinit(&st)); pz(mbrtoc32(&d, "\0A", 2, &st)); printf("%lu ", (unsigned long)d); pd(mbsinit(&st));
    pz(c16rtomb(b, 0, &st)); pu((unsigned char)b[0]); pd(mbsinit(&st)); pz(c32rtomb(b + 1, 0, &st)); pu((unsigned char)b[1]); pd(mbsinit(&st)); ps(".\n");
    pz(mbrtoc16(NULL, "\xe2", 1, NULL)); pz(mbrtoc32(NULL, "\xc3", 1, NULL)); pz(mbrtowc(&wc, "A", 1, NULL)); pz(mbrlen("\xe2\x82", 2, NULL));
    pz(mbrtoc32(&d, "\xa9", 1, NULL)); printf("%lu ", (unsigned long)d); pz(mbrtoc16(&c, "\x82\xac", 2, NULL)); pu(c); pz(mbrlen("\xac", 1, NULL));
    pz(c16rtomb(b, 0xD800, NULL)); pz(mbrtoc16(&c, "B", 1, NULL)); pu(c); pz(c16rtomb(b, 0x41, &st)); errno = 0; pz(c16rtomb(b, 0xDC00, NULL)); pd(errno == EILSEQ); ps(".\n");
    return 0;
}
