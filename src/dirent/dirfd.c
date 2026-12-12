/* dirfd: the descriptor the directory stream reads (POSIX.1-2024 dirfd, docs/libc.md
   § Directories). It stays the stream's: closedir closes it. */
#include <dirent.h>
#include "__dir.h"

int dirfd(DIR *d)
{
    return d->fd;
}
