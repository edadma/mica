/* __yalibc_put: the n bytes at p put on f (docs/libc.md § Buffering). A stream that was reading drops
   its unread input and turns to writing; stdout's first write decides its buffering. Each byte goes
   into the buffer, which is flushed when it is full — at once for an unbuffered stream, whose buffer
   is one byte — or, line-buffered, after a newline. Answers how many bytes it took: n, or the bytes
   before the one whose flush failed, or 0 with EBADF when f is not open for writing or is
   wide-oriented; any other stream is byte-oriented from here on (docs/libc.md § Streams). */
#include <errno.h>
#include "__port.h"
#include "__stdio.h"

size_t __yalibc_put(FILE *f, const char *p, size_t n)
{
    unsigned flags = f->flags;
    size_t i = 0;

    if ((flags & (__YALIBC_W | __YALIBC_WIDE)) != __YALIBC_W) {
        f->flags = flags | __YALIBC_ERR;
        errno = EBADF;
        return 0;
    }
    if (flags & __YALIBC_IN) {
        flags &= ~(__YALIBC_IN | __YALIBC_BACK);
        f->len = 0;
    }
    if (flags & __YALIBC_PROBE) {
        /* _isatty sets errno for a descriptor that is not a terminal; the write leaves it alone. */
        int e = errno;

        flags &= ~__YALIBC_PROBE;
        if (_isatty(f->fd))
            flags |= __YALIBC_LBF;
        errno = e;
    }
    f->flags = flags | __YALIBC_BYTE;
    while (i < n) {
        char c = p[i++];

        f->buf[f->len++] = (unsigned char)c;
        if ((f->len == f->size || (c == '\n' && flags & __YALIBC_LBF)) && __yalibc_flush(f))
            return i - 1;
    }
    return n;
}
