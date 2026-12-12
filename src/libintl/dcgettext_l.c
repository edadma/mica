/* dcgettext_l: dcgettext in the locale object locale (POSIX.1-2024 dcgettext_l), always the "C"
   locale. */
#include <libintl.h>

char *dcgettext_l(const char *domainname, const char *msgid, int category, locale_t locale)
{
    return dcgettext(domainname, msgid, category);
}
