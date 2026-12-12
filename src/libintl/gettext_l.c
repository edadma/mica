/* gettext_l: gettext in the locale object locale (POSIX.1-2024 gettext_l), always the "C" locale. */
#include <libintl.h>

char *gettext_l(const char *msgid, locale_t locale)
{
    return gettext(msgid);
}
