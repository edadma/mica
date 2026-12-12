/* The _lseek stub over the host's service: -1 with errno set where it fails. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

long _lseek(int fd, long offset, int whence)
{
    long r = __yalibc_host_sys_lseek(fd, offset, whence);

    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    return r;
}
