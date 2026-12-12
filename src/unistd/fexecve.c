/* fexecve: execve with the program an open file (POSIX.1-2024). Nothing here loads a program: -1
   with ENOSYS, the process as it was. */
#include <unistd.h>
#include <errno.h>

int fexecve(int fd, char *const argv[], char *const envp[])
{
    (void)fd;
    (void)argv;
    (void)envp;
    errno = ENOSYS;
    return -1;
}
