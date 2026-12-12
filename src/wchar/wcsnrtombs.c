/* wcsnrtombs: wcsrtombs over at most nwc wide characters of the wide string at *src (POSIX.1-2024
   wcsnrtombs). The answer is the bytes stored but the null one, or (size_t)-1 with errno EILSEQ at a
   surrogate, which is no character. Where dst is not null, *src becomes a null pointer at the null
   wide character, or else the address of the first wide character not converted: the one whose bytes
   would not fit in len, the surrogate, or the one nwc on. With a null dst, len is not read and *src
   not changed. The encoding has no shift states, so *ps is neither read nor changed. */
#include <wchar.h>
#include <limits.h>

size_t wcsnrtombs(char *restrict dst, const wchar_t **restrict src, size_t nwc, size_t len, mbstate_t *restrict ps)
{
    const wchar_t *s = *src;
    char b[MB_LEN_MAX];
    size_t n = 0, r = 0, i;

    for (; nwc; s++, nwc--) {
        r = wcrtomb(b, *s, ps);
        if (r == (size_t)-1)
            break;
        if (dst) {
            if (r > len - n)
                break;
            for (i = 0; i < r; i++)
                dst[n + i] = b[i];
        }
        if (!*s) {
            if (dst)
                *src = NULL;
            return n;
        }
        n += r;
    }
    if (dst)
        *src = s;
    return r == (size_t)-1 ? r : n;
}
