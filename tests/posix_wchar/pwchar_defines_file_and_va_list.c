// wchar.h, first and alone, defines FILE and va_list (POSIX.1-2024 wchar.h), the types stdio.h and
// stdarg.h define after it in either order; wcsstr has its page's type, both parameters restrict.
#include <wchar.h>
static FILE *stream;
static int (*vf)(wchar_t *restrict, size_t, const wchar_t *restrict, va_list) = vswprintf;
static int (*pf)(FILE *restrict, const wchar_t *restrict, va_list) = vfwprintf;
static wchar_t *(*ws)(const wchar_t *restrict, const wchar_t *restrict) = wcsstr;
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include "test.h"
static int fmt(wchar_t *buf, const wchar_t *format, ...) {
    va_list ap;
    int r;
    va_start(ap, format);
    r = vf(buf, 8, format, ap);
    va_end(ap);
    return r;
}
int main(void) {
    wchar_t buf[8];
    const wchar_t *hay = L"abcabd";
    stream = stdout;
    pd(fmt(buf, L"%d", 42)); pd(buf[0] == L'4'); pd(buf[1] == L'2'); pd(buf[2] == 0);
    pd(pf != 0); pd(sizeof *stream == sizeof(FILE));
    pd((int)(ws(hay, L"abd") - hay));
    putchar('.'); nl();
    return 0;
}
