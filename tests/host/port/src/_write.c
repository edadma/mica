/* The _write stub over the host's service: -1 with errno set where it fails. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _write(int fd, const void *buf, unsigned int n)
{
    long r = __yalibc_host_sys_write(fd, buf, n);

    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    return (int)r;
}
