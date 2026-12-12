/* wcrtomb: wc written into s as the "C" locale's UTF-8, one byte below U+0080, two below U+0800 and
   three up to U+FFFF, answering their number (C99 §7.24.6.3.3); where wchar_t is wider than 16 bits
   (WCHAR_MAX above 0xFFFF), four from U+10000 to U+10FFFF. A surrogate D800-DFFF is no character, nor
   is a value past U+10FFFF, a negative wchar_t among them: each
   answers (size_t)-1 with errno EILSEQ and writes nothing. A null s answers 1, the bytes of a null
   character. The encoding has no shift states, so *ps is neither read nor changed. */
#include <wchar.h>
#include <errno.h>

size_t wcrtomb(char *restrict s, wchar_t wc, mbstate_t *restrict ps)
{
    unsigned int c = wc;

    (void)ps;
    if (!s)
        return 1;
    if (c < 0x80) {
        s[0] = (char)c;
        return 1;
    }
    if (c < 0x800) {
        s[0] = (char)(0xC0 | c >> 6);
        s[1] = (char)(0x80 | (c & 0x3F));
        return 2;
    }
    if (c >= 0xD800 && c < 0xE000) {
        errno = EILSEQ;
        return (size_t)-1;
    }
#if WCHAR_MAX > 0xFFFF
    if (c > 0x10FFFF) {
        errno = EILSEQ;
        return (size_t)-1;
    }
    if (c >= 0x10000) {
        s[0] = (char)(0xF0 | c >> 18);
        s[1] = (char)(0x80 | (c >> 12 & 0x3F));
        s[2] = (char)(0x80 | (c >> 6 & 0x3F));
        s[3] = (char)(0x80 | (c & 0x3F));
        return 4;
    }
#endif
    s[0] = (char)(0xE0 | c >> 12);
    s[1] = (char)(0x80 | (c >> 6 & 0x3F));
    s[2] = (char)(0x80 | (c & 0x3F));
    return 3;
}
