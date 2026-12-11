/* vasprintf: the output vsprintf would write, into a buffer of exactly its length and a NUL taken
   from malloc and stored at *ptr (POSIX.1-2024 vasprintf, docs/libc.md § POSIX input and output). The
   arguments are formatted twice, once to count. Answers the bytes written, the NUL not counted, or -1
   with *ptr null: ENOMEM when malloc fails or the output and its NUL pass what a size_t counts. */
#include <errno.h>
#include <stdarg.h>
#include <stdlib.h>
#include "__stdio.h"

int vasprintf(char **restrict ptr, const char *restrict format, __yalibc_va_list ap)
{
    va_list again;
    char *s = NULL;
    int n;

    va_copy(again, ap);
    n = vsnprintf(NULL, 0, format, again);
    va_end(again);
    if (n >= 0) {
        if ((unsigned long)n >= (unsigned long)(size_t)-1)
            errno = ENOMEM;
        else
            s = malloc((size_t)n + 1);
    }
    *ptr = s;
    if (!s)
        return -1;
    vsnprintf(s, (size_t)n + 1, format, ap);
    return n;
}
