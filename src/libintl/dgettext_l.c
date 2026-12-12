/* dgettext_l: dgettext in the locale object locale (POSIX.1-2024 dgettext_l), always the "C" locale. */
#include <libintl.h>

char *dgettext_l(const char *domainname, const char *msgid, locale_t locale)
{
    return dgettext(domainname, msgid);
}
