/* __mica_lseek: the pointer through which fseek and ftell move and ask a stream's file position: the
   _lseek stub, until the first memory stream puts the memory streams' own in its place (docs/libc.md
   § Memory streams). */
#include "__port.h"
#include "__stdio.h"

long (*__mica_lseek)(__MICA_SYS_INT fd, long offset, __MICA_SYS_INT whence) = _lseek;
