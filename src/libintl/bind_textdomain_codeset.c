/* bind_textdomain_codeset: sets the codeset the messages of the text domain domainname are answered
   in and answers the library's copy of its name; a null codeset answers the one set, a null pointer
   for a domain with none (POSIX.1-2024 bind_textdomain_codeset). No catalog is ever found, so the
   name is kept and nothing is converted. A null or empty domainname answers a null pointer with
   nothing done; no room for the copy answers a null pointer with errno ENOMEM, the codeset as it
   was. */
#include <libintl.h>
#include "__libintl.h"

char *bind_textdomain_codeset(const char *domainname, const char *codeset)
{
    return __yalibc_bind(domainname, codeset, __YALIBC_BINDING_CODESET);
}
