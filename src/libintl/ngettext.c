/* ngettext: the message for msgid in the form the number n takes. No catalog is ever found, so the
   answer is msgid where n is 1 and msgid_plural otherwise, errno unchanged (POSIX.1-2024 ngettext). */
#include <libintl.h>

char *ngettext(const char *msgid, const char *msgid_plural, unsigned long n)
{
    return (char *)(n == 1 ? msgid : msgid_plural);
}
