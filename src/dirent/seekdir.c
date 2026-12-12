/* seekdir: the directory stream set where telldir found it, so the next readdir answers the entry it
   would have answered then (POSIX.1-2024 seekdir, docs/libc.md § Directories). A position is a count
   of entries: one behind the stream rewinds it first, and the entries up to loc are read past; a
   position past the directory's end leaves the stream at the end. errno is left as it was. */
#include <dirent.h>
#include <errno.h>
#include "__dir.h"

void seekdir(DIR *d, long loc)
{
    int e = errno;

    if (loc < d->loc)
        rewinddir(d);
    while (d->loc < loc && readdir(d))
        ;
    errno = e;
}
