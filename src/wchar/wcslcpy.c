/* wcslcpy: at most dstsize - 1 wide characters of src copied into dst and a null one after them, none
   at all where dstsize is 0; answers src's length, so an answer of dstsize or more says the copy was
   cut short (POSIX.1-2024 wcslcpy). */
#include <wchar.h>

size_t wcslcpy(wchar_t *restrict dst, const wchar_t *restrict src, size_t dstsize)
{
    size_t i = 0;

    if (dstsize) {
        for (; i < dstsize - 1 && src[i]; i++)
            dst[i] = src[i];
        dst[i] = 0;
    }
    while (src[i])
        i++;
    return i;
}
