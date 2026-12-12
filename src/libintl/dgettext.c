/* dgettext: gettext in the text domain domainname. No catalog is ever found, so the answer is msgid
   itself, errno unchanged (POSIX.1-2024 dgettext). */
#include <libintl.h>

char *dgettext(const char *domainname, const char *msgid)
{
    (void)domainname;
    return (char *)msgid;
}
