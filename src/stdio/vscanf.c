/* vscanf: vfscanf on stdin (C99 §7.19.6.11). */
#include <stdio.h>

int vscanf(const char *restrict format, __yalibc_va_list arg)
{
    return vfscanf(stdin, format, arg);
}
