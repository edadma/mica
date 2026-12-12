/* The _open stub over the host's service: -1 with errno set where it fails. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _open(const char *path, int flags, int mode)
{
    int r = __yalibc_host_sys_open(path, flags, mode);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return r;
}
