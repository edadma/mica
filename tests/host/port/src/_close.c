/* The _close stub over the host's service: -1 with errno set where it fails. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _close(int fd)
{
    int r = __yalibc_host_sys_close(fd);

    if (r < 0) {
        errno = -r;
        return -1;
    }
    return 0;
}
