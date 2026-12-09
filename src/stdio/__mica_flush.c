/* __mica_flush: the output waiting in f's buffer written to its fd through __mica_write — the _write
   stub, or the memory streams' writer once one is open — again after a short count; answers 0, or EOF
   when a write fails, with the error indicator set and the waiting bytes dropped. A stream that is
   reading has nothing to write. */
#include "__port.h"
#include "__stdio.h"

__MICA_SYS_INT (*__mica_write)(__MICA_SYS_INT fd, const void *p, __MICA_SYS_UINT n) = _write;

int __mica_flush(FILE *f)
{
    unsigned char *p = f->buf;

    if (f->flags & __MICA_IN)
        return 0;
    while (f->len) {
        int k = __mica_write(f->fd, p, f->len);

        if (k <= 0) {
            f->flags |= __MICA_ERR;
            f->len = 0;
            return EOF;
        }
        p += k;
        f->len -= (size_t)k;
    }
    return 0;
}
