/* wcslcat: src appended to the wide string in dst, the whole kept to dstsize wide characters with its
   null one; answers the length it tried to make — dst's first length, or dstsize where dst holds no
   null one in dstsize wide characters and nothing is written, plus src's (POSIX.1-2024 wcslcat). */
#include <wchar.h>

size_t wcslcat(wchar_t *restrict dst, const wchar_t *restrict src, size_t dstsize)
{
    size_t d = 0, i = 0;

    while (d < dstsize && dst[d])
        d++;
    if (d < dstsize) {
        for (; d + i < dstsize - 1 && src[i]; i++)
            dst[d + i] = src[i];
        dst[d + i] = 0;
    }
    while (src[i])
        i++;
    return d + i;
}
