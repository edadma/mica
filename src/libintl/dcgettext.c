/* dcgettext: gettext in the text domain domainname and the locale category `category`. No catalog is
   ever found, so the answer is msgid itself, errno unchanged (POSIX.1-2024 dcgettext). */
#include <libintl.h>

char *dcgettext(const char *domainname, const char *msgid, int category)
{
    (void)domainname;
    (void)category;
    return (char *)msgid;
}
