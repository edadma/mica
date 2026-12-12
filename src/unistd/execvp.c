/* execvp: execv with the file looked for along PATH (POSIX.1-2024). Nothing here loads a program:
   -1 with ENOSYS, the process as it was. */
#include <unistd.h>
#include <errno.h>

int execvp(const char *file, char *const argv[])
{
    (void)file;
    (void)argv;
    errno = ENOSYS;
    return -1;
}
