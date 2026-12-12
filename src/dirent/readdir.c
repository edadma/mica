/* readdir: the next entry of the directory stream (POSIX.1-2024 readdir, docs/libc.md
   § Directories): entries are read through posix_getdents a buffer at a time and answered one by one,
   in the stream's own struct dirent, which the next readdir of the stream writes over. Answers the
   entry; or a null pointer at the end of the directory, errno as it was; or a null pointer with errno
   set by posix_getdents. A name is cut at NAME_MAX characters, which none exceeds. */
#include <dirent.h>
#include <limits.h>
#include <string.h>
#include "__dir.h"

struct dirent *readdir(DIR *d)
{
    struct posix_dent *p;
    ssize_t n;
    size_t len;

    if (d->pos >= d->end) {
        n = posix_getdents(d->fd, d->buf.bytes, sizeof d->buf.bytes, 0);
        if (n <= 0)
            return 0;
        d->pos = 0;
        d->end = (unsigned)n;
    }
    p = (struct posix_dent *)(d->buf.bytes + d->pos);
    d->pos += p->d_reclen;
    d->loc++;
    d->ent.d_ino = p->d_ino;
    len = strnlen(p->d_name, NAME_MAX);
    memcpy(d->ent.d_name, p->d_name, len);
    d->ent.d_name[len] = '\0';
    return &d->ent;
}
