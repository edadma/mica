/* lstat: the status of the file at path, of a symbolic link itself where path names one (POSIX.1-2024
   lstat). No stub makes or reads a link, and the _open stub follows any the
   port's files hold, so lstat is stat. */
#include <sys/stat.h>

int lstat(const char *restrict path, struct stat *restrict buf)
{
    return stat(path, buf);
}
