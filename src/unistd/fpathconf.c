/* fpathconf: the value of a pathname variable for the file open at fildes (POSIX.1-2024 fpathconf,
   docs/libc.md § Configuration) — the same for every file (__yalibc_pathconf). A name of no variable
   answers -1 with errno EINVAL; a descriptor fstat finds nothing open at answers -1 with EBADF. */
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

long __yalibc_pathconf(int name);

long fpathconf(int fildes, int name)
{
    struct stat st;
    long value = __yalibc_pathconf(name);

    if (value == -2) {
        errno = EINVAL;
        return -1;
    }
    if (fstat(fildes, &st) != 0) return -1;
    return value;
}
