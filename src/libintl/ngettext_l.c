/* ngettext_l: ngettext in the locale object locale (POSIX.1-2024 ngettext_l), always the "C" locale. */
#include <libintl.h>

char *ngettext_l(const char *msgid, const char *msgid_plural, unsigned long n, locale_t locale)
{
    return ngettext(msgid, msgid_plural, n);
}
