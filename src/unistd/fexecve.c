/* fexecve: execve with the program an open file (POSIX.1-2024). Nothing here loads a program: -1, the
   process as it was, with errno EBADF for an fd that is not open, EACCES for one whose file is not
   a regular file, and ENOEXEC for a regular file's, no format of program being recognised. */
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include "__fd.h"

int fexecve(int fd, char *const argv[], char *const envp[])
{
    struct stat st;

    (void)argv;
    (void)envp;
    if (__yalibc_fd_open(fd) == 0 && fstat(fd, &st) == 0)
        errno = S_ISREG(st.st_mode) ? ENOEXEC : EACCES;
    return -1;
}
