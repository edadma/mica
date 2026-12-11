/* c32rtomb: c32 written into s as the "C" locale's UTF-8, answering the number of bytes (C11
   §7.28.1.4), by wcrtomb, whose encoder it is for every character below U+10000. A surrogate D800-DFFF
   is no character, and a char32_t past U+FFFF has no multibyte character in the encoding: each answers
   (size_t)-1 with errno EILSEQ and writes nothing. A null s is a null character's 1 byte, whatever c32
   is. The encoding has no shift states, so *ps is neither read nor changed. */
#include <uchar.h>
#include <wchar.h>
#include <errno.h>

size_t c32rtomb(char *restrict s, char32_t c32, mbstate_t *restrict ps)
{
    if (s && c32 > 0xFFFF) {
        errno = EILSEQ;
        return (size_t)-1;
    }
    return wcrtomb(s, (wchar_t)c32, ps);
}
