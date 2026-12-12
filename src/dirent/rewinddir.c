/* rewinddir: the directory stream set back to its first entry, the directory read afresh from there
   (POSIX.1-2024 rewinddir, docs/libc.md § Directories): the descriptor's offset set to 0 with lseek,
   which is what starts posix_getdents again, and the entries held dropped. errno is left as it was. */
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#include "__dir.h"

void rewinddir(DIR *d)
{
    int e = errno;

    lseek(d->fd, 0, SEEK_SET);
    d->pos = d->end = 0;
    d->loc = 0;
    errno = e;
}
