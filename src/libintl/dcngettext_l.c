/* dcngettext_l: dcngettext in the locale object locale (POSIX.1-2024 dcngettext_l), always the "C"
   locale. */
#include <libintl.h>

char *dcngettext_l(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, int category,
                   locale_t locale)
{
    return dcngettext(domainname, msgid, msgid_plural, n, category);
}
