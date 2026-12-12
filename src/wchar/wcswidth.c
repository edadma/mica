/* wcswidth: the column positions of the wide characters of pwcs before its null one, n of them at
   most; -1 where one of them is not printable (POSIX.1-2024 wcswidth). */
#include <wchar.h>

int wcswidth(const wchar_t *pwcs, size_t n)
{
    int total = 0;

    for (; n && *pwcs; n--, pwcs++) {
        int w = wcwidth(*pwcs);

        if (w < 0)
            return -1;
        total += w;
    }
    return total;
}
