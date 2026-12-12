/* dcngettext: ngettext in the text domain domainname and the locale category `category`. No catalog
   is ever found, so the answer is msgid where n is 1 and msgid_plural otherwise, errno unchanged
   (POSIX.1-2024 dcngettext). */
#include <libintl.h>

char *dcngettext(const char *domainname, const char *msgid, const char *msgid_plural, unsigned long n, int category)
{
    (void)domainname;
    (void)category;
    return (char *)(n == 1 ? msgid : msgid_plural);
}
