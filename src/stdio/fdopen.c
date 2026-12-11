/* fdopen: a stream over fd, already open, in the first free slot of the table (POSIX.1-2024 fdopen,
   docs/libc.md § Descriptors), as fopen makes one: a buffer of __YALIBC_BUF bytes from malloc, or
   unbuffered when the heap has no room, and line-buffered where fd is a terminal. mode is r, w or a,
   then b and + at most once each in either order; w truncates nothing, the stream starts at fd's
   offset, and fclose closes fd. Answers the stream, or NULL with errno set: EINVAL for any other mode,
   EBADF for an fd that is not open (asked of _isatty, which answers so; a negative fd, which would
   name a memory stream, or one past the stubs' word, here), EMFILE when every slot is taken. Whether
   fd's access mode allows the stream's no stub can say, nor can fdopen give fd O_APPEND for a: an a
   stream counts its waiting output at the end, as an fd opened with O_APPEND writes it. */
#include <errno.h>
#include <stdlib.h>
#include "__port.h"
#include "__stdio.h"

FILE *fdopen(int fd, const char *mode)
{
    FILE *f = __yalibc_files;
    unsigned flags, seen = 0;
    int e = errno, tty;

    if (*mode == 'r')
        flags = __YALIBC_R;
    else if (*mode == 'w')
        flags = __YALIBC_W;
    else if (*mode == 'a')
        flags = __YALIBC_W | __YALIBC_APP;
    else
        goto bad;
    while (*++mode)
        if (*mode == 'b' && !(seen & 1))
            seen |= 1;
        else if (*mode == '+' && !(seen & 2))
            seen |= 2;
        else
            goto bad;
    if (seen & 2)
        flags |= __YALIBC_R | __YALIBC_W;
    if (fd < 0 || fd != (__YALIBC_SYS_INT)fd) {
        errno = EBADF;
        return NULL;
    }
    tty = _isatty(fd);
    if (!tty && errno == EBADF)
        return NULL;
    errno = e;
    while (f->flags & (__YALIBC_R | __YALIBC_W))
        if (++f == __yalibc_files + FOPEN_MAX) {
            errno = EMFILE;
            return NULL;
        }
    f->fd = fd;
    f->len = 0;
    f->buf = malloc(__YALIBC_BUF);
    if (f->buf) {
        flags |= __YALIBC_HEAP;
        if (tty)
            flags |= __YALIBC_LBF;
        f->size = __YALIBC_BUF;
    } else {
        flags |= __YALIBC_NBF;
        f->buf = &f->one;
        f->size = 1;
    }
    f->flags = flags;
    return f;
bad:
    errno = EINVAL;
    return NULL;
}
