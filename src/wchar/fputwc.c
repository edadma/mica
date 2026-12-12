/* fputwc: the wide character c written to f as its multibyte character, the UTF-8 of one to MB_LEN_MAX
   bytes wcrtomb makes it (C99 §7.24.3.3); answers c, or WEOF when a write
   fails or f is byte-oriented, or when c is one wcrtomb refuses, a surrogate or a value past the last
   character, which nothing encodes: that encoding
   error sets EILSEQ and, as a failed write does, the error indicator. */
#include <limits.h>
#include "__stdio.h"

wint_t fputwc(wchar_t c, FILE *f)
{
    char b[MB_LEN_MAX];
    size_t n;
    wint_t r = WEOF;

    if (__yalibc_wide(f))
        return WEOF;
    n = wcrtomb(b, c, &f->state);
    if (n == (size_t)-1)
        f->flags |= __YALIBC_ERR;
    else if (__yalibc_put(f, b, n) == n)
        r = c;
    __YALIBC_WIDE_END(f);
    return r;
}
