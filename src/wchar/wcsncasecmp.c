/* wcsncasecmp: at most n wide characters of s1 and s2 compared with each converted to lowercase as
   towlower does, stopping after a null one; negative, zero or positive as s1 is less than, equal to
   or greater than s2 (POSIX.1-2024 wcsncasecmp). */
#include <wchar.h>
#include <wctype.h>

int wcsncasecmp(const wchar_t *s1, const wchar_t *s2, size_t n)
{
    for (; n; n--, s1++, s2++) {
        wint_t a = towlower(*s1), b = towlower(*s2);

        if (a != b)
            return a < b ? -1 : 1;
        if (!a)
            break;
    }
    return 0;
}
