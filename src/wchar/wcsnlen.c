/* wcsnlen: the number of wide characters before s's null one, or maxlen where the first maxlen hold
   none; it reads no more than maxlen (POSIX.1-2024 wcsnlen). */
#include <wchar.h>

size_t wcsnlen(const wchar_t *s, size_t maxlen)
{
    size_t i;

    for (i = 0; i < maxlen && s[i]; i++)
        ;
    return i;
}
