/* __yalibc_get: up to n bytes of f into p (docs/libc.md § Buffering), ungetc's byte first, then the
   buffer, refilled with one read of the buffer's size each time it runs dry — through __yalibc_read, the
   _read stub, or the memory streams' reader once one is open. Once the end-of-file indicator is set
   nothing more is read until clearerr. Before stdin is refilled a line-buffered stdout is flushed.
   Answers how many bytes it stored. */
#include "__port.h"
#include "__stdio.h"

__YALIBC_SYS_INT (*__yalibc_read)(__YALIBC_SYS_INT fd, void *p, __YALIBC_SYS_UINT n) = _read;

size_t __yalibc_get(FILE *f, char *p, size_t n)
{
    size_t i = 0;

    if (__yalibc_in(f))
        return 0;
    if (n && f->flags & __YALIBC_BACK) {
        f->flags &= ~__YALIBC_BACK;
        p[i++] = (char)f->back;
    }
    while (i < n) {
        if (f->pos == f->len) {
            int k;

            if (f->flags & __YALIBC_EOF)
                break;
            if (f == stdin && stdout->flags & __YALIBC_LBF)
                __yalibc_flush(stdout);
            k = __yalibc_read(f->fd, f->buf, f->size);
            if (k <= 0) {
                f->flags |= k ? __YALIBC_ERR : __YALIBC_EOF;
                break;
            }
            f->pos = 0;
            f->len = (size_t)k;
        }
        p[i++] = (char)f->buf[f->pos++];
    }
    return i;
}
