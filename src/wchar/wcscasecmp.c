/* wcscasecmp: s1 and s2 compared with each wide character converted to lowercase as towlower does;
   negative, zero or positive as s1 is less than, equal to or greater than s2 (POSIX.1-2024
   wcscasecmp). */
#include <wchar.h>
#include <wctype.h>

int wcscasecmp(const wchar_t *s1, const wchar_t *s2)
{
    for (;; s1++, s2++) {
        wint_t a = towlower(*s1), b = towlower(*s2);

        if (a != b)
            return a < b ? -1 : 1;
        if (!a)
            return 0;
    }
}
