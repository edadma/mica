/* vprintf: vfprintf on stdout (C99 §7.19.6.10). */
#include <stdio.h>

int vprintf(const char *restrict format, __yalibc_va_list arg)
{
    return vfprintf(stdout, format, arg);
}
