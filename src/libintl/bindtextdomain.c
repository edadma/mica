/* bindtextdomain: binds the text domain domainname to the directory dirname, where its catalogs
   would be looked for, and answers the library's copy of the name; a null dirname answers the
   directory bound, which is "/usr/share/locale" for a domain never bound (POSIX.1-2024
   bindtextdomain). A null or empty domainname answers a null pointer with nothing done; no room for
   the copy answers a null pointer with errno ENOMEM, the binding as it was. */
#include <libintl.h>
#include "__libintl.h"

char *bindtextdomain(const char *domainname, const char *dirname)
{
    char *dir = __yalibc_bind(domainname, dirname, __YALIBC_BINDING_DIR);

    if (!dir && !dirname && domainname && *domainname)
        return "/usr/share/locale";
    return dir;
}
