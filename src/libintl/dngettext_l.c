/* dngettext_l: dngettext in the locale object locale (POSIX.1-2024 dngettext_l), always the "C"
   locale. */
#include <libintl.h>

char *dngettext_l(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, locale_t locale)
{
    return dngettext(domainname, msgid, msgid_plural, n);
}
