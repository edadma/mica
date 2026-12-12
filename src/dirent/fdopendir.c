/* fdopendir: a directory stream over the descriptor fd, which is the stream's from then on: closedir
   closes it (POSIX.1-2024 fdopendir, docs/libc.md § Directories). The stream reads from where the
   descriptor stands. Answers the stream, or a null pointer with errno set: fstat's error (EBADF) for
   a descriptor that is not open, ENOTDIR for one that is no directory's — every one the core's stubs
   give — and ENOMEM. The descriptor is left open where it fails. */
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "__dir.h"

DIR *fdopendir(int fd)
{
    struct stat st;
    DIR *d;

    if (fstat(fd, &st) == -1)
        return 0;
    if (!S_ISDIR(st.st_mode)) {
        errno = ENOTDIR;
        return 0;
    }
    if (!(d = malloc(sizeof *d)))
        return 0;
    d->fd = fd;
    d->pos = d->end = 0;
    d->loc = 0;
    return d;
}
