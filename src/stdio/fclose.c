/* fclose: f's output flushed, its fd closed through __yalibc_close — the _close stub, or the memory
   streams' closer once one is open — a temporary file removed, a buffer from malloc freed and its slot
   free again; answers 0, or EOF when the flush or the close fails (C99 §7.19.5.1, §7.19.4.3). */
#include <stdlib.h>
#include "__port.h"
#include "__stdio.h"

__YALIBC_SYS_INT (*__yalibc_close)(__YALIBC_SYS_INT fd) = _close;

int fclose(FILE *f)
{
    int r = __yalibc_flush(f);

    if (__yalibc_close(f->fd))
        r = EOF;
    if (f->flags & __YALIBC_TMP)
        __yalibc_close_hook(f);
    if (f->flags & __YALIBC_HEAP)
        free(f->buf);
    f->flags = 0;
    return r;
}
