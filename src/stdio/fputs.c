/* fputs: the string s, without its NUL, put on f; answers 0, or EOF when a byte cannot be written
   (C99 §7.19.7.4). */
#include <string.h>
#include "__stdio.h"

int fputs(const char *restrict s, FILE *restrict f)
{
    size_t n = strlen(s);

    return __yalibc_put(f, s, n) == n ? 0 : EOF;
}
