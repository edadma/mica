/* execl: replaces the process's program with the file at path, its arguments listed (POSIX.1-2024).
   Nothing here loads a program: -1 with ENOSYS, the process as it was. */
#include <unistd.h>
#include <errno.h>

int execl(const char *path, const char *arg0, ...)
{
    (void)path;
    (void)arg0;
    errno = ENOSYS;
    return -1;
}
