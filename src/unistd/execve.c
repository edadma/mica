/* execve: execv with the new program's environment (POSIX.1-2024). Nothing here loads a program: -1
   with ENOSYS, the process as it was. */
#include <unistd.h>
#include <errno.h>

int execve(const char *path, char *const argv[], char *const envp[])
{
    (void)path;
    (void)argv;
    (void)envp;
    errno = ENOSYS;
    return -1;
}
