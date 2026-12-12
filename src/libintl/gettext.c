/* gettext: the message for msgid in the current text domain and the LC_MESSAGES category. No catalog
   is ever found, so the answer is msgid itself, errno unchanged (POSIX.1-2024 gettext). */
#include <libintl.h>

char *gettext(const char *msgid)
{
    return (char *)msgid;
}
