/* fdatasync: the data of the file open at fd brought to its storage (POSIX.1-2024 fdatasync,
   docs/libc.md § Descriptors). Every write has reached the system already, which holds nothing back,
   so there is nothing to do: 0, or -1 with errno EBADF for an fd that is not open. */
#include <unistd.h>
#include "__fd.h"

int fdatasync(int fd)
{
    return __yalibc_fd_open(fd);
}
