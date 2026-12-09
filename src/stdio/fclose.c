/* fclose: f's output flushed, its fd closed through __mica_close — the _close stub, or the memory
   streams' closer once one is open — a temporary file removed, a buffer from malloc freed and its slot
   free again; answers 0, or EOF when the flush or the close fails (C99 §7.19.5.1, §7.19.4.3). */
#include <stdlib.h>
#include "__port.h"
#include "__stdio.h"

__MICA_SYS_INT (*__mica_close)(__MICA_SYS_INT fd) = _close;

int fclose(FILE *f)
{
    int r = __mica_flush(f);

    if (__mica_close(f->fd))
        r = EOF;
    if (f->flags & __MICA_TMP)
        __mica_close_hook(f);
    if (f->flags & __MICA_HEAP)
        free(f->buf);
    f->flags = 0;
    return r;
}
