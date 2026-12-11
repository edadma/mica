/* fseek: f's file position moved to offset from the start, the position or the end (C99 §7.19.9.2,
   docs/libc.md § Positioning). Waiting output is written first; SEEK_CUR counts from the position
   ftell answers, so the input read ahead and ungetc's byte are taken off. Once the fd has moved the
   read-ahead and ungetc's byte are dropped and the end-of-file indicator is cleared. Answers 0, or
   -1 with errno set: when the flush fails (the error indicator set, as a failed flush sets it), or
   when the fd cannot move there, which leaves the stream as it was — ESPIPE on the console, EINVAL
   for a position below 0 or a whence of none of the three. */
#include "__port.h"
#include "__stdio.h"

int fseek(FILE *f, long offset, int whence)
{
    unsigned flags = f->flags;

    if (__yalibc_flush(f))
        return -1;
    if (whence == SEEK_CUR && flags & __YALIBC_IN) {
        offset -= f->len - f->pos;
        if (flags & __YALIBC_BACK)
            offset--;
    }
    if (__yalibc_lseek(f->fd, offset, whence) < 0)
        return -1;
    f->flags = flags & ~(__YALIBC_IN | __YALIBC_BACK | __YALIBC_EOF);
    f->len = 0;
    return 0;
}
