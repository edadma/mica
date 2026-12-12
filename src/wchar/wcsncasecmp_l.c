/* wcsncasecmp_l: compares at most the first n wide characters of ws1 and ws2 ignoring case in the
   locale object locale (POSIX.1-2024 wcsncasecmp_l), always the "C" locale: each character is
   compared as towlower maps it, so only the ASCII letters lose their case. Answers less than, equal
   to or greater than 0 as ws1 is before, the same as or after ws2; 0 when n is 0. */
#include <wchar.h>
#include <wctype.h>

int wcsncasecmp_l(const wchar_t *ws1, const wchar_t *ws2, size_t n, locale_t locale)
{
    wint_t a, b;

    while (n--) {
        a = towlower(*ws1);
        b = towlower(*ws2);
        if (a != b)
            return a < b ? -1 : 1;
        if (!*ws1)
            break;
        ws1++;
        ws2++;
    }
    return 0;
}
