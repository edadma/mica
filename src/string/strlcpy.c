/* strlcpy: at most dstsize - 1 bytes of src, up to its NUL, copied to dst and a NUL after them unless
   dstsize is 0; answers the length of src, so a result of dstsize or more says the copy was cut
   (POSIX.1-2024 strlcpy). */
#include <string.h>

size_t strlcpy(char *restrict dst, const char *restrict src, size_t dstsize)
{
    size_t n = strlen(src);

    if (dstsize) {
        size_t k = n < dstsize ? n : dstsize - 1;

        memcpy(dst, src, k);
        dst[k] = '\0';
    }
    return n;
}
