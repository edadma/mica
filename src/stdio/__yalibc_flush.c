/* __yalibc_flush: the output waiting in f's buffer written to its fd through __yalibc_write — the _write
   stub, or the memory streams' writer once one is open — again after a short count; answers 0, or EOF
   when a write fails, with the error indicator set and the waiting bytes dropped. A stream that is
   reading has nothing to write. */
#include "__port.h"
#include "__stdio.h"

__YALIBC_SYS_INT (*__yalibc_write)(__YALIBC_SYS_INT fd, const void *p, __YALIBC_SYS_UINT n) = _write;

int __yalibc_flush(FILE *f)
{
    unsigned char *p = f->buf;

    if (f->flags & __YALIBC_IN)
        return 0;
    while (f->len) {
        int k = __yalibc_write(f->fd, p, f->len);

        if (k <= 0) {
            f->flags |= __YALIBC_ERR;
            f->len = 0;
            return EOF;
        }
        p += k;
        f->len -= (size_t)k;
    }
    return 0;
}
