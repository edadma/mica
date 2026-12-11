/* vfwscanf: the directives of the wide format executed by __yalibc_wscan over the wide characters
   fgetwc reads from f (C99 §7.24.2.6, docs/libc.md § Formatted input); answers the input items
   assigned, or EOF for an input failure — an encoding error or f being byte-oriented among them —
   before the first conversion. A wide character read past an input item is pushed back onto f as
   ungetwc pushes it, to be read next. */
#include "__stdio.h"

int vfwscanf(FILE *restrict f, const wchar_t *restrict format, __yalibc_va_list arg)
{
    struct __yalibc_wscan in;

    if (__yalibc_wide(f))
        return EOF;
    __YALIBC_WIDE_END(f);
    in.file = f;
    in.count = 0;
    return __yalibc_wscan(&in, format, arg);
}
