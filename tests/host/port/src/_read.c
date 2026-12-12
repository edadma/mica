/* The _read stub over the host's service: -1 with errno set where it fails. Each stub is a member of
   its own, so a program that defines one of them links its own in the port's place. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _read(int fd, void *buf, unsigned int n)
{
    long r = __yalibc_host_sys_read(fd, buf, n);

    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    return (int)r;
}
