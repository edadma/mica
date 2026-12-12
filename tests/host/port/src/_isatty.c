/* The _isatty stub over the host's service: 1 for a stream the test names a terminal, and 0 with
   errno set for any other descriptor. */
#include <errno.h>
#include "__port.h"
#include "host_sys.h"

int _isatty(int fd)
{
    int r = __yalibc_host_sys_isatty(fd);

    if (r < 0) {
        errno = -r;
        return 0;
    }
    return 1;
}
