/* execlp: execl with the file looked for along PATH (POSIX.1-2024). Nothing here loads a program:
   -1 with ENOSYS, the process as it was. */
#include <unistd.h>
#include <errno.h>

int execlp(const char *file, const char *arg0, ...)
{
    (void)file;
    (void)arg0;
    errno = ENOSYS;
    return -1;
}
