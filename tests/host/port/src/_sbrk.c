/* The _sbrk stub over the host's service: the old break, or (void *)-1 with errno ENOMEM where the
   heap has no such room. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

void *_sbrk(int incr)
{
    void *p = __yalibc_host_sys_sbrk(incr);

    if (!p) {
        errno = ENOMEM;
        return (void *)-1;
    }
    return p;
}
