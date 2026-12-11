/* setvbuf: f's buffering set to mode — _IOFBF, _IOLBF or _IONBF — with buf of size bytes as its
   buffer, or, with buf null, the buffer it has; unbuffered, it uses its own byte (C99 §7.19.5.6,
   docs/libc.md § Buffering). Waiting output is flushed first, and a buffer from malloc that is given
   up is freed. Answers 0, or nonzero for any other mode or a buf of size 0. */
#include <stdlib.h>
#include "__stdio.h"

int setvbuf(FILE *f, char *buf, int mode, size_t size)
{
    unsigned flags;

    if ((unsigned)mode > _IONBF || (buf && !size))
        return EOF;
    __yalibc_flush(f);
    flags = f->flags & ~(__YALIBC_LBF | __YALIBC_NBF | __YALIBC_PROBE);
    if (mode == _IOLBF)
        flags |= __YALIBC_LBF;
    if (mode == _IONBF) {
        flags |= __YALIBC_NBF;
        buf = (char *)&f->one;
        size = 1;
    }
    if (buf) {
        if (flags & __YALIBC_HEAP)
            free(f->buf);
        flags &= ~__YALIBC_HEAP;
        f->buf = (unsigned char *)buf;
        f->size = size;
    }
    f->flags = flags;
    return 0;
}
