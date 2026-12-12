// Where wchar_t is wider than 16 bits (WCHAR_MAX above 0xFFFF) a multibyte character is UTF-8 of up
// to four bytes, MB_LEN_MAX and MB_CUR_MAX: `mbrtowc` reads F0 90 80 80 (U+10000), F0 9F 98 80
// (U+1F600) and F4 8F BF BF (U+10FFFF) and `wcrtomb` writes them back; an overlong (F0 8F BF BF, F0 80
// 80 80), a character past U+10FFFF (F4 90 80 80, F5 and up), a cut one and one with a byte that is no
// continuation are (size_t)-1 with EILSEQ, nothing stored and the state initial; a character split
// between calls is (size_t)-2 until the call that completes it; `wcrtomb` refuses a surrogate, a value
// past U+10FFFF and a negative one, writing nothing. The string conversions, `mbtowc`, `wctomb` and
// `mblen` carry such characters, and none is a single byte to `wctob`. Each line names what it checks
// and says ok. A target whose wchar_t is of 16 bits has no such characters and says so instead.
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#if WCHAR_MAX > 0xFFFF
static void chk(const char *what, int ok) { printf("%s: %s\n", what, ok ? "ok" : "WRONG"); }

// s of n bytes is one character, v, and wcrtomb writes the same bytes back.
static int trip(const char *s, size_t n, wchar_t v)
{
    mbstate_t st;
    wchar_t wc = 0x55;
    char b[8];

    memset(&st, 0, sizeof st);
    memset(b, 0x55, sizeof b);
    return mbrtowc(&wc, s, n, &st) == n && wc == v && mbsinit(&st) && mbrlen(s, n, &st) == n &&
           wcrtomb(b, v, &st) == n && !memcmp(b, s, n) && b[n] == 0x55;
}

// s of n bytes is refused: -1, EILSEQ, nothing stored, the state initial.
static int bad(const char *s, size_t n)
{
    mbstate_t st;
    wchar_t wc = 0x55;
    size_t r;

    memset(&st, 0, sizeof st);
    errno = 0;
    r = mbrtowc(&wc, s, n, &st);
    return r == (size_t)-1 && errno == EILSEQ && wc == 0x55 && mbsinit(&st);
}

// wcrtomb refuses v and writes nothing.
static int refused(wchar_t v)
{
    char b[8];

    memset(b, 0x55, sizeof b);
    errno = 0;
    return wcrtomb(b, v, NULL) == (size_t)-1 && errno == EILSEQ && b[0] == 0x55;
}

int main(void)
{
    static const char text[] = "a\xf0\x9f\x98\x80\xe2\x82\xac\xf4\x8f\xbf\xbf";
    static const wchar_t wide[] = {0x61, 0x1F600, 0x20AC, 0x10FFFF, 0};
    mbstate_t st;
    wchar_t wc = 0x55, w[8];
    const char *src;
    const wchar_t *wsrc;
    char b[16];
    size_t i;
    int ok;

    chk("MB_LEN_MAX and MB_CUR_MAX are 4", MB_LEN_MAX == 4 && MB_CUR_MAX == 4);
    chk("U+10000", trip("\xf0\x90\x80\x80", 4, 0x10000));
    chk("U+1F600", trip("\xf0\x9f\x98\x80", 4, 0x1F600));
    chk("U+10FFFF", trip("\xf4\x8f\xbf\xbf", 4, 0x10FFFF));
    chk("U+FFFF stays three bytes", trip("\xef\xbf\xbf", 3, 0xFFFF));
    chk("overlong F0 8F BF BF", bad("\xf0\x8f\xbf\xbf", 4));
    chk("overlong F0 80 80 80", bad("\xf0\x80\x80\x80", 4));
    chk("past U+10FFFF, F4 90 80 80", bad("\xf4\x90\x80\x80", 4));
    chk("leads F5, F8 and FF", bad("\xf5\x80\x80\x80", 4) && bad("\xf8\x88\x80\x80", 4) && bad("\xff", 1));
    chk("surrogate ED A0 80", bad("\xed\xa0\x80", 3));
    chk("bad second byte", bad("\xf0\x41\x80\x80", 4) && bad("\xf0\xc0\x80\x80", 4));
    chk("bad third byte", bad("\xf0\x9f\x41\x80", 4));
    chk("bad fourth byte", bad("\xf0\x9f\x98\x41", 4) && bad("\xf0\x9f\x98\xf0", 4));

    memset(&st, 0, sizeof st);
    chk("three of four bytes is -2", mbrtowc(&wc, "\xf0\x9f\x98", 3, &st) == (size_t)-2 && wc == 0x55 && !mbsinit(&st));
    chk("the fourth completes it", mbrtowc(&wc, "\x80", 1, &st) == 1 && wc == 0x1F600 && mbsinit(&st));
    ok = 1;
    wc = 0x55;
    for (i = 0; i < 3; i++)
        ok = ok && mbrtowc(&wc, "\xf4\x8f\xbf\xbf" + i, 1, &st) == (size_t)-2 && !mbsinit(&st);
    chk("a byte at a time", ok && wc == 0x55 && mbrtowc(&wc, "\xbf", 1, &st) == 1 && wc == 0x10FFFF && mbsinit(&st));
    mbrtowc(&wc, "\xf0\x9f", 2, &st);
    errno = 0;
    chk("a split character's bad byte", mbrtowc(&wc, "A", 1, &st) == (size_t)-1 && errno == EILSEQ && mbsinit(&st));
    mbrtowc(&wc, "\xf0", 1, &st);
    errno = 0;
    chk("a split overlong", mbrtowc(&wc, "\x8f", 1, &st) == (size_t)-1 && errno == EILSEQ && mbsinit(&st));

    chk("wcrtomb refuses a surrogate", refused(0xD800) && refused(0xDFFF));
    chk("wcrtomb refuses past U+10FFFF", refused(0x110000) && refused(0x7FFFFFFF) && refused(-1));
    chk("wcrtomb of a null s", wcrtomb(NULL, 0x1F600, NULL) == 1);

    chk("mbtowc and mblen", mbtowc(&wc, "\xf0\x9f\x98\x80", 4) == 4 && wc == 0x1F600 && mblen("\xf0\x90\x80\x80", 4) == 4);
    chk("mbtowc of a cut character", mbtowc(&wc, "\xf0\x9f\x98\x80", 3) == -1 && mblen("\xf4\x90\x80\x80", 4) == -1);
    memset(b, 0x55, sizeof b);
    chk("wctomb", wctomb(b, 0x1F600) == 4 && !memcmp(b, "\xf0\x9f\x98\x80\x55", 5) && wctomb(b, 0x110000) == -1);
    chk("wctob and btowc", wctob(0x1F600) == EOF && wctob(0x10000) == EOF && btowc(0xF0) == WEOF);

    chk("mbstowcs", mbstowcs(w, text, 8) == 4 && !wmemcmp(w, wide, 5) && mbstowcs(NULL, text, 0) == 4);
    memset(b, 0x55, sizeof b);
    chk("wcstombs", wcstombs(b, wide, sizeof b) == 12 && !memcmp(b, text, 13) && wcstombs(NULL, wide, 0) == 12);
    memset(b, 0x55, sizeof b);
    chk("wcstombs stops before a character that does not fit", wcstombs(b, wide, 4) == 1 && b[0] == 'a' && b[1] == 0x55);
    chk("wcstombs refuses past U+10FFFF", wcstombs(b, L"a\x110000", sizeof b) == (size_t)-1);
    chk("mbstowcs refuses an overlong", mbstowcs(w, "a\xf0\x8f\xbf\xbf", 8) == (size_t)-1);

    memset(&st, 0, sizeof st);
    src = text;
    chk("mbsrtowcs", mbsrtowcs(w, &src, 2, &st) == 2 && w[1] == 0x1F600 && src == text + 5);
    wsrc = wide;
    memset(b, 0x55, sizeof b);
    chk("wcsrtombs", wcsrtombs(b, &wsrc, 7, &st) == 5 && wsrc == wide + 2 && b[5] == 0x55);
    src = text;
    chk("mbsnrtowcs keeps a cut character", mbsnrtowcs(w, &src, 3, 8, &st) == 1 && src == text + 3 && !mbsinit(&st));
    chk("mbsnrtowcs goes on from it", mbsnrtowcs(w, &src, 2, 8, &st) == 1 && w[0] == 0x1F600 && src == text + 5 && mbsinit(&st));
    wsrc = wide + 1;
    memset(b, 0x55, sizeof b);
    chk("wcsnrtombs", wcsnrtombs(b, &wsrc, 1, sizeof b, &st) == 4 && !memcmp(b, "\xf0\x9f\x98\x80\x55", 5) && wsrc == wide + 2);
    return 0;
}
#else
int main(void)
{
    puts("16-bit wchar_t: not applicable");
    return 0;
}
#endif
