/* vsprintf: the formatted bytes stored at s with a NUL after them; answers their number
   (C99 §7.19.6.13). The room is the rest of the address space, whatever a
   pointer's width: the bytes from s to the last address a size_t counts, the NUL's among them. */
#include "__stdio.h"

int vsprintf(char *restrict s, const char *restrict format, __yalibc_va_list arg)
{
    struct __sink k;

    k.at = s;
    k.room = (size_t)-1 - (size_t)s;
    k.file = 0;
    k.count = 0;
    __format(&k, format, arg);
    *k.at = '\0';
    return k.count;
}
