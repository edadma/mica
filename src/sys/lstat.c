/* lstat: the status of the file at path, of a symbolic link itself where path names one (POSIX.1-2024
   lstat, docs/libc.md § File status). No stub makes or reads a link, and the sandbox follows one that
   stays beneath its root, so lstat is stat. */
#include <sys/stat.h>

int lstat(const char *restrict path, struct stat *restrict buf)
{
    return stat(path, buf);
}
