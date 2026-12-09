/* strlcat: src appended to the string at dst, at most dstsize - strlen(dst) - 1 bytes of it, the first
   over dst's NUL, and a NUL after them unless that would be at or past dst + dstsize; answers
   strnlen(dst, dstsize) + strlen(src) as they were before, so a result of dstsize or more says the
   string was cut. A dst with no NUL within dstsize bytes is left as it is (POSIX.1-2024 strlcat). */
#include <string.h>

size_t strlcat(char *restrict dst, const char *restrict src, size_t dstsize)
{
    size_t d = strnlen(dst, dstsize);

    return d + strlcpy(dst + d, src, dstsize - d);
}
