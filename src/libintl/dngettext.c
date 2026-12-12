/* dngettext: ngettext in the text domain domainname. No catalog is ever found, so the answer is msgid
   where n is 1 and msgid_plural otherwise, errno unchanged (POSIX.1-2024 dngettext). */
#include <libintl.h>

char *dngettext(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n)
{
    (void)domainname;
    return (char *)(n == 1 ? msgid : msgid_plural);
}
