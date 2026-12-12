/* The _rename stub over the host's service: -1 with errno set where it fails. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _rename(const char *from, const char *to)
{
    int r = __yalibc_host_sys_rename(from, to);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return 0;
}
