// Where wchar_t is wider than 16 bits the "C" locale's multibyte characters reach U+10FFFF, four bytes
// from U+10000, and uchar.h's functions convert them: `mbrtoc32` reads one as its char32_t and
// `c32rtomb` writes it; `mbrtoc16` stores the high surrogate with the call that reads the four bytes,
// the state then not initial, and the low one with the next, which reads nothing and answers
// (size_t)-3 (C11 §7.28.1.1); `c16rtomb` answers 0 for the high surrogate and writes the four bytes at
// the low one, and refuses a high surrogate followed by anything else, and a low one alone. Every
// character from U+10000 up goes round through each pair. Each line names what it checks and says ok.
// A target whose wchar_t is of 16 bits has no such characters and says so instead.
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <uchar.h>
#include <wchar.h>

#if WCHAR_MAX > 0xFFFF
static void chk(const char *what, int ok) { printf("%s: %s\n", what, ok ? "ok" : "WRONG"); }

int main(void)
{
    mbstate_t st, sr;
    char16_t c16 = 0x55;
    char32_t c32 = 0x55, k;
    char b[8];
    size_t r;
    unsigned long wrong = 0;

    memset(&st, 0, sizeof st);
    memset(&sr, 0, sizeof sr);
    chk("mbrtoc32 reads U+1F600", mbrtoc32(&c32, "\xf0\x9f\x98\x80", 4, &st) == 4 && c32 == 0x1F600 && mbsinit(&st));
    chk("mbrtoc32 reads U+10FFFF", mbrtoc32(&c32, "\xf4\x8f\xbf\xbf", 8, &st) == 4 && c32 == 0x10FFFF);
    chk("mbrtoc32 split", mbrtoc32(&c32, "\xf0\x90", 2, &st) == (size_t)-2 && mbrtoc32(&c32, "\x80\x80", 2, &st) == 2 && c32 == 0x10000);
    errno = 0;
    c32 = 0x55;
    chk("mbrtoc32 refuses past U+10FFFF", mbrtoc32(&c32, "\xf4\x90\x80\x80", 4, &st) == (size_t)-1 && errno == EILSEQ && c32 == 0x55 && mbsinit(&st));
    memset(b, 0x55, sizeof b);
    chk("c32rtomb writes U+1F600", c32rtomb(b, 0x1F600, &st) == 4 && !memcmp(b, "\xf0\x9f\x98\x80\x55", 5));
    chk("c32rtomb writes U+10000 and U+10FFFF", c32rtomb(b, 0x10000, &st) == 4 && !memcmp(b, "\xf0\x90\x80\x80", 4) && c32rtomb(b, 0x10FFFF, &st) == 4 && !memcmp(b, "\xf4\x8f\xbf\xbf", 4));
    errno = 0;
    chk("c32rtomb refuses past U+10FFFF", c32rtomb(b, 0x110000, &st) == (size_t)-1 && errno == EILSEQ && c32rtomb(b, 0xFFFFFFFF, &st) == (size_t)-1 && c32rtomb(b, 0xD800, &st) == (size_t)-1);

    chk("mbrtoc16 gives the high surrogate", mbrtoc16(&c16, "\xf0\x9f\x98\x80", 4, &st) == 4 && c16 == 0xD83D && !mbsinit(&st));
    chk("then the low one with -3", mbrtoc16(&c16, "A", 1, &st) == (size_t)-3 && c16 == 0xDE00 && mbsinit(&st));
    chk("then the next character", mbrtoc16(&c16, "A", 1, &st) == 1 && c16 == 0x41);
    r = mbrtoc16(&c16, "\xf4\x8f", 2, &st);
    chk("mbrtoc16 split", r == (size_t)-2 && mbrtoc16(&c16, "\xbf\xbf", 2, &st) == 2 && c16 == 0xDBFF && mbrtoc16(&c16, "", 1, &st) == (size_t)-3 && c16 == 0xDFFF);
    chk("mbrtoc16 with a null pc16", mbrtoc16(NULL, "\xf0\x90\x80\x80", 4, &st) == 4 && mbrtoc16(NULL, "", 1, &st) == (size_t)-3 && mbsinit(&st));

    memset(b, 0x55, sizeof b);
    chk("c16rtomb holds the high surrogate", c16rtomb(b, 0xD83D, &st) == 0 && b[0] == 0x55 && !mbsinit(&st));
    chk("and writes the pair", c16rtomb(b, 0xDE00, &st) == 4 && !memcmp(b, "\xf0\x9f\x98\x80\x55", 5) && mbsinit(&st));
    errno = 0;
    memset(b, 0x55, sizeof b);
    chk("c16rtomb refuses two high surrogates", c16rtomb(b, 0xD800, &st) == 0 && c16rtomb(b, 0xD800, &st) == (size_t)-1 && errno == EILSEQ && mbsinit(&st) && b[0] == 0x55);
    errno = 0;
    chk("c16rtomb refuses a high surrogate and a letter", c16rtomb(b, 0xDBFF, &st) == 0 && c16rtomb(b, 0x41, &st) == (size_t)-1 && errno == EILSEQ && mbsinit(&st));
    errno = 0;
    chk("c16rtomb refuses a low surrogate alone", c16rtomb(b, 0xDC00, &st) == (size_t)-1 && errno == EILSEQ);

    for (k = 0x10000; k <= 0x10FFFF; k++) {
        char16_t hi = 0, lo = 0;
        char e[4], f[4];

        c32 = 0;
        if (c32rtomb(e, k, &st) != 4 || mbrtoc32(&c32, e, 4, &sr) != 4 || c32 != k)
            wrong++;
        if (mbrtoc16(&hi, e, 4, &sr) != 4 || mbrtoc16(&lo, e, 0, &sr) != (size_t)-3 ||
            0x10000 + ((char32_t)(hi - 0xD800) << 10) + (lo - 0xDC00) != k)
            wrong++;
        if (c16rtomb(f, hi, &st) != 0 || c16rtomb(f, lo, &st) != 4 || memcmp(e, f, 4))
            wrong++;
    }
    chk("every character from U+10000 goes round", wrong == 0 && mbsinit(&st) && mbsinit(&sr));
    return 0;
}
#else
int main(void)
{
    puts("16-bit wchar_t: not applicable");
    return 0;
}
#endif
