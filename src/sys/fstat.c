/* fstat: the status of the file open at fd (POSIX.1-2024 fstat, docs/libc.md § File status), from the
   port hook __yalibc_fstat. Answers 0 with *buf written and errno as it was, or -1 with errno the
   hook's error number and *buf untouched: EBADF for an fd that is not open. */
#include <errno.h>
#include <sys/stat.h>

int __yalibc_fstat(int fd, struct stat *st);

int fstat(int fd, struct stat *buf)
{
    int saved = errno, e = __yalibc_fstat(fd, buf);

    if (e) {
        errno = e;
        return -1;
    }
    errno = saved;
    return 0;
}
