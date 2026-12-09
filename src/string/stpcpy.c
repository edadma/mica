/* stpcpy: the string src and its NUL copied to dst; answers the copy's NUL in dst (POSIX.1-2024
   stpcpy). */
#include <string.h>

char *stpcpy(char *restrict dst, const char *restrict src)
{
    while ((*dst = *src++))
        dst++;
    return dst;
}
