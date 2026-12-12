/* mknod: would make a file of the type and device given at path (POSIX.1-2024 mknod, docs/libc.md
   § Paths). No stub makes one: answers -1 with errno ENOSYS. */
#include <sys/stat.h>
#include <errno.h>

int mknod(const char *path, mode_t mode, dev_t dev)
{
    errno = ENOSYS;
    return -1;
}
