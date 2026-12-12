/* execv: replaces the process's program with the file at path, its arguments an array
   (POSIX.1-2024). Nothing here loads a program: -1 with ENOSYS, the process as it was. */
#include <unistd.h>
#include <errno.h>

int execv(const char *path, char *const argv[])
{
    (void)path;
    (void)argv;
    errno = ENOSYS;
    return -1;
}
