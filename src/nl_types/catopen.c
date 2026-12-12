/* catopen: opens the message catalog `name`. yalibc has no message catalogs, so it answers
   (nl_catd)-1 with errno ENOSYS (POSIX.1-2024 catopen; XSH 2.3 for the error number). */
#include <errno.h>
#include <nl_types.h>

nl_catd catopen(const char *name, int oflag)
{
    (void)name;
    (void)oflag;
    errno = ENOSYS;
    return (nl_catd)-1;
}
