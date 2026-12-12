/* textdomain: sets the current text domain to a copy of domainname and answers the copy; a null
   domainname answers the current one unchanged, and an empty one sets the default again, "messages"
   (POSIX.1-2024 textdomain). A name longer than TEXTDOMAIN_MAX bytes is refused: a null pointer with
   errno EINVAL, the domain unchanged. The copy is the library's and lasts until the next call that
   sets one. */
#include <errno.h>
#include <libintl.h>
#include <limits.h>
#include <string.h>

char *textdomain(const char *domainname)
{
    static char current[TEXTDOMAIN_MAX + 1] = "messages";

    if (domainname) {
        if (!*domainname)
            domainname = "messages";
        if (strlen(domainname) > TEXTDOMAIN_MAX) {
            errno = EINVAL;
            return NULL;
        }
        strcpy(current, domainname);
    }
    return current;
}
